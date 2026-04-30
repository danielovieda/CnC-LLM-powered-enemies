#ifndef LLMADVISOR_H
#define LLMADVISOR_H

/*
**	LLM strategic advisor. Posts a JSON snapshot of an AI house's state to a
**	local Ollama server every ~90 seconds (real time) and parses a structured
**	advice response. First-pass goal: prove the round trip works and log
**	results to LLM_ADVISOR.log. Game consumption (override BuildUnit /
**	AttackNow / target priority) is wired in a later step once we trust the
**	parser.
*/

#include "defines.h"   // UnitType / StructType

class HouseClass;

// Strategic posture the LLM can pick from (closed set, not free-form).
// The engine maps each one to the existing per-cycle advice fields; the
// LLM never invents a unit/building name — it just picks a tactic and
// optionally names a target from a vetted list in the snapshot.
enum AIStrategy {
	AISTRAT_NONE         = 0,
	AISTRAT_GROW,           // economy first; no attack; engine picks build
	AISTRAT_ARMY_BUILD,     // engine builds offensive armor; hold position
	AISTRAT_SIEGE_PREP,     // force V2 / ARTILLERY; hold until range >= 7
	AISTRAT_PUSH_BUILDING,  // attack; whole wave focuses named enemy struct
	AISTRAT_PUSH_UNIT,      // attack; gang up on named enemy unit type
	AISTRAT_STAGE_ATTACK,   // gather army at midpoint rally, WAIT for critical mass — do not engage yet
	AISTRAT_BUILD_DEFENSES, // prioritize defensive structures (pillbox/turret/tesla); no attack
	AISTRAT_SURRENDER,      // position is hopeless; Fire_Sale all buildings + send units on suicide HUNT
	AISTRAT_DEFEND,         // pull back; build defenses; no attack
	AISTRAT_ABB,            // Always Be Building Tanks — force best tank, no attack
	AISTRAT_RAID_CHRONO,    // teleport 2-3 chrono tanks onto a weak HVT, hit, teleport back
	AISTRAT_RAID_ENGINEER,  // APC + engineers capture a priority building
	AISTRAT_COUNT
};

// Constrained reasoning codes — model picks ONE explanation from this set
// instead of generating free text. Keeps logs scannable.
enum AIReasonCode {
	AIREASON_NONE                 = 0,
	AIREASON_LOW_CREDITS,
	AIREASON_CREDITS_DROPPING,
	AIREASON_ARMOR_BELOW_THRESHOLD,
	AIREASON_OUTRANGED_NEED_SIEGE,
	AIREASON_FIREPOWER_ADVANTAGE,
	AIREASON_FIREPOWER_DEFICIT,
	AIREASON_ENEMY_THREAT_PRESENT,
	AIREASON_UNDER_ATTACK,
	AIREASON_ECONOMY_GROWING,
	AIREASON_HAVE_SIEGE_UNITS,
	AIREASON_ENEMY_DEFENSELESS,
	AIREASON_POWER_CRITICAL,
	AIREASON_WAVE_READY,
	AIREASON_TECH_RUSH,
	AIREASON_COUNT
};

// Per-house pursuit posture. Controls how aggressively AI units chase
// enemies that move away from the house's base. Gates autotarget in
// UnitClass::Greatest_Threat and an active-pursuit leash in HouseClass::AI.
enum AIPursuit {
	AIPURSUIT_DEFAULT = 0,   // unset — engine falls back to LOCAL
	AIPURSUIT_HOLD,          // never chase; only fight what's on top of us
	AIPURSUIT_LOCAL,         // chase only within ~8 cells of own buildings
	AIPURSUIT_FULL,          // full pursuit (original engine behavior)
	AIPURSUIT_COUNT
};

struct LLMAdvice {
	AIStrategy   Strategy;       // top-level posture
	AIReasonCode Reason;         // why (for logs/banners)
	AIPursuit    Pursuit;        // chase-range posture (HOLD/LOCAL/FULL)

	// These are derived from Strategy + LLM-supplied target names; the
	// engine consumes them at the existing override points.
	UnitType   BuildNext;        // UNIT_NONE if engine should pick
	bool       AttackNow;        // PUSH_* strategies set true
	StructType TargetPriority;   // PUSH_BUILDING sets this
	UnitType   TargetUnitType;   // PUSH_UNIT sets this

	// Legacy fields kept for ABI continuity; no longer directly set by LLM.
	StructType BuildStruct;
	bool       CancelBuilding;
	bool       CancelUnit;

	unsigned long ReceivedTickMs;

	// Per-unit stuck-unit overrides. Up to 8 wedged units per house per
	// cycle get an individual action the LLM picks. Refs are the cell
	// index ("s1234") the stuck unit is sitting on; the engine locates
	// the owning unit by matching cell + house.
	enum StuckActionType {
		STUCK_ACTION_NONE     = 0,
		STUCK_ACTION_SCATTER,   // move to random passable cell within 6
		STUCK_ACTION_RECALL,    // move to house Center
		STUCK_ACTION_ABANDON,   // destroy (Limbo + Delete)
		STUCK_ACTION_TELEPORT,  // force-place at nearest passable to Center
	};
	struct StuckActionSlot {
		int Cell;                  // stuck unit cell index (ref "s<cell>")
		StuckActionType Action;
	};
	StuckActionSlot StuckActions[8];
	int             StuckActionCount;

	// Tactical orders: "nearest unit of type X, attack nearest enemy
	// matching Y". Lets the LLM differentiate roles within a wave
	// (V2s target defenses, tanks hit CY, helis hunt harvesters)
	// without needing per-unit refs. Engine resolves type + target
	// to specific units at apply time.
	enum TacticalActionType {
		TACTIC_NONE           = 0,
		TACTIC_ATTACK_BUILDING,  // target is a StructType
		TACTIC_ATTACK_UNIT,      // target is a UnitType
	};
	struct TacticalOrder {
		UnitType           UnitRole;      // which own-unit type to dispatch
		TacticalActionType Action;
		StructType         TargetStruct;  // for ATTACK_BUILDING
		UnitType           TargetUnit;    // for ATTACK_UNIT
	};
	TacticalOrder TacticalOrders[4];
	int           TacticalOrderCount;
};

// Per-house advice lookup. Pass the calling house's ID. Returns a copy
// (cheap — small struct). Returns the all-NONE sentinel for any house
// the LLM hasn't advised yet.
LLMAdvice LLMAdvisor_Snapshot_Advice(int house_id);

// Pursuit posture accessor — returns AIPURSUIT_LOCAL as the safe default
// for any house that hasn't been advised yet. Hot path: called from
// autotarget / pursuit-leash gates.
AIPursuit LLMAdvisor_Get_Pursuit(int house_id);

// Clear the pending stuck-unit action list for a house after the engine has
// applied them. Prevents re-application on the next tick.
void LLMAdvisor_Clear_Stuck_Actions(int house_id);

// Engine-side override: force a house's advice to PUSH_BUILDING + AttackNow.
// Used by the sledgehammer aggression override to break hoarding loops.
void LLMAdvisor_Force_Push(int house_id);

// Write game_stats.json for the live web dashboard. Called periodically
// from HouseClass::AI.
void LLMAdvisor_Write_Web_Stats(void);

// Power grid (influence map). Call Compute first, then query quadrants.
void LLMAdvisor_Compute_Power_Grid(void);
int  LLMAdvisor_Power_By_Quadrant(int cell, int house_id, int out_dir[4]);

// Find the sector with the highest "fight score" — prefers sectors
// where multiple houses' power overlaps (active engagements) over
// single-house power concentrations (just a base sitting there).
// Returns the center CELL of the hot sector and fills out_score.
// Returns 0 if no active power on the map.
int LLMAdvisor_Get_Hottest_Fight_Cell(int * out_score);

// Game-thread-only. If new advice arrived for ANY house since the last
// call, fills `out` with a short banner string ("LLM[USSR]: build
// MEDIUM_TANK, attack!") and returns true. Drains one notification per
// call; loop in the caller to flush all pending. Returns false when
// no more pending.
bool LLMAdvisor_Drain_Notification(char * out, int outsize);

// Public logging wrapper so other modules (HouseClass) can write lines
// into the same LLM_ADVISOR.log file with consistent formatting and
// thread-safe locking.
void LLMAdvisor_Log(char const * fmt, ...);

// Call once at game startup (after houses exist is fine, but earlier is also
// fine — the worker just sits idle until first Tick).
void LLMAdvisor_Init(void);

// Call from HouseClass::AI on every tick for one chosen AI house. The
// advisor self-throttles to one outbound request per ~90s real time and is
// non-blocking — if the worker is already busy or we're inside the cooldown
// window, this is a cheap no-op.
void LLMAdvisor_Tick(HouseClass * ai_house);

#endif
