"""
Post-game outcome scorer for RA AI Commander training data.

Reads JSONL decision logs and computes per-decision reward scores by
linking each decision to what happened in the following N snapshots.

Usage:
    python score_training_data.py [input.jsonl ...]
    python score_training_data.py --all   (processes all in game dir)

Outputs: training_pairs.jsonl in the working directory (append mode).
Each line is one training example with input/output/reward fields.
"""

import json
import sys
import os
import glob
from pathlib import Path

GAME_DIR = os.environ.get("GAME_DIR", r"C:\Program Files (x86)\Steam\steamapps\common\CnCRemastered")
OUTPUT_FILE = os.path.join(GAME_DIR, "training_pairs.jsonl")
LOOKAHEAD_CYCLES = 30  # how many cycles forward to measure outcome
MIN_SNAPSHOT_COUNT = 5  # skip games with too few snapshots


def load_jsonl(path):
    snaps, raws, parsed = [], [], []
    with open(path, encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line:
                continue
            try:
                obj = json.loads(line)
            except json.JSONDecodeError:
                continue
            t = obj.get("type")
            if t == "snapshot":
                snaps.append(obj.get("data", {}))
            elif t == "raw_response":
                raws.append(obj)
            elif t == "parsed":
                parsed.append(obj)
    return snaps, raws, parsed


def house_military_power(house_data):
    """Compute military_power from a snapshot house entry."""
    # If the snapshot already has it, use it.
    mp = house_data.get("military_power")
    if mp is not None:
        return mp
    # Fallback: estimate from armor + infantry counts.
    armor = house_data.get("armor_count", 0)
    infantry = house_data.get("infantry_total", 0)
    return armor * 400 + infantry * 80  # rough proxy


def find_house_in_snap(snap, house_id):
    """Find a house entry in a snapshot by id."""
    for h in snap.get("ai", []):
        if h.get("id") == house_id:
            return h
    return None


def house_alive_in_snap(snap, house_id):
    """Check if a house is still present in a snapshot's ai array."""
    return find_house_in_snap(snap, house_id) is not None


def compute_reward(decision, snap_at_decision, future_snaps, all_house_ids):
    """
    Score a single decision by looking at what happened after it.

    Reward components:
      +delta_power: own military_power increased (good economy/build)
      -delta_power: own military_power decreased (lost units)
      +enemy_delta: enemy military_power decreased (we're hurting them)
      +elimination_bonus: an enemy was eliminated in the window
      -death_penalty: this house was eliminated in the window
      +attack_success: if strategy was PUSH and enemy took damage
      -hoard_penalty: if strategy was ARMY_BUILD with high armor and nothing happened
    """
    house_id = decision.get("house")
    strategy = decision.get("strategy", "")
    attack_now = decision.get("attack_now", False)

    if house_id is None or snap_at_decision is None:
        return None

    me_now = find_house_in_snap(snap_at_decision, house_id)
    if me_now is None:
        return None

    my_power_now = house_military_power(me_now)
    my_armor_now = me_now.get("armor_count", 0)
    my_credits_now = me_now.get("credits", 0)

    # Compute enemy aggregate power at decision time.
    enemy_power_now = 0
    enemies_alive_now = set()
    for h in snap_at_decision.get("ai", []):
        hid = h.get("id")
        if hid == house_id:
            continue
        enemy_power_now += house_military_power(h)
        enemies_alive_now.add(hid)

    # Look ahead to the last available future snapshot.
    if not future_snaps:
        return None

    future_snap = future_snaps[-1]
    me_future = find_house_in_snap(future_snap, house_id)

    my_power_future = house_military_power(me_future) if me_future else 0
    i_died = me_future is None

    enemy_power_future = 0
    enemies_alive_future = set()
    for h in future_snap.get("ai", []):
        hid = h.get("id")
        if hid == house_id:
            continue
        enemy_power_future += house_military_power(h)
        enemies_alive_future.add(hid)

    # Eliminations that happened in this window.
    enemies_eliminated = enemies_alive_now - enemies_alive_future

    # --- Reward components ---
    reward = 0.0

    # Own power delta (normalized to ~[-1, 1] range).
    if my_power_now > 0:
        own_delta = (my_power_future - my_power_now) / max(my_power_now, 1)
        reward += own_delta * 0.3  # moderate weight

    # Enemy power delta.
    if enemy_power_now > 0:
        enemy_delta = (enemy_power_now - enemy_power_future) / max(enemy_power_now, 1)
        reward += enemy_delta * 0.4  # high weight — hurting enemies is good

    # Elimination bonus.
    reward += len(enemies_eliminated) * 0.5

    # Death penalty.
    if i_died:
        reward -= 1.0

    # Attack success bonus: if we picked PUSH and enemy actually lost power.
    if attack_now and enemy_power_future < enemy_power_now:
        reward += 0.2

    # Hoard penalty: ARMY_BUILD with 20+ armor and nothing happened.
    if strategy in ("ARMY_BUILD", "GROW") and my_armor_now >= 20:
        if abs(enemy_power_future - enemy_power_now) < 500:
            reward -= 0.3  # penalize idle hoarding

    # Defend appropriately: if we picked DEFEND and our power held steady
    # while under attack (enemy power near us), that's good.
    if strategy == "DEFEND" and not i_died and my_power_future >= my_power_now * 0.8:
        reward += 0.1

    # BUILD_DEFENSES when appropriate (low defense count + valuable base).
    if strategy == "BUILD_DEFENSES":
        defenses_now = sum(me_now.get("buildings", {}).get(k, 0)
                          for k in ["pillbox", "turret", "tesla", "flame",
                                    "aagun", "sam"])
        if defenses_now < 3 and me_now.get("buildings", {}).get("const_yard", 0) > 0:
            reward += 0.2  # correct call
        elif me_now.get("buildings", {}).get("const_yard", 0) == 0:
            reward -= 0.3  # bad call — no CY to build with

    # Surrender when appropriate.
    if strategy == "SURRENDER":
        if my_armor_now <= 3 and me_now.get("buildings", {}).get("const_yard", 0) == 0:
            reward += 0.3  # correct — truly hopeless
        else:
            reward -= 0.5  # premature surrender

    # Clamp to [-1, 1].
    reward = max(-1.0, min(1.0, reward))

    return {
        "reward": round(reward, 4),
        "delta_own_power": my_power_future - my_power_now,
        "delta_enemy_power": enemy_power_now - enemy_power_future,
        "eliminations_in_window": list(enemies_eliminated),
        "i_died": i_died,
    }


def build_compact_snapshot(house_data, snap):
    """
    Build a compact per-house input for training. Strips verbose fields
    to keep training examples small. Compatible with future lean_snapshot.
    """
    enemies = []
    for h in snap.get("ai", []):
        if h.get("id") == house_data.get("id"):
            continue
        enemy_entry = {
            "id": h.get("id"),
            "name": h.get("name"),
            "armor": h.get("armor_count", 0),
            "military_power": house_military_power(h),
        }
        # Include exposure if available.
        for exp in house_data.get("enemy_exposure", []):
            pass  # exposure is per-house in the snapshot, keep as-is
        enemies.append(enemy_entry)

    return {
        "id": house_data.get("id"),
        "name": house_data.get("name"),
        "armor": house_data.get("armor_count", 0),
        "credits": house_data.get("credits", 0),
        "military_power": house_military_power(house_data),
        "buildings": house_data.get("buildings", {}),
        "units": house_data.get("units", {}),
        "infantry_total": house_data.get("infantry_total", 0),
        "safe_to_attack": house_data.get("safe_to_attack", False),
        "power_critical": house_data.get("power_critical", False),
        "have_siege_units": house_data.get("have_siege_units", False),
        "can_raid_chrono": house_data.get("can_raid_chrono", False),
        "enemies": enemies,
        "frame": snap.get("frame", 0),
    }


def process_game(jsonl_path, out_file):
    """Process one game's JSONL and append scored training pairs."""
    snaps, raws, parsed = load_jsonl(jsonl_path)

    if len(snaps) < MIN_SNAPSHOT_COUNT:
        print(f"  skip {os.path.basename(jsonl_path)}: only {len(snaps)} snapshots")
        return 0

    game_name = os.path.basename(jsonl_path)
    pairs_written = 0
    skipped_no_reward = 0
    skipped_no_snap = 0

    # Map each snapshot to its frame for lookup.
    snap_by_frame = {s.get("frame", i): s for i, s in enumerate(snaps)}
    snap_frames = sorted(snap_by_frame.keys())

    # Walk parsed decisions and score each one.
    snap_idx = 0  # tracks which snapshot corresponds to this cycle

    for cycle_idx, cycle in enumerate(parsed):
        decisions = cycle.get("decisions", [])
        if not decisions:
            continue

        # Find the closest snapshot for this cycle.
        # Cycles and snapshots are roughly 1:1 but not guaranteed.
        if snap_idx >= len(snaps):
            snap_idx = len(snaps) - 1
        current_snap = snaps[snap_idx]

        # Future snapshots for outcome measurement.
        future_end = min(snap_idx + LOOKAHEAD_CYCLES, len(snaps))
        future_snaps = snaps[snap_idx + 1:future_end]

        if not future_snaps:
            snap_idx += 1
            continue

        all_house_ids = set(h.get("id") for h in current_snap.get("ai", []))

        for decision in decisions:
            house_id = decision.get("house")
            if house_id is None:
                continue

            house_data = find_house_in_snap(current_snap, house_id)
            if house_data is None:
                skipped_no_snap += 1
                continue

            outcome = compute_reward(decision, current_snap, future_snaps, all_house_ids)
            if outcome is None:
                skipped_no_reward += 1
                continue

            # Build training pair.
            compact_input = build_compact_snapshot(house_data, current_snap)
            output = {
                "strategy": decision.get("strategy", ""),
                "target": decision.get("target", ""),
                "target_unit": decision.get("target_unit", ""),
                "pursuit": "FULL" if decision.get("attack_now") else "LOCAL",
            }

            pair = {
                "game": game_name,
                "frame": current_snap.get("frame", 0),
                "house_id": house_id,
                "input": compact_input,
                "output": output,
                "reward": outcome["reward"],
                "outcome": outcome,
            }

            out_file.write(json.dumps(pair, separators=(",", ":")) + "\n")
            pairs_written += 1

        snap_idx += 1

    return pairs_written


def main():
    args = sys.argv[1:]

    if not args or "--all" in args:
        pattern = os.path.join(GAME_DIR, "ra_decisions_*.jsonl")
        files = sorted(glob.glob(pattern))
    else:
        files = args

    if not files:
        print("No JSONL files found.")
        return

    total_pairs = 0
    total_games = 0

    with open(OUTPUT_FILE, "a", encoding="utf-8") as out:
        for f in files:
            print(f"Processing {os.path.basename(f)}...")
            n = process_game(f, out)
            print(f"  -> {n} training pairs")
            total_pairs += n
            if n > 0:
                total_games += 1

    print(f"\nDone. {total_pairs} pairs from {total_games} games -> {OUTPUT_FILE}")

    # Summary stats.
    if os.path.exists(OUTPUT_FILE):
        rewards = []
        strategies = {}
        with open(OUTPUT_FILE, encoding="utf-8") as f:
            for line in f:
                try:
                    p = json.loads(line)
                    r = p.get("reward", 0)
                    s = p.get("output", {}).get("strategy", "?")
                    rewards.append(r)
                    strategies[s] = strategies.get(s, 0) + 1
                except:
                    pass
        if rewards:
            avg = sum(rewards) / len(rewards)
            pos = sum(1 for r in rewards if r > 0)
            neg = sum(1 for r in rewards if r < 0)
            print(f"\nTotal pairs in file: {len(rewards)}")
            print(f"Avg reward: {avg:.4f}")
            print(f"Positive: {pos} ({100*pos//len(rewards)}%)")
            print(f"Negative: {neg} ({100*neg//len(rewards)}%)")
            print(f"Neutral:  {len(rewards)-pos-neg}")
            print(f"Strategies: {strategies}")


if __name__ == "__main__":
    main()
