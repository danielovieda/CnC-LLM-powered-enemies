# Red Alert AI Commander — Project Guide

## What this is

A mod of **Command & Conquer: Red Alert Remastered** that replaces the AI's
strategic decision-making with a local LLM (currently `qwen2.5:14b-instruct`
via Ollama, baked as `ra-commander`). The AI houses receive per-cycle
battlefield snapshots and the LLM picks strategies from a constrained menu.
Engine-side systems execute the LLM's orders (attack waves, defense building,
staging, flanking, superweapons). The long-term goal is a fine-tuned small
model (3b or 1.5b) making near-real-time strategic decisions.

## Architecture

```
Ollama (ra-commander model)
    ↑ JSON snapshot (every 15s real-time)
    ↓ JSON response (strategy per house)
LLMADVISOR.CPP (WinHTTP worker thread)
    ↕ g_advice[] shared state (CRITICAL_SECTION)
HOUSE.CPP (HouseClass::AI, per-house per-frame)
    → AI_Attack (wave dispatch)
    → Choose_Strategic_Target (HVT selection)
    → Execute_Staging (pre-push rally)
    → Enforce_Pursuit_Leash (chase control)
    → Check_Build_Defense (defense placement)
    → Try_Secret_Agent (Tanya + transport)
    → Snap_To_Nearby_HVT (chain-attack)
    → Finish Him (cripple detection)
    → Sledgehammer (anti-hoarding)
    → White Towel (surrender)
    → Apply_Tactical_Orders (per-role dispatch)
    → Apply_Stuck_Actions (unstick wedged units)
DLLInterface.cpp
    → Camera Director (heatmap-driven spectator cam)
    → AIOnlyMode (spectator setup)
    → Game speed multiplier (2× logic ticks)
```

## Key files

| File | Role |
|---|---|
| `REDALERT/LLMADVISOR.CPP/.H` | LLM integration: snapshot builder, WinHTTP POST to Ollama, response parser, advice storage, power grid (influence map), web stats writer |
| `REDALERT/HOUSE.CPP` | All AI behavior hooks: attack, defense, staging, flanking, recall, surrender, stuck detection, tactical orders, credit gifts, superweapon AI |
| `REDALERT/HOUSE.H` | HouseClass fields: IsSurrendered, AIUnitWheelStep, AISecretAgentPhase, etc. |
| `REDALERT/FOOT.CPP` | Squadmate call-for-help (Take_Damage broadcast), stuck tracking (LastSeenCoord/StuckSinceFrame) |
| `REDALERT/FOOT.H` | Per-unit stuck-detection state fields |
| `REDALERT/DLLInterface.cpp` | AIOnlyMode takeover, camera director, game speed multiplier, radar/shroud overrides, score-screen crash guards |
| `REDALERT/AIBOOST.CPP/.H` | INI-tunable knobs (GameSpeedMultiplier, AIOnlyMode, etc.) |
| `REDALERT/BUILDING.CPP` | Faction crossover (Iron Curtain / Chronosphere for all) |
| `Modelfile.ra-commander` | Ollama model definition (FROM qwen2.5:14b-instruct + system prompt + parameters) |
| `game_dashboard.html` | Live stats web widget (Tailwind + Chart.js, polls game_stats.json) |
| `last_game_banner.html` | Post-game analysis banner widget (reads last_game_analysis.json) |
| `score_training_data.py` | Training data scorer: reads JSONL logs, computes per-decision rewards, outputs training_pairs.jsonl |
| `CAMERA_FEATURE_FOR_STREAMING.md` | Camera system planning doc |
| `MOD_CHANGES.md` | Full change log |

## LLM strategies (current menu)

| Strategy | Effect | Engine implementation |
|---|---|---|
| `GROW` | Economy first, no attack | Suppresses waves |
| `ARMY_BUILD` | Build army, hold position | Default passive |
| `SIEGE_PREP` | Force V2/Artillery production | Unit wheel override |
| `PUSH_BUILDING` | Full wave attacks named target | AI_Attack dispatch |
| `PUSH_UNIT` | Wave focuses named unit type | AI_Attack dispatch |
| `STAGE_ATTACK` | Gather at midpoint rally, wait for 60% arrival | Execute_Staging + auto-promote |
| `BUILD_DEFENSES` | Prioritize pillbox/turret/tesla | Check_Build_Defense urgency |
| `SURRENDER` | Fire sale + kamikaze hunt | White Towel latch |
| `DEFEND` | Hold ground, no attack | Suppresses waves |
| `ABB` | Always Be Building Tanks | Unit wheel override |

## Engine override systems

These fire regardless of LLM output to prevent degenerate behavior:

| System | Trigger | Action |
|---|---|---|
| **Auto-aggression** | 3+ consecutive ARMY_BUILD/GROW cycles AND armor ≥ 20 | Force PUSH_BUILDING |
| **Sledgehammer** | Armor ≥ 30 AND no attack in 60s | Force PUSH_BUILDING, reset Attack=0 |
| **Finish Him** | Any enemy military_power < 5000 | Redirect Choose_Strategic_Target to that enemy |
| **Pursuit override** | Any AttackNow=true advice | Force pursuit=FULL (prevents leash from yanking waves) |
| **Recall bypass** | LLM says AttackNow=true | Skip Recall_Scarce_Units entirely |
| **Armor override** | Armor ≥ 25 OR credits > 20000 | Bypass the LLM passive veto in AI_Attack |
| **Early cooldown** | Frame < 9000 (10 game-min) | Override any attack to ARMY_BUILD |
| **Surrender cooldown** | Frame < 18000 (20 game-min) | Block all surrender triggers |

## Data pipeline

```
Game running
  → game_stats.json (every 4s, for live dashboard)
  → ra_decisions_YYYYMMDD_HHMMSS.jsonl (per-game, snapshots + responses + parsed)
  → LLM_ADVISOR.log (human-readable event log)
  → UNIT_MISSIONS.log (per-unit mission state dump)

Post-game:
  → python score_training_data.py --all
  → training_pairs.jsonl (scored input/output pairs for fine-tuning)
```

### Training pair format
```json
{
  "game": "ra_decisions_20260416_142812.jsonl",
  "frame": 5000,
  "house_id": 13,
  "input": { "id":13, "armor":25, "credits":4000, "enemies":[...], ... },
  "output": { "strategy":"PUSH_BUILDING", "target":"REFINERY", "pursuit":"FULL" },
  "reward": 0.63,
  "outcome": { "delta_own_power":2480, "delta_enemy_power":6320, "eliminations_in_window":[], "i_died":false }
}
```

### Reward components
- Enemy power loss: ×0.4 weight (biggest signal)
- Own power growth: ×0.3 weight
- Elimination bonus: +0.5 per kill
- Death penalty: -1.0
- Hoard penalty: -0.3 (ARMY_BUILD at 20+ armor, no progress)
- Correct BUILD_DEFENSES: +0.2 (low defenses + has CY)
- Premature SURRENDER: -0.5

## Build & deploy

```bash
# Build DLL (VS 2017 BuildTools, x86 Release)
MSBuild REDALERT/RedAlert.vcxproj /p:Configuration=Release /p:Platform=Win32 /p:WindowsTargetPlatformVersion=10.0.17763.0

# Deploy
copy bin\Win32\RedAlert.dll "C:\Program Files (x86)\Steam\steamapps\common\CnCRemastered\RedAlert.dll"

# Rebuild LLM model (after Modelfile changes)
ollama create ra-commander -f Modelfile.ra-commander

# Run training data scorer
python score_training_data.py --all
```

## Fine-tuning plan

**Current status:** 3,166 scored training pairs from 12 games. Need ~50 games (~4000+ pairs) for first fine-tune.

**Target pipeline:**
1. Collect 50 games with `qwen2.5:14b-instruct` (current)
2. Score all via `score_training_data.py`
3. Filter: drop reward < -0.8 (catastrophic), drop games with < 5 snapshots
4. Fine-tune `qwen2.5:3b` with QLoRA via Unsloth (~30 min on consumer GPU)
5. Export to GGUF → Ollama
6. Test: response time should drop from ~90s to ~5s
7. Collect more data with fine-tuned model → repeat

**Iterative improvement loop:**
```
Vanilla 14b → collect data → fine-tune 3b → collect better data → re-tune → ...
```
Each round: better decisions → better training data → better model.

**End goal:** qwen2.5:1.5b fine-tuned, ~2s per response, real-time strategic AI.

## Web dashboards

### Live stats (`game_dashboard.html`)
- Per-house cards: armor, infantry, credits, power, defenses, military power
- Strategy badge (color-coded per strategy type)
- Military power line chart (Chart.js)
- Serve: `python -m http.server 8080` from game directory
- URL: `http://localhost:8080/game_dashboard.html`

### Post-game banner (`last_game_banner.html`)
- Grade letter (A-F) + score bar
- Headline + findings
- Duration / eliminations / attack rate / cycles
- Signal tags (AUTO_AGGRO, SLEDGEHAMMER, etc.)
- URL: `http://localhost:8080/last_game_banner.html`

Both auto-refresh. Both designed for OBS Browser Source overlay.

## Streaming setup

1. Launch game, start skirmish (7 AI, AIOnlyMode=1)
2. Suicide starting units (game continues as spectator)
3. `python -m http.server 8080` in game folder
4. OBS: add Browser Sources for dashboard + banner
5. Camera director auto-follows combat (heatmap-driven, 10s dwell)
6. After game: `python score_training_data.py --all`

## Known issues / TODO

- **Target field quality:** ~30% of targets are still color/house names (GREEN, RED). Engine falls back to Choose_Strategic_Target. Fine-tuning will fix.
- **STAGE_ATTACK never picked by model.** In Modelfile but model doesn't adopt it without training examples.
- **Tactical_orders never emitted.** Same — needs fine-tuning to activate.
- **Nukes not firing.** NUKE_FIRE=0 across all games. Enable logic verified, cooldown timer should complete. Investigate.
- **Score-screen crash.** Mitigated (camera + IsDefeated guards), but monitor.
- **Game speed.** Currently 2× via GameSpeedMultiplier. Games still run 60-70 min. Target: 40-50 min. Investigate 3× stability.
- **Lean snapshot mode.** Not built yet. Would cut prompt from ~20KB to ~2KB, dramatically speeding up LLM responses. Build when response time is the bottleneck.
