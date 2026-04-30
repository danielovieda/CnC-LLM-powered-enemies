# Camera Feature for Streaming — Planning Doc

Purpose: build a director-style camera for AI-only spectator matches that can be streamed. Quality bar is "a viewer watching passively should always have something interesting on screen, and transitions must not be jarring or glitchy."

---

## 1. Research findings (from Explore agent, 2026-04-15)

### Primary primitive (push model — DLL drives Glyphx)

**`DLLExportClass::On_Center_Camera(const HouseClass* player_ptr, int coord_x, int coord_y)`**
- File: `DLLInterface.cpp:3088`
- Coord system: **LEPTON** (integer leptons; 256 leptons = 1 cell)
- Flow: packs coords into `EventCallbackStruct::CenterCamera`, pushes to Glyphx via `EventCallback()` (line 3104)
- Event type: `EventCallbackType::CALLBACK_EVENT_CENTER_CAMERA` (`DLLInterface.h:573`)
- **No polling from Glyphx.** DLL pushes whenever. Low latency.

### Supporting wrappers (internal DLL-side)

- **`DisplayClass::Center_Map(COORDINATE center = 0)`** — `DISPLAY.cpp:4549`. Takes a COORDINATE or uses `CurrentObject` selection center. Internally calls `Set_Tactical_Position`. Currently used by `Select_Next_Unit` / `Select_Previous_Unit` (lines 7566, 7593).
- **`DisplayClass::Set_Tactical_Position(COORDINATE coord)`** — `DISPLAY.cpp:4252`. Low-level. Sets `DesiredTacticalCoord`; `TacticalCoord` syncs during `Draw_It`. Confines to map bounds.

### Coord helpers

- `Coord_X(COORDINATE)` / `Coord_Y(COORDINATE)` — unpack leptons from a COORDINATE
- `XY_Coord(int x, int y)` — pack into COORDINATE
- `Cell_To_Lepton(int cells)` — multiply cells by CELL_LEPTON_W/H
- `Lepton_To_Cell(int leptons)` — inverse
- Every `.Coord` on Units/Infantry/Buildings is already lepton-space

### Best hook point

**`CNC_Advance_Instance()`** at `DLLInterface.cpp:1705`. Called once per visible frame by Glyphx. Runs `Logic.AI()` at line 1803. After that is the ideal spot for a per-frame camera update — post-AI means unit positions are fresh.

Secondary option: `DisplayClass::AI()` at `DISPLAY.cpp:1059`. Simpler but less "battle-aware".

Cadence: game ticks at ~15fps effective. That's the maximum camera update rate.

### Spectator-mode compatibility

No hardcoded spectator camera restrictions detected in the DLL. `PlayerPtr` remains set to the hijacked house (`DLLInterface.cpp:1146`), `On_Center_Camera(PlayerPtr, ...)` continues to work, and `Debug_Unshroud = true` is already applied. The spectator minimap + full reveal already works end-to-end.

### Open questions (untested)

1. **Glyphx camera clamping.** Does Glyphx honor `On_Center_Camera()` calls to cells that are (conceptually) outside PlayerPtr's shroud even with `Debug_Unshroud` on? If it clamps, we need a workaround.
2. **Event latency.** Frame delay between `On_Center_Camera()` and Glyphx rendering the new view. Matters for smooth follow-mode — if >1 frame, need velocity-based prediction.
3. **Coord origin.** Confirm (0,0) is top-left map, not screen-relative.
4. **Call-per-frame safety.** Can we call `On_Center_Camera()` multiple times per frame? Are 2nd+ calls queued, dropped, or coalesced?
5. **Map bounds at runtime.** Use `Map.MapCellX/Y/Width/Height` to compute safe lepton boundaries for clamping our own target coords before submitting to Glyphx.

---

## 2. Feature design

### Modes

A small state machine owned by `DLLExportClass`:

| Mode | Behavior | Exit condition |
|---|---|---|
| `FREE` | User controls camera normally; we don't touch it. | Manual toggle or timer |
| `DIRECTOR` | Auto-snap to the hottest combat cluster. Re-evaluate every 1.5–3s. | Manual toggle |
| `FOLLOW` | Lock onto a specific `ObjectClass*` and re-center each frame. | Target dies / despawns; auto-release |
| `ESTABLISHING` | One-shot sweep across the map at game start / after a big event. | Timer |

### Director mode scoring

Score each potential "scene" per cycle:
- **Combat clusters**: pairs of opposing units within 8 cells of each other. Score = sum of unit firepower ratings. Bonus for: recent damage events in the cell, multiple factions present, heavy units (Mammoth/V2/Tesla Tank).
- **Base assaults**: an enemy unit within the garrison radius (10 cells) of another house's `Center`. Big score bonus — a base fight is peak streaming drama.
- **Superweapon fire**: MSLO / Chrono / Iron Curtain activation. Pre-empts all other scenes for ~4s.
- **Mass-production moments**: a war factory producing a heavy unit. Low priority, background filler.

Pick the highest-scoring scene. Lerp the camera toward its centroid over 0.5–0.8s. No re-snap within 2s of last snap unless the new scene scores 2× the current one.

### Follow mode

- `FocusedObject` pointer + `FollowUntilFrame` timer.
- Each frame: if object is still active, push `On_Center_Camera(PlayerPtr, Coord_X(obj->Coord), Coord_Y(obj->Coord))`.
- Pre-smoothing: optionally lerp toward the object's coord rather than snapping, so a fast unit doesn't cause camera jitter. Alternative: velocity-based prediction — aim slightly ahead of the unit in its direction of travel.
- Auto-release when `IsActive = false` or `Strength <= 0`. Fall back to `DIRECTOR`.

### Establishing shot

At match start (frame ~300, ~20s in) and after big state changes (a house is eliminated), do a slow sweep: pan from one house's `Center` to the next, ~3s per stop. Gives viewers a feel for the map.

---

## 3. Streaming quality gates

Things that will make viewers close the tab. Each must be solved before we ship:

- **Jerky snaps.** Instant camera teleports between scenes read as a bug. Every mode transition must lerp over ≥0.5s.
- **Dead-air scenes.** Staring at a harvester for 30s because director scoring found no combat. Mitigation: establishing sweep cadence when combat score is below a floor.
- **Flip-flopping.** Camera oscillates between two equally-scored fights. Hysteresis: new scene must score 2× current.
- **Snap-during-transition.** New target chosen mid-lerp. Must queue and only honor at end of current lerp (unless it's a superweapon pre-empt).
- **Camera stuck off-map.** Clamp target coords to map bounds before submitting. Use `Map.MapCellX / MapCellY / MapCellWidth / MapCellHeight` × `Cell_To_Lepton`.
- **Follow-mode jitter on formation moves.** When a unit turns/rotates, its Coord may micro-change. Deadband: only re-center if target moved > 1 cell since last frame.

---

## 4. Implementation plan (phased)

### Phase 0 — empirical verification (required before anything else)

Add a one-shot debug hook. On a specific game frame (say frame 900 = ~1 game minute), call `On_Center_Camera` on a known enemy-base cell (any non-self active AI house's `Center`). Observe: does the camera actually move there, or does Glyphx clamp it?

If clamped: escalate. Options include forcing the cell visible via `Map.Map_Cell(cell, PlayerPtr)` right before the camera call, or investigating whether a different Glyphx event type unlocks free-cam.

### Phase 1 — follow mode only

Simplest surface. New `DLLExportClass` state: `FocusedObject` + `FollowMode` bool. Add a periodic tick inside `CNC_Advance_Instance` post-`Logic.AI` that, if `FollowMode` is on and `FocusedObject != NULL`, calls `On_Center_Camera` with the object's coord (deadbanded).

Pick `FocusedObject` automatically: highest-tier AI unit (Mammoth > V2 > Heavy > Medium) owned by any AI house, preferring one that's in combat (has a TarCom). Refresh choice when the current focus dies.

Validates: (a) camera hook works, (b) per-frame updates are smooth at 15fps, (c) deadband logic handles formation rotation.

### Phase 2 — establishing shots

Add a mode `ESTABLISHING` that cycles through `Houses[].Center` with a 3s dwell. Triggered at match start and after each elimination.

Validates: (a) lerp + clamp math, (b) mode-switching without visual glitches.

### Phase 3 — director mode

Full scoring pipeline. Per-house-tick hook (e.g. every 30 frames in `HouseClass::AI`) updates a shared "scene score" table keyed by cell. Main thread picks the highest, switches camera, respects 2s cooldown + 2× hysteresis.

Score inputs:
- Unit proximity clusters (opposing units within N cells)
- Building damage (new: track `Strength` deltas frame-to-frame on Buildings)
- Unit deaths (new: hook into the destruction path)
- Superweapon activations (hook `SuperWeapon.Fire_At`)

Validates: (a) scoring produces diverse scenes, (b) hysteresis prevents flip-flops.

### Phase 4 — stream overlay metadata

Emit a companion log line per camera change: which scene type, which houses involved, frame. A separate tool can render these as lower-thirds on the OBS side ("Red vs Green at Ukraine's refinery").

Not essential for shipping but huge for stream polish.

---

## 5. Files that will be touched

- `REDALERT/DLLInterface.cpp` — camera state machine, hook in `CNC_Advance_Instance`
- `REDALERT/DLLInterface.h` — new state fields on `DLLExportClass`
- New `REDALERT/CAMERADIRECTOR.CPP/.H` — scoring + mode logic (isolate from DLLInterface bloat)
- `REDALERT/RedAlert.vcxproj` — register new files
- `REDALERT/HOUSE.CPP` — possibly a per-house-tick scene-score update (keep lightweight)

---

## 6. Gotchas / things to remember

- All `.Coord` are already lepton-space — don't double-convert.
- Lerp target should be recomputed each frame (scene is moving); lerp `from` is locked at mode-transition start.
- If Phase 0 shows Glyphx clamps to PlayerPtr's visible area, the `Debug_Unshroud = true` we set in the AIOnlyMode takeover may or may not be enough. Fallback: `Map.Map_Cell(target_cell, PlayerPtr)` right before every camera call to force the cell into the mapped set.
- Don't call `On_Center_Camera` when the user is actively scrolling — will fight the user's input in FREE mode. Detect by monitoring a "last user scroll frame" from `DisplayClass::AI()`.
- Camera calls during a cutscene / dialog / score screen will look terrible. Gate the entire director on `GameActive && !Session.Play`.

---

## 7. Decisions to make before coding

- [ ] Toggle mechanism: hotkey? tied to AIBOOST.INI flag? always-on when AIOnlyMode is set?
- [ ] Default mode: FREE (user in control) or DIRECTOR (auto from frame 0)?
- [ ] Should follow-mode lock onto a hero unit for a whole match, or rotate heroes periodically?
- [ ] Scoring weights: arbitrary numbers or empirical from first stream test?
- [ ] Phase 0 test: now, or after next match window?
