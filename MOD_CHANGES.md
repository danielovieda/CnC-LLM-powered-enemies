# Red Alert AI Mod — Change Log

Comprehensive list of modifications made to `RedAlert.dll` (built from
`REDALERT/`). All changes target the AI's strategic, tactical, and economic
behavior, plus a handful of unit/building tweaks and one new superweapon.

---

## Build & deploy

- Build: `MSBuild CnCRemastered.sln /t:RedAlert /p:Configuration=Release
  /p:Platform=x86 /p:WindowsTargetPlatformVersion=10.0.17763.0` (VS 2017
  BuildTools)
- Deploy: copy `bin\Win32\RedAlert.dll` over the Steam install
  `C:\Program Files (x86)\Steam\steamapps\common\CnCRemastered\RedAlert.dll`

Files touched: `HOUSE.CPP/.H`, `FOOT.CPP`, `UNIT.CPP`, `BUILDING.CPP/.H`,
`BDATA.CPP`, `IDATA.CPP`, `DLLInterface.cpp`, `DISPLAY.CPP`,
`Resource/RedAlert.rc`.

---

## Economy

- **Silo capacity ×10** (`BDATA.CPP` Read_INI override on `STRUCT_STORAGE`)
- **Silos chained 1:1 with refineries** in build queue (no longer capped at 2)
- **Refinery placement near ore** — `Find_Cell_In_Zone` scans 13×13 for
  `LAND_TIBERIUM`; falls back to compact if no ore found
- **2 extra harvesters** spawned once AI has 2 war factories
- **Stale refinery auto-sell after 30 min** game time idle
  - New `BuildingClass::LastDockFrame` field, stamped in
    `UnitClass::Mission_Unload` when a harvester finishes dumping ore
- **`AI_Recovery`** (every 10 sec): when no refinery OR no harvester +
  insufficient cash → sells up to 4 buildings per pass from a priority
  ladder (superweapons → tech → defenses → barracks → war factory),
  cancels in-flight production, queues a new refinery
- **Collapse trigger**: 0 harvesters + 0 CY + 0 war factory + < $400 →
  `Fire_Sale` + `Do_All_To_Hunt`
- **Hard-difficulty harvester replacement bug fixed** (original code
  explicitly skipped harvester rebuild on Hard)

## Build order (phased)

Phased prioritizer at top of `AI_Building` `IsBaseBuilding` block. Each
phase queues its target at `URGENCY_CRITICAL`, beating all maintenance
HIGHs.

| # | Phase | Trigger |
|---|---|---|
| 1 | Barracks / Tent | none owned |
| 2 | Refinery #1 | none owned |
| 2.5 | Silo #1 | refineries > silos |
| 3 | Refinery #2 | < 2 refineries |
| 3.5 | Silo #2 | refineries > silos |
| 4 | War Factory | none owned |
| 5 | Radar Dome | none owned |
| 6 | First defense (turret > pillbox > flame) | 0 defenses |
| 6.5 | Interleaving defense | total_defenses < min(target_ratio, 50% of buildings) once war factory exists |
| 7 | Service Depot | none owned |
| 8 | 2nd Barracks | barracks < 2 |
| 9 | 2nd War Factory | war < 2 (gives the 2-factory speed bonus) |
| 10 | Tech Center | none owned |
| 11 | Refinery growth + silo chain | continuous, ratio-based |

After the phased prioritizer, the original maintenance rules run for
defenses, AA, tesla, superweapons, helipad, airstrip, etc.

- **Superweapons**: one-at-a-time queue after tech center exists
  (MSLO → Iron Curtain → Chronosphere). At `URGENCY_HIGH`.
- **Tech center retirement**: every ~60 sec, if AI has MSLO + (Chrono OR
  Iron Curtain), tech center is sold (no survivors).
- **Gap generator builds disabled** (debugging visibility).
- **Tech centers / superweapons removed from "sell first" emergency
  lists** (`AI_Raise_Money`, `AI_Raise_Power`).
- **Tech center & Radar bumped to URGENCY_HIGH** (were MEDIUM).
- **Defense composition rule**: heavy (Turret + Tesla) at 2:1 over light
  (Pillbox + Camo + Flame).

## Defense placement

- **25-cell → 15-cell box cap** from CY in `Find_Cell_In_Zone`.
- **Compact placement** for non-defense buildings: scored by closeness
  to nearest existing friendly building (snaps next to base).
- **Force ZONE_CORE for non-defense** in `Find_Build_Location` (was
  random across all zones).
- **Radius cap at 6 cells** in `Recalc_Center` (stops feedback loop).
- **Exposure-aware zone selection**: defenses skip zones < 40% open
  (terrain / map edge facing). Multi-radii arc sampling.
- **Attack pressure tracking** per zone (`ZoneAttackPressure[]` in
  HouseClass): incremented in `AI_Reactive_Defense` when enemies are
  detected near friendly buildings; decays 10% / 30s. Added to
  `zonerating` so defenses move toward zones actively under attack.
- **Defense ring at fixed 6-cell radius from CY** (was "furthest from
  center" which dumped defenses at outer building edge).
- **3-cell spacing** between defensive buildings.
- **AA cluster near valuable buildings** with **4× distance bonus on
  CY** so AA overwhelmingly orbits the CY.
- **Sell defenses without survivors** (`IsSurvivorless = true` before
  `Sell_Back`) so no extra infantry clog the base.
- **Tesla coils never sold** (removed from sell list).
- **Sell order**: flame → pillbox → camo pillbox → turret → SAM →
  AAGun.

## Aggression

- **Wave dispatch lottery removed** (`HouseClass::AI_Attack`). Stock had
  `shuffle = !((no buildings) || 33% chance)` AND each unit then rolled
  75% to actually go — net ~50% of the army committed per wave. Now
  `shuffle = false`, `forced = true`: every armed unit goes every wave.
- **Wave cadence tightened ~33%** — `Attack` timer now picks
  `Random_Pick(TICKS_PER_MINUTE/3, TICKS_PER_MINUTE*4/3)` (stock was
  `/2 .. *2`). Combined with the dispatch fix, ~doubles offensive
  pressure.
- **AI starting-credits bonus +10000** — one-shot bump in
  `HouseClass::AI` for non-human houses, gated by new
  `IsAIBoostedCredits:1` flag. So a 10000-credit lobby gives AI
  players 20000.
- **Min-armor attack gate** — `AI_Attack` early-returns and re-checks
  in 45s while AI has fewer than 10 combat vehicles
  (`CurUnits - harvesters - MCVs`). Stops the trickle-infantry-into-
  Tesla-coils failure mode.
- **Grunt infantry deprioritized** — `AI_Infantry` IsBaseBuilding
  block sets Value = 0 for E1/E2/E3/E4 (rifle, grenadier, rocket,
  flamer). Specialists (engineer, medic, mechanic, dog, Tanya, thief)
  unchanged. Barracks output now feeds support roles, tanks do the
  killing.

## Tactical AI

- **`Choose_Strategic_Target`**: picks attack target by faction-aware
  scoring. Power plants prioritized if enemy has 3+ powered defenses
  (Tesla + SAM + AAGun). Otherwise CY → MSLO/Chrono/Iron → Tech →
  War Factory / Airstrip / Helipad → Refinery. Bias toward weakest
  enemy perimeter zone.
- **"Cull the weak"** in enemy selection: enemy scoring flipped to
  prefer SMALLER opponents (was bigger).
- **`AI_Reactive_Defense`** (every 5 sec): scan for enemies within 8
  cells of friendly buildings; recall up to 4 idle units (10 for CY)
  within 20 cells, assign `MISSION_HUNT` against the attacker.
- **`AI_Air_Strike`** (every 10 sec): all owned aircraft with weapon &
  ammo & no current target → assigned `MISSION_ATTACK` at the
  strategic target.
- **`AI_Demo_Trucks`** (every 8 sec): every owned demo truck not
  already targeting a building → `MISSION_ATTACK` against the
  strategic HVT. Never targets harvesters / units.
- **Chase-into-base abort** in `FootClass::Mission_Attack`: AI unit
  pursuing a mobile target abandons chase if health < yellow AND 2+
  hostile armed structures within 9 cells.
- **`ATTACK_PREP_PROTOCOL` disabled** (early-returns) — wasn't
  behaving as intended.
- **Map reveal at scenario start** for the human player (testing).

## Anti-stuck mechanisms

- **`Super_Unstick`** (every 20 sec, AI only):
  - **Pass 1** — production-building exit sweep: idle non-harvester
    units within 9 cells (refinery) or 6 cells (other) get scattered.
  - **Pass 2** — base-interior geofence: idle armed units in
    ZONE_CORE redirected to `Where_To_Go` perimeter (skipped if 2+
    friendlies within 3 cells, so squads aren't broken).
  - **Pass 3** (now `Harvester_Watchdog`) — separated, runs for ALL
    houses; see below.
  - **Pass 4** — cluster jam breaker: 3+ idle vehicles or 5+ infantry
    within 2 cells of each other → simultaneous Scatter on all
    members.
  - **Pass 4a** — harvester right-of-way: idle units on ore tiles or
    within 5 cells of an owned harvester get scattered.
- **`Harvester_Watchdog`** (every 20 sec, ALL houses): re-kicks
  harvesters that fell out of `MISSION_HARVEST` (e.g., damaged into
  `MISSION_GUARD`). Sets `TarCom = self` for full harvesters so
  `MISSION_HARVEST`'s LOOKING state immediately routes to FINDHOME
  (built-in shortcut).
- **Aggressive unstick**: a harvester caught by the watchdog
  one-shot-kills any friendly infantry within 2 cells before being
  re-kicked.
- **Harvesters crush friendly infantry** in pathfinding
  (`UnitClass::Can_Enter_Cell` allied case override) and damage
  application (`Overrun_Square` ally check bypassed for harvesters).
- **`UnitClass::Mission_Attack`** chase-abort guard (see Tactical).

## Unit / Infantry tweaks

| Unit | Change |
|---|---|
| **Tanya** | Primary = Colt45 (anti-personnel), Secondary = Dragon (anti-armor/air). Cost $1500. Max 2 per house. Dragon damage globally +50% |
| **Phase Transport** | Armed with Dragon. Cost $1500. Prerequisite cleared, level 5, Ownable = all factions. Max 2 per house |
| **Medic** | Available to all factions (Ownable override). Build target = 1 per 12 combat infantry, floor 1 if 5+ infantry |
| **Mechanic** | Available to all factions. Build target = 1 per 10 vehicles (excluding harvester), floor 1 if 5+ vehicles, cap 4 |
| **MAD Tank** | Banned from AI builds |
| **Minelayer** | Banned from AI builds |
| **Demo Truck** | Allowed |
| **Dogs** | INFANTRY_DOG filter removed; weighted build (target 3 if kennel exists) |
| **MCV** | AI only builds when CY = 0. Spare MCVs (with CY existing) auto-killed every 30s |
| **Top-3 strongest** unit picker in `AI_Unit` IsBaseBuilding (cost-based) |

Quantity caps for special units (Tanya, Phase) enforced in:
- `HouseClass::Can_Build` (sidebar gating)
- `HouseClass::Begin_Production` (production-start gating)
- Sidebar refresh triggered in `Tracking_Add` / `Tracking_Remove`

## Buildings

- **Forward Command Post** repurposed as a "power-line outpost":
  $100, `Adjacent = 6`, requires tech center, all factions, level 5.
- **Defensive buildings sight range** boosted to 8 (was ~3-4) for
  cloak detection.
- **Radar reveals cloaked enemies** within 10 cells, runs every 2s
  for all houses (`Radar_Reveal_Cloaks`).

## Ion Cannon (new superweapon)

Repurposed `SPC_GPS` slot.

- **Click-target** like the nuke (added `SPC_GPS` case to
  `Place_Special_Blast`, cursor + click handlers in `DISPLAY.CPP`,
  reuses `ACTION_NUKE_BOMB` cursor)
- **Auto-fire** for AI houses (picks `Choose_Strategic_Target`)
- **Prerequisite**: `STRUCT_IRON_CURTAIN` (Soviet only)
- **Recharge**: `Rule.NukeTime × 1.5` (≈21 min default)
- **Removed** from sidebar if Iron Curtain is destroyed
- **Visual**: `ANIM_ELECT_DIE` (tesla bolt) + `ANIM_ATOM_BLAST` + 3×
  scattered `ANIM_MUZZLE_FLASH`
- **Sound**: `VOC_TESLA_ZAP` + `VOC_KABOOM1`
- **Effect**: 400 HE damage at target cell, 6-cell sight reveal

## LLM strategic advisor (experimental)

New module `LLMADVISOR.CPP/.H` posts an AI house's state snapshot to a
local Ollama server every 90s real time and parses a structured
advice response. Round-trip only for now — game does not yet act on
the advice (logged to `LLM_ADVISOR.log` next to the binary).

- **Worker thread + WinHTTP** session/connect handles opened once at
  startup (`LLMAdvisor_Init`, called from `INIT.CPP` after
  `AIBoost_Init`). Worker waits on an event, sends one POST per
  publish, never blocks the game thread.
- **Game-thread tick** (`LLMAdvisor_Tick(this)`) called from
  `HouseClass::AI` for every house. Self-throttles globally to one
  publish per `PUBLISH_INTERVAL_MS` (90s) — first AI house to call
  inside the window wins.
- **Snapshot** is JSON: own + strategic-enemy buildings/units/credits/
  power. ~1-2KB. Built via `LLM_BCount/LLM_UCount/LLM_Power/LLM_Drain`
  accessors added to `HouseClass` (read-only public wrappers around
  the private `BQuantity/UQuantity/Power/Drain` fields).
- **Endpoint**: `http://127.0.0.1:11434/api/generate` with
  `format: "json"`. Default model `qwen2.5:14b-instruct`. No
  config file yet; constants live at the top of `LLMADVISOR.CPP`.
- **Response parser** is a hand-rolled minimal JSON extractor (no lib
  dep). Validated through enum tables (`UNIT_NAMES`, `STRUCT_NAMES`)
  — anything off the menu maps to `UNIT_NONE`/`STRUCT_NONE`.
- **Shared advice struct** `LLMAdvice` (BuildNext / BuildStruct /
  AttackNow / TargetPriority) lives behind a critical section.
  `LLMAdvisor_Snapshot_Advice()` returns a copy. Game consumption
  hooks deferred to next iteration.
- **Logs** `LLM_ADVISOR.log` next to the binary on every POST + parse.
- **Ollama not running** → POST fails, advice stays empty, game runs
  exactly as before. No regression risk.
- **Consumption hooks** (now wired):
  - `AI_Unit` — after the top-3 strongest picker sets `BuildUnit`,
    override with `advice.BuildNext` if `Can_Build` + affordable.
  - `AI_Building` — same pattern after the urgency-driven pick;
    override `BuildStructure` with `advice.BuildStruct`.
  - `AI_Attack` min-armor gate — bypassed when `advice.AttackNow`
    is true and the advice is < 3 minutes old (lets the model exploit
    windows the heuristic can't see, e.g. enemy power-down).
- **Multi-house "commander" framing**: snapshot enumerates ALL active
  AI houses (under `"ai":[...]`) and human players (`"humans":[...]`).
  System prompt: "You are a military commander. Multiple AI houses
  are under your command... issue orders to each independently."
  Response is keyed by `"house_<id>"` per AI house. Worker walks
  every possible HousesType, brace-matches each block, parses, and
  stores in per-house `g_advice[HOUSE_COUNT]`. `Snapshot_Advice` now
  takes a `house_id`; on-screen banner shows the country name
  (`LLM[USSR]: build MEDIUM_TANK, attack!`).
- **Not yet wired**: `target` field (would need to bias
  `Choose_Strategic_Target`'s priority ladder).

## Lobby

- **AI faction defaults to random** in skirmish (`DLLInterface.cpp`
  player-info loop overrides `House` for AI players from a list of 8
  playable countries).

## Misc engine workarounds

- `CCPtr<HouseClass>` vs raw pointer comparison casts (`(HouseClass *)b->House != this`) to avoid `GUID::operator!=` ambiguity in newer
  Windows SDKs.
- `RedAlert.rc`: `afxres.h` → `winres.h` (MFC dependency removed).
- Build target SDK: `WindowsTargetPlatformVersion=10.0.17763.0`.

## Movement-layer engine fixes (deeper than mission state machines)

These are surgical patches to the path/movement system that should
help all units, not just harvesters. Need real-game testing to
confirm impact.

| # | File | Change |
|---|---|---|
| 1 | `DRIVE.CPP Start_Of_Move` + new `MovingBlockTries` on `FootClass` | Cap consecutive `MOVE_MOVING_BLOCK` retries at 4 — then force `Path[0] = FACING_NONE` so `Find_Path` recomputes. Counter resets on successful move. Stops "blocker disappeared but cached path is stale" infinite wait. |
| 2 | `CELL.CPP Occupy_Up` | When unlinking an object that isn't found in the cell's occupier chain, still clear its `Next` pointer. Prevents stale links from corrupting OTHER cells' chains (phantom occupants). |
| 3 | `FOOT.CPP Basic_Path` | Save and restore `PathThreshhold` around the path-search loop. Stops escalated thresholds from persisting across calls (which would let units accept progressively worse paths). |
| 4 | `DRIVE.CPP` path-failure branch | When `NavCom` is cleared due to hard path failure AND the unit is a harvester in `MISSION_HARVEST`, re-`Assign_Mission(MISSION_HARVEST)` so the state machine re-derives a destination instead of silently parking. |
| 5 | `DRIVE.CPP While_Moving` | Explicitly clear `IsDriving = false` BEFORE the `Mark_Down` / `Per_Cell_Process(PCP_END)` / `Mark_Up` window at end-of-move so any callbacks see consistent state. |

## Session 2 (April 14-15) — engine rebalance + LLM polish

Aggregated changes from extended testing & code review.

### Engine production / build pacing

- **AI build speed: 42.5% of normal time** (~2.35× faster). Stock RA
  silently slowed AI by up to 2× via `IsBuildSlowdown`; that's killed
  outright and replaced with a flat speed-up. `TECHNO.CPP Time_To_Build`.
- **Top-3 strongest unit picker → faction wheel**. Was random-among-top-3
  by cost (single-type clumps). Now per-faction weighted rotation produces
  combined arms:
  - **Soviet** wheel (13 slots): Mammoth ×4, Tesla Tank ×3, V2 ×2, Heavy ×4
  - **Allied** wheel (11 slots): Medium ×6, Chrono ×1, Artillery ×2, Light ×2
  - APC removed from default wheel — utility, not combat
  - DEMO_TRUCK excluded entirely (fragile + slow + no AI escort logic)
  - `AIUnitWheelStep` (new `unsigned char` on HouseClass) advances per
    `AI_Unit` call; step indexes into flattened wheel; first
    Can_Build + affordable wins.
- **Chrono Tank effective-cost demote**: $2400 → $700 in the picker only
  (real cost unchanged) so Allied AI prefers MEDIUM_TANK over Chrono.
- **Primary-factory rotation BUG FIX**: `AICurrentSelectedWeap++` was
  placed AFTER the `if (BuildUnit != UNIT_NONE) return` guard, so
  rotation only advanced when BuildUnit cleared. Result: only WF#1
  was ever primary. Moved rotation above the guard in `AI_Unit`,
  `AI_Infantry`, `AI_Vessel`, `AI_Building` — each war factory now
  truly parallelizes.
- **Allied tank rebalance** (`HouseClass::AI` Frame==30):
  - Medium Tank HP 300 → **400**
  - Light Tank HP 300 → **350**
  - Chrono Tank cost $2400 → **$1800**

### Phased prioritizer reorder

- **PHASE 0 — Power emergency** preempts ALL phases. If `Power < Drain`
  (active brownout) the very next building queued is a power plant.
- **2nd War Factory moved BEFORE defense interleaving** — was being
  starved indefinitely by the defense ratio rule.
- **Tech Center moved BEFORE defense interleaving** — once WF + Radar
  exist, tech is queued immediately.
- **Superweapons (MSLO → IC/Chrono) added as own phase** before defense
  interleaving — was never reached previously, now auto-builds when tech
  exists.
- **Power urgency scales with severity** in routine build choice:
  CRITICAL when below drain, HIGH within 50, MEDIUM within PowerSurplus.

### Defense interleaving — milestone quota (replaces ratio rule)

Was: `td < target && td < half_buildings` chasing 50% of CurBuildings,
queueing defenses every cycle and starving tech/superweapon phases.

Now defenses unlock in **bursts at strategic milestones**:

| Milestone | Defenses unlocked | Cumulative |
|---|---|---|
| 1st War Factory | +3 | 3 |
| 2nd War Factory | +5 | 8 |
| Tech Center | +3 | 11 |
| MSLO | +3 | 14 |
| Iron Curtain / Chronosphere | +3 | 17 |

When a defense is destroyed, `td` drops, the loop fires next tick to
rebuild back to quota (auto-rebuild without explicit memory).

### Tesla coil for Soviet (was missing)

- Phase 6 first-defense chain: was `TURRET → PILLBOX → FLAME` (Allied
  failed at TURRET, Soviet fell straight to flame). Now
  `TURRET → TESLA → PILLBOX → FLAME`.
- Phase 6.5 heavy-defense chain: was `TURRET` only (Soviet got nothing).
  Now `TURRET → TESLA`.
- Tesla power gate loosened from `Power_Fraction() >= 1` to `>= 0.8`
  so Tesla queues even with slight power tightness.

### Refinery placement — 1-cell spacing

`Find_Cell_In_Zone` now requires Chebyshev distance ≥ 4 cells from
existing friendly buildings before accepting a refinery cell. Building
footprints are 2-3 cells, so this guarantees ≥1 clear cell between
the refinery and neighbors. Was: refineries jamming against war
factories, blocking harvester docking.

### Harvester targeting — true fix

- `TechnoClass::Evaluate_Object` (TECHNO.CPP:1721): AI-only harvester
  value `/= 8` BEFORE the enemy-owned ×3 and outside-base ×2
  multipliers apply. Stock RA scoring made harvesters ~10× more
  attractive than a tank in the enemy base — opening waves
  consistently veered off to chase them. Now harvesters are at the
  bottom of ground-unit autotarget priority. Human targeting unchanged.
- `Find_Juicy_Target` (HOUSE.CPP:9388, aircraft path): harvester
  preference flipped from `val /= 2` to `val *= 4` (deprioritize).
- `AIHarvesterHuntMadness` 5 → **0** (the random "5% chance per wave
  to switch to harvester-hunting mode" disabled).

### Attack timing & wave dispatch (LLM-aware)

- **Garrison floor raised**: 6 → **8** (always stays home).
- **Min armor to attack** (no LLM): 12 → **20** (need real army first).
- **LLM-authorized attack gate**: 8 → **16** (garrison + 8).
- **50% garrison rule**: dispatch cap is now `min(armor − floor, armor / 2)`.
  So even with 60 vehicles, only 30 leave (was 52). Stops "AI sends
  everything and gets back-doored" failure mode.
- **AttackNow=false now actually vetoes attacks**. DEFEND, GROW,
  ARMY_BUILD, SIEGE_PREP all return early from `AI_Attack` and push
  the wave timer out 60s. PUSH_BUILDING / PUSH_UNIT / ABB allow waves.
- **Focus-fire DOESN'T lock TarCom** anymore. Was setting
  `Assign_Target(strategic)` which made units single-mindedly pursue
  the building while enemy tanks shot them. Now only `ArchiveTarget`
  + `Assign_Destination` are set — units autotarget threats en route
  via MISSION_HUNT and gravitate to the strategic target when free.

### Recovery + white flag tightening

- `AI_Recovery` actively queues HARVESTER when refinery + WF exist but
  harvester count = 0 (was relying on side-effect of refinery rebuild).
- New WF rebuild path: if no harvester AND no WF → queue WF first.
- Refinery-as-last-resort sale: if `no_harvester AND no_war_factory AND
  BQuantity[REFINERY] > 1`, sells extra refineries to fund WF rebuild.
- **White flag (Fire_Sale + Do_All_To_Hunt)** trigger relaxed: now
  `no harvester + no CY + no combat units (CurUnits+CurInfantry==0) +
  < $400`. Removed the `no WF` requirement so AI concedes faster on
  truly lost games.

### Mechanic build cap — out-of-bounds bug

`INFANTRY_MECHANIC` is past `INFANTRY_RA_COUNT = INFANTRY_SHOCK`, but
`HouseClass::IQuantity[INFANTRY_RA_COUNT]` is sized one short — so
`IQuantity[INFANTRY_MECHANIC]` was reading uninitialized memory. The
"cap at 4 mechanics" check was always non-deterministic. Fixed by
counting mechanics directly from the `Infantry` walker instead of
trusting the array.

---

## LLM Strategic Advisor

A live integration that lets a local LLM (Ollama) command AI houses
during skirmish. The model picks **strategies + targets**; the engine
handles execution.

### How to use

**Setup (one-time)**:
1. Install [Ollama](https://ollama.com) (Windows installer).
2. Pull the base model and bake the custom `ra-commander` model from the
   repo's Modelfile:
   ```bash
   ollama pull qwen2.5:14b-instruct
   ollama create ra-commander -f Modelfile.ra-commander
   ```
3. (Optional) Pin the model so it doesn't unload from VRAM:
   ```powershell
   [Environment]::SetEnvironmentVariable("OLLAMA_KEEP_ALIVE", "24h", "User")
   ```

**Run-time**:
- Ollama runs as a background service on `localhost:11434` — always on,
  no need to launch separately.
- Start a skirmish. The advisor auto-fires every 20 seconds (real time)
  per active AI house cycle.
- Game pauses → no POSTs (advisor detects via `Frame` not advancing).
- Ollama down → POSTs fail silently, AI runs on engine heuristics
  alone (no regression).

**Monitor**:
- Tail the log: PowerShell:
  ```powershell
  Get-Content -Wait -Tail 50 "C:\Program Files (x86)\Steam\steamapps\common\CnCRemastered\LLM_ADVISOR.log"
  ```
- On-screen banner per advice cycle: `LLM[USSR/RED]: PUSH_UNIT -> MAMMOTH_TANK (enemy_threat_present)`
- GPU load: `nvidia-smi -l 2` to confirm the model is using VRAM.

### Architecture

- **Worker thread + WinHTTP** to `http://127.0.0.1:11434/api/generate`.
  Game thread never blocks on the network.
- **Snapshot built on game thread** every 20s — full state of all AI
  houses (id, country, color, credits/economy trends, power balance,
  buildings, units, army totals, can_build menus, enemy intel).
- **Hierarchical tech tree** (~5KB) sent every request — each building
  shows `requires`/`produces`/`unlocks`. Stats pulled live so any
  rule overrides flow through.
- **Strategy enum** (closed set, no free-form): GROW, ARMY_BUILD,
  SIEGE_PREP, PUSH_BUILDING, PUSH_UNIT, DEFEND, ABB.
- **Reason codes** (closed enum of 14 + log-mined aliases via fuzzy
  match): low_credits, firepower_advantage, enemy_threat_present, etc.
- **Targets COPIED from snapshot lists** — `target` from
  `enemy_buildings_present[]`, `target_unit` from `enemy_threats[]`.
  Hallucination impossible (off-menu values map to NONE).
- **Multi-house "commander" framing**: one prompt sees all AI houses
  + the human; emits `house_<id>:{...}` per AI.
- **Phantom-house filter**: model sometimes hallucinates IDs;
  worker silently drops any house with `CurBuildings + CurUnits +
  CurInfantry == 0` or that's marked human.
- **Fuzzy matcher**: exact (case-insensitive) → normalized
  (strip spaces/underscores/dashes) → substring fallback → log MISS.
  Log-mined aliases baked into the dictionary across sessions.
- **Reasoning-model `<think>` strip**: deepseek-r1 wraps reasoning in
  `<think>...</think>` before answer; worker skips past closing tag
  before parsing JSON.
- **Markdown fence strip**: scans for first `{` and last `}` to
  tolerate ``` ```json wrappers ```.

### Strategy semantics (engine consumption)

| Strategy | Engine action |
|---|---|
| `GROW` | No attack veto; engine builds via wheel; defense interleaving fires at milestones |
| `ARMY_BUILD` | No attack; engine builds via wheel |
| `SIEGE_PREP` | No attack; force `BuildUnit = V2_LAUNCHER` (Soviet) → fallback `ARTILLERY` (Allied) |
| `PUSH_BUILDING` | Attack wave fires; `target` building used as strategic anchor; all dispatched units focus-walk to it |
| `PUSH_UNIT` | Attack wave fires; `target_unit` enemy unit type used; wave gangs on closest matching enemy |
| `DEFEND` | Attack veto for 60s; engine continues defensive build |
| `ABB` | "Always Be Building Tanks" — engine wheel produces best-mix armor; no attack forced |

### Group attack mechanics

- **Rally point**: midpoint between AI base center and target. Units
  dispatched to rally first (cluster up), then engage.
- **Garrison enforcement**: ≥8 vehicles + 50% rule always stay home.
- **TarCom NOT locked**: units retaliate against enemies en route
  while still gravitating to the strategic target.

### What's NOT wired (deferred)

- Naval — no submarine/cruiser/etc. in tech tree or strategies.
- Aircraft — helipad/airstrip are in the tree but no air strategy.
- Sell-building command — LLM can't tell AI to sell over-built / blocking
  structures.
- Per-unit micromanagement — no "move tank #5 to (40, 20)".
- Multi-AI coordination — no `REINFORCE(other_house_id)` strategy.

### Tuning files

- `LLMADVISOR.CPP` `OLLAMA_MODEL` constant: switch model.
- `LLMADVISOR.CPP` `PUBLISH_INTERVAL_MS`: cadence (default 20s).
- `AIBOOST.INI` next to the binary (optional): runtime-tunable knobs
  (chrono group-jump count, IQ boost, harvester settings, etc.).
  See `AIBoost_Init` for the full list.

### Diagnostic log fields

`LLM_ADVISOR.log` contains:
- `init complete` — advisor started for this game
- `tech tree reference built (N bytes)` — one-shot per game
- `POST -> ollama (body=N bytes)` — outgoing request
- `RAW response (N chars)` — model's raw reply (pre-strip)
- `dropped advice for non-AI house N` — human filter
- `dropped advice for phantom AI house N` — invented IDs
- `FUZZY_HIT [reason] 'X' -> Y` — case/normalize variant rescued
- `FUZZY_SUB [reason] 'X' -> Y` — substring match rescued
- `FUZZY_MISS [reason] 'X'` — unmatched (candidate for dictionary)
- `ADVICE house=N strategy=S reason=R target=T target_unit=U attack_now=B`
  — final per-house parsed advice
- `parsed N house block(s)` — total successful parses for the cycle
- `WARN no house_* keys found` — model returned no usable advice

---

## Session — AI-only spectator, LLM pursuit/stuck control, intermediate-base flanking

### Spectator / AI-only mode fixes
- **Game-end bypass when spectator dies** — `HOUSE.CPP:5824` guard keeps
  the match running when the hijacked player house is destroyed under
  `AIBoost.AIOnlyMode`. Only the `num_alive == 1` single-faction-left
  condition ends the game. Verified `MPlayer_Defeated`, `ProgEndCalled`,
  EXIT event, and `Scen.IsOneTimeOnly` paths are all safe.
- **Minimap / radar for spectator** — three patches in `DLLInterface.cpp`:
  - `Debug_Unshroud = true` in the AIOnlyMode takeover block (~1172)
    reveals the whole map for both legacy + Glyphx renderers.
  - `sidebar->RadarMapActive = true` forced under AIOnlyMode (~4463)
    keeps the minimap widget live without requiring a radar building.
  - `player_info->IsDefeated = false` reported to Glyphx under
    AIOnlyMode (~6344) so the HUD doesn't hide itself after the
    hijacked house dies. Real `IsDefeated` on the HouseClass is
    untouched so `num_alive` counting still works.

### LLM cadence
- Publish interval 20s → **15s** (`LLMADVISOR.CPP`, `PUBLISH_INTERVAL_MS`).

### LLM pursuit posture (chase limiter)
- New `AIPursuit` enum (`HOLD`/`LOCAL`/`FULL`) + `Pursuit` field on
  `LLMAdvice` (`LLMADVISOR.H`).
- Schema adds `pursuit` to per-house response object. Prompt explains
  when to pick each value (DEFEND/low-armor → HOLD; normal → LOCAL;
  PUSH with ≥15 armor → FULL). Fuzzy-lookup table with aliases
  (NONE/NEVER/STAND → HOLD, BASE/NEAR → LOCAL, CHASE/PURSUE → FULL).
- `LLMAdvisor_Get_Pursuit(house_id)` accessor; returns LOCAL as default
  so even pre-LLM AI stops chasing runaways.
- `HouseClass::Enforce_Pursuit_Leash()` — every ~1s per AI house,
  clamps owned units/infantry on MISSION_HUNT or MISSION_ATTACK whose
  TarCom is outside the posture's radius from `Center`. Drops target,
  sets MISSION_GUARD_AREA.
  - HOLD  → 0-cell radius (any chase pulled).
  - LOCAL → 8-cell radius from base center.
  - FULL  → no-op.
  - Skips harvesters, MCV, chrono tanks, Tanya, specialists.
- ADVICE log line now includes `pursuit=`.

### Stuck-unit detection + LLM intervention
- Per-unit state carved from `FootClass::SaveLoadPadding` (8 bytes):
  - `COORDINATE LastSeenCoord`
  - `unsigned long StuckSinceFrame`
  - Constructor init added in `FOOT.CPP`.
- `HouseClass::Update_Stuck_Tracking()` — ~1s tick, bumps counter for
  units/infantry whose Coord hasn't changed while they have a NavCom
  or TarCom (idle/guard units don't count as stuck).
- `HouseClass::Collect_Stuck_Units(cells, types, max)` — returns up to
  8 cells whose owning unit has been frozen >30s (900 frames). Infantry
  encoded with `0x10000` bit so caller can distinguish.
- **Snapshot JSON** — each AI house now emits
  `"stuck":[{"ref":"s<cell>","type":"HARVESTER","x":42,"y":38},...]`.
- **LLM schema** — optional `stuck_actions:[{ref,action}]` with enum
  `scatter` | `recall` | `abandon` | `teleport`. Prompt documents each.
- **Parser** — manual bracket walk (not the `Find_String_Field` style);
  fills up to 8 `{Cell, Action}` slots in `LLMAdvice::StuckActions[]`.
- **`HouseClass::Apply_Stuck_Actions()`**:
  - `scatter` → MISSION_MOVE to random passable cell within ±6.
  - `recall` → MISSION_MOVE to base `Center`.
  - `teleport` → `Limbo`+`Unlimbo` near Center, ring-searching outward.
  - `abandon` → `Limbo()` + `delete`.
  - Resets `LastSeenCoord`/`StuckSinceFrame` so unit doesn't re-trigger.
  - `LLMAdvisor_Clear_Stuck_Actions(id)` drains the action list.
- Hooked into `HouseClass::AI` every ~1s (detect) and ~4s (apply).
- No engine-side fallback yet — if LLM is silent on a ref, unit waits
  for the next cycle.

### Wave "chicken out" fix + HVT chain-attack
- **Skip PHASE 1 re-rally when already engaged** (`HOUSE.CPP` ~8091).
  After a wave destroyed its HVT, the next wave was pulling units who
  were still sitting inside the enemy base back to the midpoint rally,
  creating an attack→return→attack dance. Added an `already_engaged`
  check: if the unit is within 8 cells of the new strategic target OR
  within 10 cells of the enemy's `Center`, skip PHASE 1 and go straight
  to PHASE 2 MISSION_HUNT.
- **`HouseClass::Snap_To_Nearby_HVT()`** — per-unit target-snap sweep,
  fires every ~2s per AI house. For owned units in MISSION_HUNT /
  MISSION_ATTACK with empty TarCom, scans enemy buildings within 15
  cells and auto-retargets to the highest-priority-closest one. HVT
  priority ladder: CY/superweapons/tech > war factory/refinery/
  airstrip/helipad > power > barracks/radar > Tesla > fixed defenses.
  Sets `Assign_Target` + `ArchiveTarget` + `Assign_Destination` +
  `MISSION_HUNT`. Skips harvesters/MCV/medics/mechanics/renovators.

### LLM reliability pass (post-20260415_165823 log review)
Investigation of `ra_decisions_20260415_165823.jsonl` surfaced three
failure modes — 60% of cycles produced zero parsed decisions, the
firepower ratio was returning 5- and 6-digit values, and only 9.6% of
decisions were attack-enabling. Follow-up fixes:
- **`firepower_ratio_pct` clamp + baseline fix** (`LLMADVISOR.CPP`).
  `Compute_Strongest_Human_Firepower` renamed in spirit — now considers
  any active house (was human-only, which collapsed to denominator=1 in
  AI-only mode and produced ratios up to 479,500). Result clamped to
  `[0, 1000]`.
- **Per-cycle house-ID reminder** (`Build_Ollama_Body`). Scans
  `snapshot["ai"][].id` and builds a top-of-prompt mandate:
  `"MANDATORY KEYS FOR THIS RESPONSE: house_13, house_14, ..."` plus
  a bottom-of-prompt "FINAL REMINDER" echo. Stops the model from
  hallucinating `house_4`/`house_5`/`house_12` from the few-shot
  example IDs. Explicit count check: "response MUST contain EXACTLY N
  top-level keys — if fewer, you have FAILED the task".
- **Hallucinated-ID detector** (worker parse path). Post-parse pass
  scans inner JSON for every `"house_N"` key and logs
  `HALLUCINATED house_N (not in current AI set)` when the ID doesn't
  resolve to an active AI house with presence. Makes it visible in
  `LLM_ADVISOR.log` whether the fix is holding.
- **Stale-advice aging tightened** — 180s → 45s (3 cycles @ 15s) at
  all three consumer sites in `HOUSE.CPP` (7872, 7927, 9353). The
  fallback is implicit (advice persists per-house across cycles and a
  missed house keeps its prior entry); tightening the window means if
  the LLM keeps ignoring a house for 3+ cycles, that house drops to
  engine defaults rather than acting on ancient advice.

### Spectator radar static fix (follow-up)
`DLLInterface.cpp:~6441`. `player_info->IsRadarJammed` forced to
`false` under `AIOnlyMode`. Under the hijacked-player setup the house
has no radar building so the base radar code reports jammed=true even
with `IsGPSActive` + `RadarMapActive` set; Glyphx was rendering the
jam-static effect as the minimap texture. Explicit override here
keeps the minimap clean regardless of base-radar state machine flips
or gap-generator jamming auras.

### Opportunistic-strike awareness (enemy_exposure)
- New `Append_Enemy_Exposure(self, ...)` in `LLMADVISOR.CPP` emits, for
  every non-ally active house, a row with `total_armor`, `home_armor`
  (within 10 cells of their Center), `deployed_armor` (>10 cells),
  `exposure_pct`, and base cell coords. Spliced into each AI house's
  snapshot row alongside `enemy_targets` / `enemy_threats`.
- Prompt adds scenario F (opportunistic strike) and a rules block for
  reading `enemy_exposure`: `exposure_pct >= 60` + `home_armor <= 4` is
  a "push if you have any armor" signal; raw firepower totals should be
  ignored when exposure is high. Lets the LLM override "don't attack,
  they have too many units" when those units aren't home.
- Reuses the existing `enemy_defenseless` reason code.

### Intermediate-base flanking (option A — rally deflection)
- Extended the flank-rally compute in `HouseClass::AI_Attack` (~7937).
- After the soft-side rally cell is picked, we scan third-party enemy
  houses (not us, not ally, not target's owner). For each, compute a
  crude base center by averaging building coords.
- Projects each base center onto the segment from our Center to the
  rally. If projection falls inside the segment AND perpendicular
  distance is within an 8-cell corridor, the base is "in the way".
- The strongest-in-the-way intermediate (by building count) pushes the
  rally ~12 cells perpendicular to the main axis, on the opposite side
  of itself. Engine's pathfinder now routes around the intermediate
  base instead of charging through its defenses.
- Cheap integer perpendicular (no sqrt); magnitude normalized via
  `|sx|+|sy|`. Single-intermediate case; gauntlet scenarios may need a
  NavQueue-waypoint upgrade later.

---

## Session — Model swap, engine overrides, streaming, training pipeline (2026-04-15/16)

### Model swap: deepseek-r1:7b → qwen2.5:7b-instruct
- deepseek-r1 spent budget on `<think>` tokens, 100% ARMY_BUILD fallback.
  Switched to qwen2.5 instruct family — no reasoning overhead, strong JSON.
- First game with qwen: B/7 → 4 eliminations, 85% attack rate, valid targets.
- Trimmed runtime SYSTEM_PROMPT (~15KB → ~3KB), Modelfile carries reference.

### Engine override systems
- **Auto-aggression**: 3+ passive cycles at 20+ armor → force PUSH_BUILDING.
- **Sledgehammer**: armor ≥ 30 + no attack in 60s → `LLMAdvisor_Force_Push`.
- **Single-object broadcast**: model emits 1 block → fan to all AI houses.
- **Fallback parser**: any top-level object with "strategy" → positional map.
- **Armor override in AI_Attack**: armor ≥ 25 or credits > 20K bypasses veto.
- **Pursuit override**: AttackNow=true → force FULL pursuit (no leash yank).
- **Early cooldown**: Frame < 9000 (10 game-min) → block all attacks.

### New strategies added
- **STAGE_ATTACK**: gather at midpoint rally, auto-promote at 60% arrival.
- **BUILD_DEFENSES**: LLM-pickable + engine auto-urgency (was URGENCY_NONE stub).
- **SURRENDER** (White Towel): fire sale + kamikaze. 20-min minimum gate.

### Faction crossover
- Iron Curtain + Chronosphere: Ownable = all factions, prereq = either tech.
- Allies now get Ion Cannon (was gated on STRUCT_IRON_CURTAIN = Soviet only).

### Camera director (spectator streaming)
- Heatmap-driven: picks hottest multi-house fight sector per frame.
- Scoring: `weaker_side_power × houses_present²`. Single-house capped at 2000.
- 10 real-second dwell (GetTickCount), smooth lerp for <20 cell moves.
- Centers on most powerful actively-firing unit within the hot sector.
- Gated on Frame ≥ 4500 (5 game-min delay) + GameActive checks.
- Score-screen crash fix: guard on `!PlayerWins && !PlayerLoses`.

### Power grid (influence map)
- 8×8 sector grid, full map. Per-house military_power per sector.
- `Power_By_Quadrant()` for flanking + snapshot enemy_exposure.
- `Get_Hottest_Fight_Cell()` for camera director.
- Replaced old `def_per_dir` arbitrary weights in flank rally.

### Defense placement
- `Check_Build_Defense` now returns real urgency (was always URGENCY_NONE).
- Threat-vector scoring: zones facing strongest enemies prioritized.
- Uses military_power (HP + firepower×3) not raw unit count.
- Gated on CY > 0 (can't build without construction yard).

### Combat mechanics
- **Squadmate call-for-help**: on Take_Damage, broadcast attacker to 6
  nearest friendlies within 8 cells. Fixes "lone tank dies while squad idles".
- **HVT snap**: units that killed their target auto-retarget nearest enemy
  building within 15 cells. Priority ladder matches Choose_Strategic_Target.
- **Faction-aware targeting**: Soviet+Tesla → target power; Allied+turrets →
  target turrets; then production → CY → economy.
- **Finish Him**: military_power < 5000 → all houses pivot to finish.
- **Skip re-rally when already engaged**: within 8 cells of strategic or
  10 cells of enemy Center → skip PHASE 1, go direct to HUNT.

### Economy
- Credit gift: 5000 → 10000 per 5 game-min. Requires CY + refinery.
- `safe_to_attack` threshold: armor ≥ 25 → 12, ratio ≥ 70 → 50.
- Dispatch cap: 50% → 75% at 20+ armor (power hoard bonus).
- Enemy re-pick: works even when Attack timer > 0 (was gated on Attack==0).

### Superweapons
- AI nuke/chrono/iron: `Power_Fraction() < 1` suspension removed for AI.
- Fire-event logging: `NUKE_FIRE`, `ION_CANNON_FIRE` in LLM_ADVISOR.log.

### Web dashboards
- `game_dashboard.html`: live stats (Tailwind + Chart.js + Lucide icons),
  per-house cards + military power line chart. All strategies color-coded.
- `last_game_banner.html`: post-game analysis banner with grade, findings,
  signals. Reads `last_game_analysis.json`.
- `game_stats.json`: written every ~4s by the DLL for live dashboard.

### Data pipeline
- `score_training_data.py`: post-game scorer. Reads JSONL logs, computes
  per-decision rewards (lookahead 30 cycles), outputs `training_pairs.jsonl`.
- 3,166 scored pairs from 12 games accumulated. Target: 50 games for v1 fine-tune.

### Game speed
- `GameSpeedMultiplier` in AIBOOST.INI. Default 2 (2× logic ticks per frame).
- Only active in AIOnlyMode. Capped at 4.

### Misc fixes
- Snapshot buffer: 8KB → 24KB (was silently truncating).
- JSONL snapshot line buffer: 10KB → 32KB.
- TARGET_REJECT logging for invalid target field values.
- HALLUCINATED house-ID detector in parser.
- `delete foot` in stuck-action abandon → safe `Take_Damage` kill.
- Flank rally terrain snap via `Map.Nearby_Location(SPEED_WHEEL)`.
- Map-bounds clamp before rally cell lookup.
- Radar static fix: `IsRadarJammed = false` in AIOnlyMode.
- Stale-advice aging: 180s → 45s.

---

## Session — Stalemate breaker, surrender, defense placement, training pipeline (2026-04-16)

### New engine systems
- **Stalemate breaker** (`Choose_Strategic_Target`): after 20 game-min with
  no eliminations and ≤3 houses alive, shifts targeting to
  REFINERY > POWER > HARVESTER. Starves the opponent's rebuild cycle.
  Tracks alive count via static in Choose_Strategic_Target. Logged as
  `STALEMATE_BREAKER`. Needs window reduced to 15m (missed by 1 min in testing).
- **Surrender / White Towel** (`AISTRAT_SURRENDER`): LLM-pickable + engine
  auto-detect. Latch `IsSurrendered` on HouseClass. Once raised: Fire_Sale
  + Do_All_To_Hunt every ~5s. 20 game-min minimum gate prevents early-game
  false triggers from MCV-not-yet-deployed state.
- **Squadmate call-for-help** (`FOOT.CPP Take_Damage`): when an AI unit is
  hit, broadcasts attacker to up to 6 friendlies within 8 cells. Fixes
  staged tanks getting picked off by rocket soldiers one at a time.
- **STAGE_ATTACK strategy**: gather army at midpoint rally between bases.
  MISSION_GUARD_AREA at rally. Auto-promotes to PUSH_BUILDING when 60%+
  of combat units within 5 cells of rally AND ≥8 total. Logged as
  `STAGE_READY`.
- **BUILD_DEFENSES strategy**: LLM-pickable. Engine's `Check_Build_Defense`
  rewritten from URGENCY_NONE stub to real urgency ladder based on defense
  count + base value + under-attack state. Gated on CY > 0.
- **Threat-vector defense placement**: zones facing strongest enemies
  (by military_power, not raw count) score higher for defensive building
  placement. Uses per-enemy power computation inline.
- **Early-game cooldown**: Frame < 9000 (10 game-min) → override any
  attack strategy to ARMY_BUILD. Prevents rush-with-starting-units.

### Faction crossover
- Iron Curtain + Chronosphere: Ownable = all_mask, Prerequisite = either
  tech center. Allies now get Iron Curtain + Ion Cannon access.
- Superweapon fire logging: `NUKE_FIRE` and `ION_CANNON_FIRE` in LLM log.
- ION_CANNON confirmed firing (24 fires in latest game).
- NUKE_FIRE: 0 across all 14 games — bug, needs investigation.

### Camera director improvements
- Scoring: `weaker_side_power × houses_present²`. Single-house capped 2000.
- 10 real-second dwell via GetTickCount (not frame-based).
- Centers on most powerful actively-firing unit in sector (not midpoint).
- 5 game-min start delay.
- Score-screen crash guards: gated on `GameActive && !PlayerWins && !PlayerLoses`.

### LLM reliability
- Model swapped from deepseek-r1:7b to qwen2.5:7b-instruct.
- Fallback parser: positional mapping for non-house_<id> keys.
- Single-object broadcast: 1 output block → fans to all AI houses.
- Auto-aggression in fallback path (was only in strict parser before).
- LLM cycle: 15s. Publish interval stable.
- Parse rate: 0% empty cycles in recent games.

### Training data pipeline
- `score_training_data.py`: post-game scorer. Reads JSONL, computes
  per-decision rewards via 30-cycle lookahead. Reward components:
  enemy power loss (×0.4), own power growth (×0.3), elimination (+0.5),
  death (-1.0), hoard penalty (-0.3), correct defense (+0.2).
- 3,477 scored pairs from 14 games accumulated.
- Target: 50 games for first fine-tune of qwen2.5:3b.

### Web dashboards
- `game_dashboard.html`: added STAGE_ATTACK (fuchsia) + BUILD_DEFENSES
  (cyan) strategy colors. Military power line chart via Chart.js.
- `last_game_banner.html`: model tag display, stalemate diagnosis fields.
- Both auto-refresh, designed for OBS Browser Source.

### Project documentation
- `CLAUDE.md` created: comprehensive project guide covering architecture,
  files, strategies, override systems, data pipeline, build commands,
  fine-tuning plan, streaming setup, and known issues.
- `CAMERA_FEATURE_FOR_STREAMING.md`: camera system planning doc.

### Game performance progression
| Game | Grade | Elims | Duration | Attack% | Model |
|---|---|---|---|---|---|
| deepseek era | F (2) | 0-1 | 121-134m | 0% | deepseek-r1:7b |
| qwen game 1 | B (7) | 4 | 74m | 85% | qwen2.5:7b |
| qwen game 2 | A (8) | 5 | 78m | 78% | qwen2.5:7b |
| qwen game 3 | A (8) | 5 | 70m | 76% | qwen2.5:7b |
| qwen game 4 | A (8) | 5 | 65m | 62% | qwen2.5:7b |
| latest | B- (6) | 4 | 104m | 74% | qwen2.5:7b |

### Known issues for next session
- **NUKE_FIRE: 0** across all 14 games. Nuclear bomb never fires. Critical.
- **Stalemate window**: 20m → needs 15m (missed trigger by 1 min).
- **Target-approach alignment**: armies attack turrets on wrong side of base,
  walking through the defense ring. Need to prefer HVTs on approach side.
- **Flank rally terrain**: fixed with Nearby_Location snap but gauntlet
  scenarios (2+ intermediate bases) still unsolved.
- **Game length**: resolved games average 65-80m, stalemates hit 104-150m.
  Stalemate breaker + economy targeting should help.

---

## Known limitations / deferred

- **Sidebar text "GPS Satellite"** for Ion Cannon — text comes from
  string ID 467 (`TXT_GPS_SATELLITE`) inside CONQUER.ENG in
  REDALERT.MIX. Renaming requires MIX repacking + Glyphx C# resource
  changes. Deferred.
- **TD asset porting** (real Ion Cannon beam SHP from TiberianDawn) —
  asset path unclear, hash-extractor failed to find IONSFX.SHP in
  CONQUER.MIX. Deferred. Current visual uses RA's tesla + atom
  animations.
- **Browser port**: deferred (would be 3-6 month rewrite).
- **Movement-layer fixes** (above): need extended in-game testing
  with multiple AIs to confirm whether they fully resolve the stuck
  harvester problem (deferred for testing).
