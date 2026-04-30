#ifndef AIBOOST_H
#define AIBOOST_H

/*
**	AI-Boost2-style tunable settings. Hardcoded defaults live here; an
**	optional AIBOOST.INI placed next to the game binary overrides them at
**	startup (AIBoost_Init).
*/
struct AIBoostSettings {
	// #5 Chrono Tank group-jump: threshold count to trigger a grouped jump.
	int AIMaxChronotanks;

	// #6 Harvester hunt: percent chance per attack wave to switch into
	// anti-harvester mode (AI-Boost2 AIHarvesterHuntMadness).
	int AIHarvesterHuntMadness;

	// #2 Iron Curtain / #3 Chronosphere: percent chance per tick that the
	// AI will actually attempt to fire when the weapon is ready.
	int AISuperWeaponFirePercent;

	// #8 Dynamic IQ boost clamps (added to the AI's base IQ). Positive =
	// smarter, negative = dumber. The dynamic component scales with the
	// enemy-to-friendly ratio so outnumbered AIs play sharper.
	int AIBoostIQLevel;
	int AIDynamicBoostIQMin;
	int AIDynamicBoostIQMax;
	int AIDynamicBoostEnabled; // 1 = use dynamic boost, 0 = fixed AIBoostIQLevel

	// #10 Strategy mode: -1 = random per-house on first tick, else force all
	// AI houses to this mode. See AI_STRATEGY_* in AIBOOST.H.
	int AIForcedStrategyMode;

	// #9 Naval war: when set, the AI favours water/sub/cruiser builds.
	// Defaults to auto-detect from enemy naval presence.
	int AIHumanGroundWarTankTrigger;

	// Harvester dock load-balancing (AI-Boost2 / CFE Patch). Distance is
	// penalised per harvester already heading to a refinery (thrash weight).
	// A nearer harvester can "queue jump" another one already pointed at
	// the same refinery if the lead is at least CommunalismWeight leptons
	// and the other harvester is still more than QueueJumpCutoff leptons
	// away (i.e. not already docking).
	int HarvesterLoadBalancing;     // 0 = off, 1 = on
	int HarvesterQueueJumping;      // 0 = off, 1 = on
	int HarvyThrashWeight;          // leptons per pending harvester
	int HarvyCommunalismWeight;     // closeness lead required to queue-jump
	int HarvyQueueJumpCutoff;       // leptons other harvester must still be from refinery
	int HarvesterMemoryPercent;     // chance (%) to forget last ore cell and re-scan

	// NavQueue traffic-jam bailout (AI-Boost2 FOOT.CPP ~2507). Low-risk
	// defensive fix: if a path ends at the current cell, drop the next
	// waypoint to force forward progress.
	int NavQueueBailoutEnabled;     // 0 = off, 1 = on

	// AI-only mode: when set, the player's own house is also made
	// AI-controlled (IsHuman=false) at match start. Used for
	// spectator / data collection matches. The player still has a
	// camera but won't need to issue any commands. Default 0 = off.
	int AIOnlyMode;

	// Game speed multiplier. Runs N logic ticks per Glyphx frame call.
	// 1 = normal speed, 2 = double, 3 = triple. Only affects AI-only
	// spectator mode. Default 2 for a ~40 min target game time.
	int GameSpeedMultiplier;
};

// Strategy modes (ported from AI-Boost2, reordered for clarity).
enum AIStrategyType {
	AI_STRATEGY_DYNAMIC       = 0, // Balanced, adapts.
	AI_STRATEGY_NAVAL_MIX     = 1, // Balanced + build naval.
	AI_STRATEGY_NAVAL_RUSH    = 2,
	AI_STRATEGY_AIR_RUSH      = 3,
	AI_STRATEGY_TANK_RUSH     = 4,
	AI_STRATEGY_INFANTRY_RUSH = 5,
	AI_STRATEGY_DEFENDER      = 6,
	AI_STRATEGY_COUNT         = 7
};

extern AIBoostSettings AIBoost;

void AIBoost_Init(void);

#endif
