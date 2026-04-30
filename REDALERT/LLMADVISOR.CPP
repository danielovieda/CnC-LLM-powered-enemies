#include "function.h"
#include "llmadvisor.h"

#include <windows.h>
#include <winhttp.h>
#include <stdio.h>
#include <string.h>

#pragma comment(lib, "winhttp.lib")

/*
**	------------------------------------------------------------------------
**	LLM strategic advisor — implementation.
**
**	Architecture:
**	  - LLMAdvisor_Init spawns one worker thread + creates the WinHTTP
**	    session/connect handles (reused across requests).
**	  - LLMAdvisor_Tick is called from the game thread. It builds a JSON
**	    snapshot of the supplied AI house and posts it to a "request" buffer
**	    behind a critical section, then signals the worker. Self-throttles
**	    to one publish per ~90s real time.
**	  - Worker thread waits on the event, sends the POST to Ollama, parses
**	    the response, validates fields, updates GlobalAdvice (under CS),
**	    appends a line to LLM_ADVISOR.log.
**
**	Invariants:
**	  - Game thread NEVER blocks on network. Worst case it skips a publish
**	    cycle if the worker hasn't drained.
**	  - Only enum ints / bools cross the thread boundary in GlobalAdvice.
**	    No pointers, no strings.
**	  - All field validation is enum-table-based; LLM hallucinations →
**	    field stays UNIT_NONE / STRUCT_NONE / false. The advisor cannot
**	    crash the game by emitting garbage.
**	------------------------------------------------------------------------
*/

namespace {

// ---- Configuration ---------------------------------------------------------

static wchar_t const *    OLLAMA_HOST_W = L"127.0.0.1";
static INTERNET_PORT      OLLAMA_PORT   = 11434;
static wchar_t const *    OLLAMA_PATH   = L"/api/generate";
// Custom model baked from Modelfile.ra-commander (in repo root). Lower
// temperature + system prompt built in + stop tokens tuned for the task.
// To build: `ollama create ra-commander -f Modelfile.ra-commander`
static char const * const OLLAMA_MODEL  = "ra-commander";
static DWORD              PUBLISH_INTERVAL_MS = 15 * 1000;
static char const * const LOG_PATH      = "LLM_ADVISOR.log";
// Per-game JSONL decision log — one file per game session, timestamped
// at init. Format: one JSON object per line. Three types per cycle:
// {"type":"snapshot", ...full snapshot...}
// {"type":"raw_response", "text":"..."}
// {"type":"parsed", "decisions":[{"house":N,"strategy":"X",...}, ...]}
// Offline tools can score decisions and build a fine-tuning dataset.
static char                g_jsonl_path[512] = {0};
static bool                g_jsonl_inited    = false;

// ---- Shared state ----------------------------------------------------------

static CRITICAL_SECTION  g_cs;
static HANDLE            g_wake_event = NULL;
static HANDLE            g_worker     = NULL;
static volatile bool     g_shutdown   = false;
static volatile bool     g_initialized = false;

// Last time the game thread published a snapshot for the worker.
static DWORD             g_last_publish_tick = 0;

// Game `Frame` value at the moment of the last publish. If this matches
// `Frame` on a subsequent Tick (despite enough wall-clock time elapsing),
// the engine isn't advancing — game is paused, in a menu, or otherwise
// halted. We skip the publish without updating g_last_publish_tick, so
// the next non-paused Tick fires immediately.
static unsigned long     g_frame_at_last_publish = 0;

// Snapshot waiting for the worker. 8KB is wildly more than we need; keeps
// us safe from any future expansion.
static char              g_request_json[8192];
static volatile bool     g_request_pending = false;

// Per-house validated advice. Index = HousesType (0..HOUSE_COUNT-1).
// Read by LLMAdvisor_Snapshot_Advice(id) on the game thread.
static LLMAdvice         g_advice[HOUSE_COUNT];

// Per-house "fresh" flag — set by worker when new advice lands for that
// house, cleared by Drain_Notification. Lets the game emit one banner
// per house per worker reply.
static volatile bool     g_advice_fresh[HOUSE_COUNT];

// Per-house consecutive-passive counter. Increments each cycle the LLM
// picks ARMY_BUILD/GROW. After 3, the engine overrides to PUSH_BUILDING
// to break hoarding loops. Resets on any attack strategy.
static int               g_passive_streak[HOUSE_COUNT];

// Per-house credits at the time of the last published snapshot. Used to
// compute a credits_delta the model can read to know "economy growing /
// shrinking" without having to remember its own previous turn.
static long              g_prev_credits[HOUSE_COUNT];
static bool              g_prev_credits_valid[HOUSE_COUNT];

// WinHTTP handles, opened once and reused.
static HINTERNET         g_hSession = NULL;
static HINTERNET         g_hConnect = NULL;

// Cost reference appended to the system prompt. Built once on first
// publish (we can't query Cost_Of safely at INIT before TypeClasses are
// fully populated). String form so it can be concatenated cheaply.
static char              g_cost_reference[16384];
static volatile bool     g_cost_reference_built = false;

// ---- Enum tables -----------------------------------------------------------
//
// The LLM only sees / can pick from these names. Anything else parses to
// the *_NONE sentinel and is silently ignored.

struct UnitNameMap { char const * name; UnitType type; };
static UnitNameMap const UNIT_NAMES[] = {
	{ "MAMMOTH_TANK",  UNIT_HTANK   },
	{ "HEAVY_TANK",    UNIT_MTANK   },
	{ "MEDIUM_TANK",   UNIT_MTANK2  },
	{ "LIGHT_TANK",    UNIT_LTANK   },
	{ "APC",           UNIT_APC     },
	{ "JEEP",          UNIT_JEEP    },
	{ "ARTILLERY",     UNIT_ARTY    },
	{ "V2_LAUNCHER",   UNIT_V2_LAUNCHER },
#ifdef FIXIT_CSII
	{ "CHRONO_TANK",   UNIT_CHRONOTANK },
	{ "TESLA_TANK",    UNIT_TESLATANK  },
	{ "DEMO_TRUCK",    UNIT_DEMOTRUCK  },
#ifdef FIXIT_PHASETRANSPORT
	{ "PHASE_TRANSPORT", UNIT_PHASE    },
#endif
#endif
	// --- log-mined aliases ---
	{ "MAMMOTH",       UNIT_HTANK       },  // shortform
	{ "V2",            UNIT_V2_LAUNCHER },  // shortform
	{ "ARTY",          UNIT_ARTY        },  // shortform
};

// Strategy / Reason name tables (closed enums the LLM can pick from).
struct StrategyMap { char const * name; AIStrategy type; };
static StrategyMap const STRATEGY_NAMES[] = {
	{ "GROW",          AISTRAT_GROW          },
	{ "ARMY_BUILD",    AISTRAT_ARMY_BUILD    },
	{ "SIEGE_PREP",    AISTRAT_SIEGE_PREP    },
	{ "PUSH_BUILDING", AISTRAT_PUSH_BUILDING },
	{ "PUSH_UNIT",     AISTRAT_PUSH_UNIT     },
	{ "STAGE_ATTACK",  AISTRAT_STAGE_ATTACK  },
	{ "BUILD_DEFENSES",AISTRAT_BUILD_DEFENSES },
	{ "SURRENDER",     AISTRAT_SURRENDER     },
	{ "DEFEND",        AISTRAT_DEFEND        },
	{ "ABB",           AISTRAT_ABB           },
	{ "RAID_CHRONO",   AISTRAT_RAID_CHRONO   },
	{ "RAID_ENGINEER", AISTRAT_RAID_ENGINEER },
	// Aliases observed in actual model output (log-mined). Lookup is
	// case-insensitive so we only need each variant once.
	{ "CHRONO_RAID",     AISTRAT_RAID_CHRONO   },
	{ "CHRONO_STRIKE",   AISTRAT_RAID_CHRONO   },
	{ "ENGINEER_RAID",   AISTRAT_RAID_ENGINEER },
	{ "ENGINEER_CAPTURE",AISTRAT_RAID_ENGINEER },
	{ "CAPTURE",         AISTRAT_RAID_ENGINEER },
	{ "STAGE",           AISTRAT_STAGE_ATTACK  },
	{ "STAGING",         AISTRAT_STAGE_ATTACK  },
	{ "ASSEMBLE",        AISTRAT_STAGE_ATTACK  },
	{ "RALLY",           AISTRAT_STAGE_ATTACK  },
	{ "FORTIFY",         AISTRAT_BUILD_DEFENSES },
	{ "DEFENSES",        AISTRAT_BUILD_DEFENSES },
	{ "BUILD_DEFENSE",   AISTRAT_BUILD_DEFENSES },
	{ "TURRETS",         AISTRAT_BUILD_DEFENSES },
	{ "GIVE_UP",         AISTRAT_SURRENDER     },
	{ "WHITE_TOWEL",     AISTRAT_SURRENDER     },
	{ "WHITE_FLAG",      AISTRAT_SURRENDER     },
	{ "CONCEDE",         AISTRAT_SURRENDER     },
	{ "FIRE_SALE",       AISTRAT_SURRENDER     },
	{ "ATTACK",        AISTRAT_PUSH_BUILDING },  // 10 uses -> map to building push
	{ "ECONOMY_GROWING", AISTRAT_GROW        },  // model used reason as strategy
	{ "ECONOMY_STABLE", AISTRAT_GROW         },  // similar — stable economy = grow
	{ "AMMO_BALANCE", AISTRAT_ARMY_BUILD    },  // invented 6 times, means "more army"
};
struct ReasonMap { char const * name; AIReasonCode type; };
static ReasonMap const REASON_NAMES[] = {
	{ "low_credits",            AIREASON_LOW_CREDITS },
	{ "credits_dropping",       AIREASON_CREDITS_DROPPING },
	{ "armor_below_threshold",  AIREASON_ARMOR_BELOW_THRESHOLD },
	{ "outranged_need_siege",   AIREASON_OUTRANGED_NEED_SIEGE },
	{ "firepower_advantage",    AIREASON_FIREPOWER_ADVANTAGE },
	{ "firepower_deficit",      AIREASON_FIREPOWER_DEFICIT },
	{ "enemy_threat_present",   AIREASON_ENEMY_THREAT_PRESENT },
	{ "under_attack",           AIREASON_UNDER_ATTACK },
	{ "economy_growing",        AIREASON_ECONOMY_GROWING },
	{ "have_siege_units",       AIREASON_HAVE_SIEGE_UNITS },
	{ "enemy_defenseless",      AIREASON_ENEMY_DEFENSELESS },
	{ "power_critical",         AIREASON_POWER_CRITICAL },
	{ "wave_ready",             AIREASON_WAVE_READY },
	{ "tech_rush",              AIREASON_TECH_RUSH },
	// --- log-mined aliases (variants the model actually emits) ---
	{ "enemy_threats_present",  AIREASON_ENEMY_THREAT_PRESENT },
	{ "threat_present",         AIREASON_ENEMY_THREAT_PRESENT },
	{ "heavy_tank_threat",      AIREASON_ENEMY_THREAT_PRESENT },
	{ "high_armor_threats_present", AIREASON_ENEMY_THREAT_PRESENT },
	{ "army_threat_present",    AIREASON_ENEMY_THREAT_PRESENT },
	{ "army_total_hp is low",   AIREASON_FIREPOWER_DEFICIT },
	{ "firepower_ratio_pct is low", AIREASON_FIREPOWER_DEFICIT },
	{ "low_firepower",          AIREASON_FIREPOWER_DEFICIT },
	{ "low_health",             AIREASON_UNDER_ATTACK },
	{ "building_grow",          AIREASON_ECONOMY_GROWING },
	{ "economy_declining",      AIREASON_CREDITS_DROPPING },
	// --- session 2 mined ---
	{ "army_growing",           AIREASON_ECONOMY_GROWING },
	{ "army_growth",            AIREASON_ECONOMY_GROWING },
	{ "armies_growing",         AIREASON_ECONOMY_GROWING },
	{ "army_present",           AIREASON_ECONOMY_GROWING },
	{ "army present",           AIREASON_ECONOMY_GROWING },
	{ "army_military",          AIREASON_ECONOMY_GROWING },
	{ "economic_growth",        AIREASON_ECONOMY_GROWING },
	{ "infrastructure_growing", AIREASON_ECONOMY_GROWING },
	{ "credits_low",            AIREASON_LOW_CREDITS },
	{ "low_resources",          AIREASON_LOW_CREDITS },
	{ "low resources",          AIREASON_LOW_CREDITS },
	{ "low_economy",            AIREASON_LOW_CREDITS },
	{ "default_strategy",       AIREASON_ARMOR_BELOW_THRESHOLD },
	{ "default strategy",       AIREASON_ARMOR_BELOW_THRESHOLD },
	{ "army_build",             AIREASON_ARMOR_BELOW_THRESHOLD },
	{ "armored_units_below_threshold", AIREASON_ARMOR_BELOW_THRESHOLD },
	{ "no_enemies_present",     AIREASON_ECONOMY_GROWING },
	{ "no enemies present",     AIREASON_ECONOMY_GROWING },
	{ "armored_heavy_units",    AIREASON_ENEMY_THREAT_PRESENT },
	{ "army_below_threshold",   AIREASON_ARMOR_BELOW_THRESHOLD },
	{ "credits_delta",          AIREASON_CREDITS_DROPPING },
	// Model sometimes puts a unit name in the reason slot — treat it
	// as an implicit "enemy threat present" (the named unit is scary).
	{ "MAMMOTH_TANK",           AIREASON_ENEMY_THREAT_PRESENT },
	{ "V2_LAUNCHER",            AIREASON_ENEMY_THREAT_PRESENT },
	{ "HEAVY_TANK",             AIREASON_ENEMY_THREAT_PRESENT },
	{ "CHRONO_TANK",            AIREASON_ENEMY_THREAT_PRESENT },
	{ "TESLA_TANK",             AIREASON_ENEMY_THREAT_PRESENT },
	{ "low_armor",              AIREASON_ARMOR_BELOW_THRESHOLD },
	{ "economy_not_growing",    AIREASON_CREDITS_DROPPING },
	{ "economy_stable",         AIREASON_ECONOMY_GROWING },
	{ "no_enemy_threat",        AIREASON_ECONOMY_GROWING },
	{ "no threat",              AIREASON_ECONOMY_GROWING },
	{ "army_fully_grown",       AIREASON_ECONOMY_GROWING },
	{ "general purpose",        AIREASON_ECONOMY_GROWING },
	{ "default",                AIREASON_ARMOR_BELOW_THRESHOLD },
	{ "v2_threat",              AIREASON_ENEMY_THREAT_PRESENT },
	{ "heavy_tank_present",     AIREASON_ENEMY_THREAT_PRESENT },
	{ "high_enemy_threat",      AIREASON_ENEMY_THREAT_PRESENT },
	{ "army_total_hp_below_threshold", AIREASON_FIREPOWER_DEFICIT },
	{ "army total hp below threshold", AIREASON_FIREPOWER_DEFICIT },
	{ "army_needs_growth",      AIREASON_ECONOMY_GROWING },
	{ "no_immediate_threat",    AIREASON_ECONOMY_GROWING },
	{ "no_humans",              AIREASON_ECONOMY_GROWING },
	{ "can_build_units",        AIREASON_ECONOMY_GROWING },
	{ "safe_to_attack",         AIREASON_FIREPOWER_ADVANTAGE },
	{ "defending_from_enemy_threats", AIREASON_UNDER_ATTACK },
	{ "threat_level",           AIREASON_ENEMY_THREAT_PRESENT },
	{ "single_enemy_present",   AIREASON_ENEMY_THREAT_PRESENT },
};
// Forward — defined just below the Fuzzy_Lookup template.
static AIStrategy   Lookup_Strategy(char const * s);
static AIReasonCode Lookup_Reason(char const * s);
static char const * Strategy_Name(AIStrategy s) {
	for (int i = 0; i < (int)(sizeof(STRATEGY_NAMES)/sizeof(STRATEGY_NAMES[0])); i++) {
		if (STRATEGY_NAMES[i].type == s) return STRATEGY_NAMES[i].name;
	}
	return "NONE";
}
static char const * Reason_Name(AIReasonCode r) {
	for (int i = 0; i < (int)(sizeof(REASON_NAMES)/sizeof(REASON_NAMES[0])); i++) {
		if (REASON_NAMES[i].type == r) return REASON_NAMES[i].name;
	}
	return "none";
}

// Forward decl so the fuzzy templates below can call Log (defined further
// down in this file with the file logger).
static void Log(char const * fmt, ...);

// Normalize a string for fuzzy lookup: strip spaces / underscores /
// dashes / dots / quotes, lowercase. So "Mammoth Tank", "mammoth-tank",
// "MAMMOTH_TANK" all collapse to "mammothtank".
static void Normalize(char const * in, char * out, int outsize) {
	int o = 0;
	if (in == NULL) { out[0] = 0; return; }
	for (int i = 0; in[i] != 0 && o < outsize - 1; i++) {
		char c = in[i];
		if (c == ' ' || c == '_' || c == '-' || c == '.' || c == '"' ||
		    c == '\'' || c == '\t' || c == ',' || c == '/') continue;
		out[o++] = (char)tolower((unsigned char)c);
	}
	out[o] = 0;
}

// Generic fuzzy lookup: walks a name->enum table, tries normalized
// equality, then normalized substring (in either direction). Logs
// fuzzy hits and total misses so we can aggregate from the log later
// and bake common variants into the table for free perf.
template <typename TableT, typename EnumT>
static EnumT Fuzzy_Lookup(char const * raw, TableT const * table, int count,
	EnumT none_val, char const * kind)
{
	if (raw == NULL || *raw == 0) return none_val;

	// Exact case-insensitive (existing behavior).
	for (int i = 0; i < count; i++) {
		if (_stricmp(raw, table[i].name) == 0) return (EnumT)table[i].type;
	}

	// Normalized comparison.
	char norm_in[64];
	Normalize(raw, norm_in, sizeof(norm_in));
	if (norm_in[0] == 0) return none_val;

	for (int i = 0; i < count; i++) {
		char norm_tab[64];
		Normalize(table[i].name, norm_tab, sizeof(norm_tab));
		if (strcmp(norm_in, norm_tab) == 0) {
			Log("FUZZY_HIT [%s] '%s' -> %s", kind, raw, table[i].name);
			return (EnumT)table[i].type;
		}
	}

	// Substring match (tolerates "mammothtanksoviet" etc).
	for (int i = 0; i < count; i++) {
		char norm_tab[64];
		Normalize(table[i].name, norm_tab, sizeof(norm_tab));
		if (norm_tab[0] == 0) continue;
		if (strstr(norm_in, norm_tab) != NULL || strstr(norm_tab, norm_in) != NULL) {
			Log("FUZZY_SUB [%s] '%s' -> %s", kind, raw, table[i].name);
			return (EnumT)table[i].type;
		}
	}

	Log("FUZZY_MISS [%s] '%s' (no match — add to table?)", kind, raw);
	return none_val;
}

// Real bodies for the Lookup_Strategy/Reason forward decls.
static AIStrategy Lookup_Strategy(char const * s) {
	return Fuzzy_Lookup(s, STRATEGY_NAMES,
		(int)(sizeof(STRATEGY_NAMES)/sizeof(STRATEGY_NAMES[0])),
		AISTRAT_NONE, "strategy");
}
static AIReasonCode Lookup_Reason(char const * s) {
	return Fuzzy_Lookup(s, REASON_NAMES,
		(int)(sizeof(REASON_NAMES)/sizeof(REASON_NAMES[0])),
		AIREASON_NONE, "reason");
}

struct PursuitMap { char const * name; AIPursuit type; };
static PursuitMap const PURSUIT_NAMES[] = {
	{ "HOLD",    AIPURSUIT_HOLD  },
	{ "LOCAL",   AIPURSUIT_LOCAL },
	{ "FULL",    AIPURSUIT_FULL  },
	{ "DEFAULT", AIPURSUIT_DEFAULT },
	// Aliases the model tends to emit.
	{ "NONE",    AIPURSUIT_HOLD  },
	{ "NEVER",   AIPURSUIT_HOLD  },
	{ "STAND",   AIPURSUIT_HOLD  },
	{ "BASE",    AIPURSUIT_LOCAL },
	{ "NEAR",    AIPURSUIT_LOCAL },
	{ "CHASE",   AIPURSUIT_FULL  },
	{ "PURSUE",  AIPURSUIT_FULL  },
};
static AIPursuit Lookup_Pursuit(char const * s) {
	return Fuzzy_Lookup(s, PURSUIT_NAMES,
		(int)(sizeof(PURSUIT_NAMES)/sizeof(PURSUIT_NAMES[0])),
		AIPURSUIT_DEFAULT, "pursuit");
}
static char const * Pursuit_Name(AIPursuit p) {
	switch (p) {
		case AIPURSUIT_HOLD:  return "HOLD";
		case AIPURSUIT_LOCAL: return "LOCAL";
		case AIPURSUIT_FULL:  return "FULL";
		default:              return "DEFAULT";
	}
}

struct InfantryNameMap { char const * name; InfantryType type; };
static InfantryNameMap const INFANTRY_NAMES[] = {
	{ "RIFLEMAN",   INFANTRY_E1 },
	{ "GRENADIER",  INFANTRY_E2 },
	{ "ROCKET_INF", INFANTRY_E3 },
	{ "FLAMER",     INFANTRY_E4 },
	{ "ENGINEER",   INFANTRY_RENOVATOR },
	{ "TANYA",      INFANTRY_TANYA },
	{ "DOG",        INFANTRY_DOG },
	{ "MEDIC",      INFANTRY_MEDIC },
#ifdef FIXIT_CSII
	{ "MECHANIC",   INFANTRY_MECHANIC },
	{ "SHOCK_TROOPER", INFANTRY_SHOCK },
#endif
	{ "SPY",        INFANTRY_SPY },
	{ "THIEF",      INFANTRY_THIEF },
};

struct StructNameMap { char const * name; StructType type; };
static StructNameMap const STRUCT_NAMES[] = {
	{ "POWER_PLANT",      STRUCT_POWER          },
	{ "ADVANCED_POWER",   STRUCT_ADVANCED_POWER },
	{ "REFINERY",         STRUCT_REFINERY       },
	{ "STORAGE",          STRUCT_STORAGE        },
	{ "BARRACKS",         STRUCT_BARRACKS       },
	{ "TENT",             STRUCT_TENT           },
	{ "WAR_FACTORY",      STRUCT_WEAP           },
	{ "RADAR",            STRUCT_RADAR          },
	{ "REPAIR",           STRUCT_REPAIR         },
	{ "TECH_CENTER",      STRUCT_ADVANCED_TECH  },
	{ "SOVIET_TECH",      STRUCT_SOVIET_TECH    },
	{ "HELIPAD",          STRUCT_HELIPAD        },
	{ "AIRSTRIP",         STRUCT_AIRSTRIP       },
	{ "MSLO",             STRUCT_MSLO           },
	{ "IRON_CURTAIN",     STRUCT_IRON_CURTAIN   },
	{ "CHRONOSPHERE",     STRUCT_CHRONOSPHERE   },
	{ "PILLBOX",          STRUCT_PILLBOX        },
	{ "CAMO_PILLBOX",     STRUCT_CAMOPILLBOX    },
	{ "TURRET",           STRUCT_TURRET         },
	{ "TESLA",            STRUCT_TESLA          },
	{ "AAGUN",            STRUCT_AAGUN          },
	{ "SAM",              STRUCT_SAM            },
	{ "FLAME_TURRET",     STRUCT_FLAME_TURRET   },
	{ "CONST_YARD",       STRUCT_CONST          },
};

static UnitType Lookup_Unit(char const * s) {
	return Fuzzy_Lookup(s, UNIT_NAMES,
		(int)(sizeof(UNIT_NAMES)/sizeof(UNIT_NAMES[0])),
		UNIT_NONE, "unit");
}
static StructType Lookup_Struct(char const * s) {
	return Fuzzy_Lookup(s, STRUCT_NAMES,
		(int)(sizeof(STRUCT_NAMES)/sizeof(STRUCT_NAMES[0])),
		STRUCT_NONE, "struct");
}

// ---- Logging ---------------------------------------------------------------

// Dedicated CS for Log — separate from g_cs to avoid deadlock risk if a
// Log call ever fires under the advice lock. Initialized in Init.
static CRITICAL_SECTION g_log_cs;
static bool g_log_cs_inited = false;

// Write a line (including trailing newline) to the per-game JSONL file.
// Runs under g_log_cs. Silently no-ops if file path isn't set yet.
static void Log_JSONL(char const * json_obj) {
	if (!g_jsonl_inited || g_jsonl_path[0] == 0 || json_obj == NULL) return;
	if (g_log_cs_inited) EnterCriticalSection(&g_log_cs);
	FILE * fp = fopen(g_jsonl_path, "a");
	if (fp != NULL) {
		fputs(json_obj, fp);
		fputc('\n', fp);
		fclose(fp);
	}
	if (g_log_cs_inited) LeaveCriticalSection(&g_log_cs);
}

static void Log(char const * fmt, ...) {
	// Log is called from BOTH the game thread and the worker thread.
	// fopen/fprintf/fclose is not atomic across threads on Windows;
	// without a CS, two big Log calls (e.g. a 4000-char RAW response
	// from the worker and a FUZZY_HIT from the game thread) can
	// interleave and produce garbled lines.
	if (g_log_cs_inited) EnterCriticalSection(&g_log_cs);
	FILE * fp = fopen(LOG_PATH, "a");
	if (fp != NULL) {
		SYSTEMTIME st; GetLocalTime(&st);
		fprintf(fp, "[%02d:%02d:%02d.%03d] ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
		va_list args; va_start(args, fmt);
		vfprintf(fp, fmt, args);
		va_end(args);
		fputc('\n', fp);
		fclose(fp);
	}
	if (g_log_cs_inited) LeaveCriticalSection(&g_log_cs);
}

// ---- Snapshot serializer ---------------------------------------------------

// PlayerColorType -> readable name. Used in snapshot + on-screen banner.
static char const * Color_Name(PlayerColorType c) {
	switch (c) {
		case PCOLOR_GOLD:        return "GOLD";
		case PCOLOR_LTBLUE:      return "LIGHT_BLUE";
		case PCOLOR_RED:         return "RED";
		case PCOLOR_GREEN:       return "GREEN";
		case PCOLOR_ORANGE:      return "ORANGE";
		case PCOLOR_BLUE:        return "BLUE";
		case PCOLOR_GREY:        return "GREY";
		case PCOLOR_BROWN:       return "BROWN";
		case PCOLOR_REALLY_BLUE: return "DEEP_BLUE";
		case PCOLOR_DIALOG_BLUE: return "DIALOG_BLUE";
		default:                 return "UNKNOWN";
	}
}

// ArmorType -> readable name. Used in the static stat reference.
static char const * Armor_Name(ArmorType a) {
	switch (a) {
		case ARMOR_NONE:     return "none";
		case ARMOR_WOOD:     return "wood";
		case ARMOR_ALUMINUM: return "light";
		case ARMOR_STEEL:    return "heavy";
		case ARMOR_CONCRETE: return "concrete";
		default:             return "?";
	}
}

// Country/color label. Used in the JSON snapshot so the model can refer to
// houses by name and in the on-screen banner. Mapped from the unremapped
// HousesType enum (HOUSE_SPAIN .. HOUSE_TURKEY are the playable countries
// in skirmish; MULTI* slots are wrappers around them).
static char const * House_Label(HouseClass * h) {
	if (h == NULL) return "?";
	switch (h->ActLike) {
		case HOUSE_SPAIN:   return "SPAIN";
		case HOUSE_GREECE:  return "GREECE";
		case HOUSE_USSR:    return "USSR";
		case HOUSE_ENGLAND: return "ENGLAND";
		case HOUSE_UKRAINE: return "UKRAINE";
		case HOUSE_GERMANY: return "GERMANY";
		case HOUSE_FRANCE:  return "FRANCE";
		case HOUSE_TURKEY:  return "TURKEY";
		default:            return "OTHER";
	}
}

// Cached strongest-human firepower for the current snapshot. Set by
// Build_Snapshot_JSON before any AI house's row is emitted so the per-AI
// rows can divide their own firepower by it. Reset to 1 to avoid div/0.
static int g_strongest_human_firepower = 1;

// Walk humans + sum vehicles' firepower; return the highest single human's
// total. Same crude formula as Append_Army_Totals.
// Strongest OTHER-HOUSE firepower (any non-neutral, non-ally baseline).
// Originally human-only, which broke badly in AI-only / spectator matches
// (no humans alive -> denominator = 1 -> firepower_ratio_pct explodes to
// millions). Now considers every active real house, so the ratio is a
// meaningful "how do I compare to the scariest other player" regardless
// of who's human.
static int Compute_Strongest_Human_Firepower(void) {
	int best = 1;
	for (int i = 0; i < Houses.Count(); i++) {
		HouseClass * h = Houses.Ptr(i);
		if (h == NULL || !h->IsActive) continue;
		HousesType slot = h->Class->House;
		if (slot == HOUSE_NEUTRAL || slot == HOUSE_JP ||
		    slot == HOUSE_GOOD    || slot == HOUSE_BAD) continue;
		int fp = 0;
		for (int j = 0; j < (int)(sizeof(UNIT_NAMES)/sizeof(UNIT_NAMES[0])); j++) {
			int count = h->LLM_UCount(UNIT_NAMES[j].type);
			if (count <= 0) continue;
			UnitTypeClass const & u = UnitTypeClass::As_Reference(UNIT_NAMES[j].type);
			if (u.PrimaryWeapon != NULL) fp += count * u.PrimaryWeapon->Attack;
		}
		if (h->CurInfantry > 0) {
			InfantryTypeClass const & rif = InfantryTypeClass::As_Reference(INFANTRY_E1);
			if (rif.PrimaryWeapon != NULL) fp += (int)h->CurInfantry * rif.PrimaryWeapon->Attack;
		}
		if (fp > best) best = fp;
	}
	return best;
}

// Append derived fields the LLM uses directly: armor_count (vehicles minus
// harvester/MCV), firepower_ratio_vs_human (ours / strongest human's), and
// safe_to_attack (armor>=12 AND ratio>=0.85 AND power not critical AND
// army_max_range_cells >= 4). The model can copy these without doing math.
static int Append_Decision_Hints(HouseClass * h, char * out, int outsize) {
	int armor = (int)h->CurUnits - (int)h->LLM_UCount(UNIT_HARVESTER) - (int)h->LLM_UCount(UNIT_MCV);
	if (armor < 0) armor = 0;

	// Recompute our firepower (cheap; same shape as Append_Army_Totals).
	int our_fp = 0;
	int our_max_range = 0;
	bool have_siege = false;
	for (int j = 0; j < (int)(sizeof(UNIT_NAMES)/sizeof(UNIT_NAMES[0])); j++) {
		int count = h->LLM_UCount(UNIT_NAMES[j].type);
		if (count <= 0) continue;
		UnitTypeClass const & u = UnitTypeClass::As_Reference(UNIT_NAMES[j].type);
		if (u.PrimaryWeapon != NULL) {
			our_fp += count * u.PrimaryWeapon->Attack;
			int r = (int)(u.PrimaryWeapon->Range / 256);
			if (r > our_max_range) our_max_range = r;
			if (r >= 7) have_siege = true;
		}
	}
	if (h->CurInfantry > 0) {
		InfantryTypeClass const & rif = InfantryTypeClass::As_Reference(INFANTRY_E1);
		if (rif.PrimaryWeapon != NULL) our_fp += (int)h->CurInfantry * rif.PrimaryWeapon->Attack;
	}

	int ratio_pct = (our_fp * 100) / g_strongest_human_firepower;  // e.g. 85 = 0.85x
	// Clamp: LLM has been seeing values in the hundreds of thousands
	// when the baseline collapses (all enemies dead, near-zero divisor).
	// 1000 = "10x stronger than the scariest enemy", more than enough
	// signal. Anything beyond is noise that skews reasoning.
	if (ratio_pct < 0)    ratio_pct = 0;
	if (ratio_pct > 1000) ratio_pct = 1000;
	bool power_critical = (h->LLM_Drain() > h->LLM_Power());
	// safe_to_attack tells the LLM "you have enough to threaten a base."
	// Was armor>=25 which NEVER triggered in low-economy games. Lowered
	// to 12 so the model actually sees green-light conditions.
	bool safe_to_attack = (armor >= 12) && (ratio_pct >= 50) && !power_critical;

	// Raid capability flags — booleans indicating whether this house has
	// the inventory to execute each surgical raid type right now.
#ifdef FIXIT_CSII
	bool can_raid_chrono = (h->LLM_UCount(UNIT_CHRONOTANK) >= 2);
#else
	bool can_raid_chrono = false;
#endif
	// Engineer raid requires an APC and at least 2 engineers (RENOVATOR).
	int engineer_count = 0;
	for (int ii = 0; ii < Infantry.Count(); ii++) {
		InfantryClass * inf = Infantry.Ptr(ii);
		if (inf == NULL || inf->IsInLimbo || inf->Strength <= 0) continue;
		if ((HouseClass *)inf->House != h) continue;
		if (*inf == INFANTRY_RENOVATOR) engineer_count++;
	}
	bool can_raid_engineer = (h->LLM_UCount(UNIT_APC) >= 1 && engineer_count >= 2);

	return _snprintf(out, outsize,
		",\"armor_count\":%d,\"firepower_ratio_pct\":%d,\"safe_to_attack\":%s,"
		"\"power_critical\":%s,\"have_siege_units\":%s,"
		"\"can_raid_chrono\":%s,\"can_raid_engineer\":%s",
		armor, ratio_pct,
		safe_to_attack  ? "true" : "false",
		power_critical  ? "true" : "false",
		have_siege      ? "true" : "false",
		can_raid_chrono ? "true" : "false",
		can_raid_engineer ? "true" : "false");
}

// Append a closed list of enemy-building names that exist (count>0) and
// are non-trivial — model picks `target` from this set, period.
static int Append_Enemy_Targets(char * out, int outsize) {
	// Allowed target structures (HVT only). Skip walls/storage/etc.
	static StructType const HVT[] = {
		STRUCT_CONST, STRUCT_WEAP, STRUCT_BARRACKS, STRUCT_TENT,
		STRUCT_REFINERY, STRUCT_MSLO, STRUCT_IRON_CURTAIN,
		STRUCT_CHRONOSPHERE, STRUCT_ADVANCED_TECH, STRUCT_SOVIET_TECH,
		STRUCT_POWER, STRUCT_ADVANCED_POWER, STRUCT_RADAR,
		STRUCT_HELIPAD, STRUCT_AIRSTRIP,
		STRUCT_TESLA, STRUCT_SAM, STRUCT_AAGUN, STRUCT_TURRET, STRUCT_PILLBOX
	};
	int n = _snprintf(out, outsize, ",\"enemy_buildings_present\":[");
	bool first = true;
	for (int j = 0; j < (int)(sizeof(HVT)/sizeof(HVT[0])); j++) {
		int total = 0;
		for (int i = 0; i < Houses.Count(); i++) {
			HouseClass * eh = Houses.Ptr(i);
			if (eh == NULL || !eh->IsActive || !eh->IsHuman) continue;
			HousesType slot = eh->Class->House;
			if (slot == HOUSE_NEUTRAL || slot == HOUSE_JP ||
			    slot == HOUSE_GOOD    || slot == HOUSE_BAD) continue;
			total += eh->LLM_BCount(HVT[j]);
		}
		if (total <= 0) continue;
		// Map enum -> our table name.
		char const * name = NULL;
		for (int k = 0; k < (int)(sizeof(STRUCT_NAMES)/sizeof(STRUCT_NAMES[0])); k++) {
			if (STRUCT_NAMES[k].type == HVT[j]) { name = STRUCT_NAMES[k].name; break; }
		}
		if (name == NULL) continue;
		n += _snprintf(out + n, outsize - n, "%s\"%s\"", first ? "" : ",", name);
		first = false;
	}
	n += _snprintf(out + n, outsize - n, "],\"enemy_threats\":[");
	first = true;
	// Threat units = vehicles enemy actually fields, sorted by raw cost desc.
	struct Threat { char const * name; int total; int cost; };
	Threat threats[32]; int tc = 0;
	for (int j = 0; j < (int)(sizeof(UNIT_NAMES)/sizeof(UNIT_NAMES[0])) && tc < 32; j++) {
		int total = 0;
		for (int i = 0; i < Houses.Count(); i++) {
			HouseClass * eh = Houses.Ptr(i);
			if (eh == NULL || !eh->IsActive || !eh->IsHuman) continue;
			HousesType slot = eh->Class->House;
			if (slot == HOUSE_NEUTRAL || slot == HOUSE_JP ||
			    slot == HOUSE_GOOD    || slot == HOUSE_BAD) continue;
			total += eh->LLM_UCount(UNIT_NAMES[j].type);
		}
		if (total <= 0) continue;
		threats[tc].name = UNIT_NAMES[j].name;
		threats[tc].total = total;
		threats[tc].cost = (int)UnitTypeClass::As_Reference(UNIT_NAMES[j].type).Cost_Of();
		tc++;
	}
	// Insertion sort by cost desc (small N).
	for (int a = 1; a < tc; a++) {
		Threat key = threats[a]; int b = a - 1;
		while (b >= 0 && threats[b].cost < key.cost) { threats[b+1] = threats[b]; b--; }
		threats[b+1] = key;
	}
	for (int t = 0; t < tc && (n < outsize - 64); t++) {
		n += _snprintf(out + n, outsize - n,
			"%s{\"type\":\"%s\",\"count\":%d}",
			first ? "" : ",", threats[t].name, threats[t].total);
		first = false;
	}
	n += _snprintf(out + n, outsize - n, "]");
	return n;
}

// ---- POWER GRID (influence map) ----------------------------------------
// Divides the playable map into an 8×8 grid of sectors. Each sector
// accumulates military_power (HP + firepower×3) for every unit and
// building of every active house. Provides spatial awareness for both
// the LLM snapshot and the flanking route planner.

static int const PGRID_COLS = 8;
static int const PGRID_ROWS = 8;

struct PowerGridCell {
	int power[HOUSE_COUNT];  // per-house power in this sector
};
static PowerGridCell g_power_grid[PGRID_ROWS][PGRID_COLS];
static int g_pgrid_cell_w = 1;  // cells per sector column
static int g_pgrid_cell_h = 1;
static int g_pgrid_origin_x = 0;
static int g_pgrid_origin_y = 0;

static void Compute_Power_Grid(void) {
	memset(g_power_grid, 0, sizeof(g_power_grid));
	g_pgrid_origin_x = Map.MapCellX;
	g_pgrid_origin_y = Map.MapCellY;
	g_pgrid_cell_w = (Map.MapCellWidth  > 0) ? ((Map.MapCellWidth  + PGRID_COLS - 1) / PGRID_COLS) : 1;
	g_pgrid_cell_h = (Map.MapCellHeight > 0) ? ((Map.MapCellHeight + PGRID_ROWS - 1) / PGRID_ROWS) : 1;
	if (g_pgrid_cell_w < 1) g_pgrid_cell_w = 1;
	if (g_pgrid_cell_h < 1) g_pgrid_cell_h = 1;

	// Units.
	for (int ui = 0; ui < Units.Count(); ui++) {
		UnitClass * u = Units.Ptr(ui);
		if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
		HouseClass * h = (HouseClass *)u->House;
		if (h == NULL || !h->IsActive) continue;
		int hid = h->ID;
		if (hid < 0 || hid >= HOUSE_COUNT) continue;
		int pw = (int)u->Class->MaxStrength;
		if (u->Class->PrimaryWeapon != NULL) pw += u->Class->PrimaryWeapon->Attack * 3;
		CELL c = Coord_Cell(u->Coord);
		int gx = (Cell_X(c) - g_pgrid_origin_x) / g_pgrid_cell_w;
		int gy = (Cell_Y(c) - g_pgrid_origin_y) / g_pgrid_cell_h;
		if (gx < 0) gx = 0; if (gx >= PGRID_COLS) gx = PGRID_COLS - 1;
		if (gy < 0) gy = 0; if (gy >= PGRID_ROWS) gy = PGRID_ROWS - 1;
		g_power_grid[gy][gx].power[hid] += pw;
	}
	// Infantry.
	for (int ii = 0; ii < Infantry.Count(); ii++) {
		InfantryClass * inf = Infantry.Ptr(ii);
		if (inf == NULL || inf->IsInLimbo || inf->Strength <= 0) continue;
		HouseClass * h = (HouseClass *)inf->House;
		if (h == NULL || !h->IsActive) continue;
		int hid = h->ID;
		if (hid < 0 || hid >= HOUSE_COUNT) continue;
		int pw = (int)inf->Class->MaxStrength;
		if (inf->Class->PrimaryWeapon != NULL) pw += inf->Class->PrimaryWeapon->Attack * 3;
		CELL c = Coord_Cell(inf->Coord);
		int gx = (Cell_X(c) - g_pgrid_origin_x) / g_pgrid_cell_w;
		int gy = (Cell_Y(c) - g_pgrid_origin_y) / g_pgrid_cell_h;
		if (gx < 0) gx = 0; if (gx >= PGRID_COLS) gx = PGRID_COLS - 1;
		if (gy < 0) gy = 0; if (gy >= PGRID_ROWS) gy = PGRID_ROWS - 1;
		g_power_grid[gy][gx].power[hid] += pw;
	}
	// Buildings (defensive structures have firepower; all have HP).
	for (int bi = 0; bi < Buildings.Count(); bi++) {
		BuildingClass * b = Buildings.Ptr(bi);
		if (b == NULL || b->IsInLimbo || b->Strength <= 0) continue;
		HouseClass * h = (HouseClass *)b->House;
		if (h == NULL || !h->IsActive) continue;
		int hid = h->ID;
		if (hid < 0 || hid >= HOUSE_COUNT) continue;
		int pw = (int)b->Class->MaxStrength;
		if (b->Class->PrimaryWeapon != NULL) pw += b->Class->PrimaryWeapon->Attack * 3;
		CELL c = Coord_Cell(b->Coord);
		int gx = (Cell_X(c) - g_pgrid_origin_x) / g_pgrid_cell_w;
		int gy = (Cell_Y(c) - g_pgrid_origin_y) / g_pgrid_cell_h;
		if (gx < 0) gx = 0; if (gx >= PGRID_COLS) gx = PGRID_COLS - 1;
		if (gy < 0) gy = 0; if (gy >= PGRID_ROWS) gy = PGRID_ROWS - 1;
		g_power_grid[gy][gx].power[hid] += pw;
	}
}

// Query: power of a specific house in the 4 quadrants (N/E/S/W) around
// a given cell. Sums grid sectors that fall in each cardinal direction
// within `radius_sectors` of the center sector. Returns weakest side index.
static int Power_By_Quadrant(CELL center, int house_id, int out_dir[4], int radius_sectors = 2) {
	int cx = (Cell_X(center) - g_pgrid_origin_x) / g_pgrid_cell_w;
	int cy = (Cell_Y(center) - g_pgrid_origin_y) / g_pgrid_cell_h;
	if (cx < 0) cx = 0; if (cx >= PGRID_COLS) cx = PGRID_COLS - 1;
	if (cy < 0) cy = 0; if (cy >= PGRID_ROWS) cy = PGRID_ROWS - 1;

	out_dir[0] = out_dir[1] = out_dir[2] = out_dir[3] = 0; // N E S W
	for (int dy = -radius_sectors; dy <= radius_sectors; dy++) {
		for (int dx = -radius_sectors; dx <= radius_sectors; dx++) {
			if (dx == 0 && dy == 0) continue;
			int sx = cx + dx, sy = cy + dy;
			if (sx < 0 || sx >= PGRID_COLS || sy < 0 || sy >= PGRID_ROWS) continue;
			int pw = g_power_grid[sy][sx].power[house_id];
			if (pw == 0) continue;
			int adx = (dx < 0) ? -dx : dx;
			int ady = (dy < 0) ? -dy : dy;
			if (adx > ady) {
				if (dx > 0) out_dir[1] += pw; else out_dir[3] += pw;
			} else if (ady > adx) {
				if (dy > 0) out_dir[2] += pw; else out_dir[0] += pw;
			} else {
				int half = (pw + 1) / 2;
				if (dx > 0) out_dir[1] += half; else out_dir[3] += half;
				if (dy > 0) out_dir[2] += half; else out_dir[0] += half;
			}
		}
	}
	int min_val = out_dir[0], min_dir = 0;
	for (int d = 1; d < 4; d++) {
		if (out_dir[d] < min_val) { min_val = out_dir[d]; min_dir = d; }
	}
	return min_dir;
}

// Per-rival exposure report. For every non-ally active house, emit total
// combat armor, how many of those are garrisoning their own base (<=10
// cells from their Center) vs deployed (>10 cells), and an exposure
// percent. Lets the LLM spot "enemy sallied out of their base, push NOW"
// windows — firepower totals alone would say "don't attack, they have
// too many units", but spatial split reveals the base is undefended.
static int Append_Enemy_Exposure(HouseClass * self, char * out, int outsize) {
	int n = _snprintf(out, outsize, ",\"enemy_exposure\":[");
	bool first = true;
	int const GARRISON_CELLS = 10;
	int const GARRISON_SQ    = GARRISON_CELLS * GARRISON_CELLS;

	for (int hi = 0; hi < Houses.Count(); hi++) {
		HouseClass * eh = Houses.Ptr(hi);
		if (eh == NULL || !eh->IsActive) continue;
		if (eh == self) continue;
		if (self->Is_Ally(eh)) continue;
		HousesType slot = eh->Class->House;
		if (slot == HOUSE_NEUTRAL || slot == HOUSE_JP ||
		    slot == HOUSE_GOOD    || slot == HOUSE_BAD) continue;
		if (eh->CurBuildings == 0 && eh->CurUnits == 0 && eh->CurInfantry == 0) continue;

		int total = 0, home = 0, deployed = 0;
		int mil_hp = 0, mil_fp = 0;
		int base_cx = (eh->Center != 0) ? Cell_X(Coord_Cell(eh->Center)) : -1;
		int base_cy = (eh->Center != 0) ? Cell_Y(Coord_Cell(eh->Center)) : -1;

		for (int ui = 0; ui < Units.Count(); ui++) {
			UnitClass * u = Units.Ptr(ui);
			if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
			if ((HouseClass *)u->House != eh) continue;
			UnitType ut = *u;
			if (ut == UNIT_HARVESTER || ut == UNIT_MCV) continue;
			total++;
			mil_hp += (int)u->Class->MaxStrength;
			if (u->Class->PrimaryWeapon != NULL) mil_fp += u->Class->PrimaryWeapon->Attack;
			if (base_cx < 0) { deployed++; continue; }
			int dx = Cell_X(Coord_Cell(u->Coord)) - base_cx;
			int dy = Cell_Y(Coord_Cell(u->Coord)) - base_cy;
			if (dx*dx + dy*dy <= GARRISON_SQ) home++; else deployed++;
		}
		// Include infantry in military power.
		for (int ii = 0; ii < Infantry.Count(); ii++) {
			InfantryClass * inf = Infantry.Ptr(ii);
			if (inf == NULL || inf->IsInLimbo || inf->Strength <= 0) continue;
			if ((HouseClass *)inf->House != eh) continue;
			mil_hp += (int)inf->Class->MaxStrength;
			if (inf->Class->PrimaryWeapon != NULL) mil_fp += inf->Class->PrimaryWeapon->Attack;
		}
		if (total == 0 && eh->CurInfantry == 0) continue;

		int exposure_pct = (total > 0) ? (deployed * 100 / total) : 0;
		int military_power = mil_hp + mil_fp * 3;

		// Power by quadrant around this enemy's base using the grid.
		static char const * DIR_NAMES[4] = {"N","E","S","W"};
		int dir_power[4] = {0,0,0,0};
		int weakest_dir = 0;
		CELL base_cell = (eh->Center != 0) ? Coord_Cell(eh->Center) : 0;
		if (base_cell != 0) {
			weakest_dir = Power_By_Quadrant(base_cell, eh->ID, dir_power);
		}

		n += _snprintf(out + n, outsize - n,
			"%s{\"house\":\"%s\",\"base_x\":%d,\"base_y\":%d,"
			"\"total_armor\":%d,\"home_armor\":%d,\"deployed_armor\":%d,"
			"\"exposure_pct\":%d,\"military_power\":%d,"
			"\"power_N\":%d,\"power_E\":%d,\"power_S\":%d,\"power_W\":%d,"
			"\"weakest_side\":\"%s\"}",
			first ? "" : ",", Color_Name(eh->RemapColor),
			base_cx, base_cy, total, home, deployed, exposure_pct,
			military_power,
			dir_power[0], dir_power[1], dir_power[2], dir_power[3],
			DIR_NAMES[weakest_dir]);
		first = false;
	}
	n += _snprintf(out + n, outsize - n, "]");
	return n;
}

// Compute combined-arms totals across the house's owned vehicles +
// infantry: total HP, total per-shot firepower, longest weapon range
// (in cells). Lets the model do force-vs-force comparisons without
// memorizing every per-unit stat. Includes enemies too so it can
// see whether a push is winnable.
static int Append_Army_Totals(HouseClass * h, char * out, int outsize) {
	int total_hp = 0;
	int total_firepower = 0;
	int max_range_cells = 0;

	for (int i = 0; i < (int)(sizeof(UNIT_NAMES) / sizeof(UNIT_NAMES[0])); i++) {
		int count = h->LLM_UCount(UNIT_NAMES[i].type);
		if (count <= 0) continue;
		UnitTypeClass const & u = UnitTypeClass::As_Reference(UNIT_NAMES[i].type);
		total_hp += count * (int)u.MaxStrength;
		if (u.PrimaryWeapon != NULL) {
			total_firepower += count * u.PrimaryWeapon->Attack;
			int r = (int)(u.PrimaryWeapon->Range / 256);
			if (r > max_range_cells) max_range_cells = r;
		}
	}
	for (int i = 0; i < (int)(sizeof(INFANTRY_NAMES) / sizeof(INFANTRY_NAMES[0])); i++) {
		// IQuantity is private; CurInfantry gives the total so we can't
		// per-type-iterate without extending the accessors. Approximate
		// by spreading CurInfantry across rifleman stats — good enough
		// for a "do I outweigh them?" gut check.
	}
	// Crude infantry contribution: assume rifleman avg.
	if (h->CurInfantry > 0) {
		InfantryTypeClass const & rif = InfantryTypeClass::As_Reference(INFANTRY_E1);
		total_hp += (int)h->CurInfantry * (int)rif.MaxStrength;
		if (rif.PrimaryWeapon != NULL) {
			total_firepower += (int)h->CurInfantry * rif.PrimaryWeapon->Attack;
		}
	}

	return _snprintf(out, outsize,
		",\"army_total_hp\":%d,\"army_total_firepower\":%d,\"army_max_range_cells\":%d",
		total_hp, total_firepower, max_range_cells);
}

// Append a "can_build" array listing the names from our enum tables that
// the supplied house can actually build RIGHT NOW (prereqs satisfied,
// faction-allowed, tech-level OK). Lets the model pick from a real menu
// instead of guessing the tech tree.
static int Append_Buildable_Lists(HouseClass * h, char * out, int outsize) {
	int n = _snprintf(out, outsize, ",\"can_build_units\":[");
	bool first = true;
	for (int i = 0; i < (int)(sizeof(UNIT_NAMES) / sizeof(UNIT_NAMES[0])); i++) {
		UnitTypeClass const & u = UnitTypeClass::As_Reference(UNIT_NAMES[i].type);
		if (!h->Can_Build(&u, h->ActLike)) continue;
		n += _snprintf(out + n, outsize - n, "%s\"%s\"",
			first ? "" : ",", UNIT_NAMES[i].name);
		first = false;
	}
	n += _snprintf(out + n, outsize - n, "],\"can_build_structs\":[");
	first = true;
	for (int i = 0; i < (int)(sizeof(STRUCT_NAMES) / sizeof(STRUCT_NAMES[0])); i++) {
		BuildingTypeClass const & b = BuildingTypeClass::As_Reference(STRUCT_NAMES[i].type);
		if (!h->Can_Build(&b, h->ActLike)) continue;
		n += _snprintf(out + n, outsize - n, "%s\"%s\"",
			first ? "" : ",", STRUCT_NAMES[i].name);
		first = false;
	}
	n += _snprintf(out + n, outsize - n, "]");
	return n;
}

// Append one house as a JSON object (no trailing comma). Used both for AI
// "self" entries and for the (usually 1) human "enemy" entry. AI entries
// also get a per-house can_build list so the LLM picks from real menus.
static int Append_House_JSON(HouseClass * h, char * out, int outsize) {
	if (h == NULL) return 0;
	int n = _snprintf(out, outsize,
		"{"
			"\"id\":%d,\"name\":\"%s\",\"color\":\"%s\",\"is_human\":%d,"
			"\"credits\":%ld,\"credits_prev\":%ld,\"credits_delta\":%ld,"
			"\"power\":%d,\"drain\":%d,\"power_balance\":%d,\"power_status\":\"%s\","
			"\"buildings\":{"
				"\"refinery\":%d,\"war_factory\":%d,\"barracks\":%d,\"tent\":%d,"
				"\"power\":%d,\"adv_power\":%d,\"radar\":%d,"
				"\"tech\":%d,\"soviet_tech\":%d,"
				"\"mslo\":%d,\"iron\":%d,\"chrono\":%d,"
				"\"pillbox\":%d,\"turret\":%d,\"tesla\":%d,\"flame\":%d,"
				"\"aagun\":%d,\"sam\":%d,\"helipad\":%d,\"airstrip\":%d,"
				"\"const_yard\":%d,\"repair\":%d"
			"},"
			"\"units\":{"
				"\"harvester\":%d,\"mammoth\":%d,\"heavy\":%d,\"medium\":%d,\"light\":%d,"
				"\"apc\":%d,\"jeep\":%d,\"arty\":%d,\"v2\":%d,"
#ifdef FIXIT_CSII
				"\"chrono_tank\":%d,\"tesla_tank\":%d,\"demo_truck\":%d,"
#endif
				"\"mcv\":%d"
			"},"
			"\"infantry_total\":%d"
		"}",
		(int)h->ID, House_Label(h), Color_Name(h->RemapColor), h->IsHuman ? 1 : 0,
		(long)h->Credits,
		g_prev_credits_valid[h->ID] ? g_prev_credits[h->ID] : (long)h->Credits,
		g_prev_credits_valid[h->ID] ? ((long)h->Credits - g_prev_credits[h->ID]) : 0L,
		(int)h->LLM_Power(), (int)h->LLM_Drain(),
		(int)(h->LLM_Power() - h->LLM_Drain()),
		// power_status: critical = brownout (drain > power, defenses
		// offline, slow build), low = within 50 of brownout, ok otherwise.
		(h->LLM_Drain() > h->LLM_Power())            ? "critical" :
		(h->LLM_Power() - h->LLM_Drain() < 50)       ? "low" : "ok",
		(int)h->LLM_BCount(STRUCT_REFINERY),
		(int)h->LLM_BCount(STRUCT_WEAP),
		(int)h->LLM_BCount(STRUCT_BARRACKS),
		(int)h->LLM_BCount(STRUCT_TENT),
		(int)h->LLM_BCount(STRUCT_POWER),
		(int)h->LLM_BCount(STRUCT_ADVANCED_POWER),
		(int)h->LLM_BCount(STRUCT_RADAR),
		(int)h->LLM_BCount(STRUCT_ADVANCED_TECH),
		(int)h->LLM_BCount(STRUCT_SOVIET_TECH),
		(int)h->LLM_BCount(STRUCT_MSLO),
		(int)h->LLM_BCount(STRUCT_IRON_CURTAIN),
		(int)h->LLM_BCount(STRUCT_CHRONOSPHERE),
		(int)h->LLM_BCount(STRUCT_PILLBOX),
		(int)h->LLM_BCount(STRUCT_TURRET),
		(int)h->LLM_BCount(STRUCT_TESLA),
		(int)h->LLM_BCount(STRUCT_FLAME_TURRET),
		(int)h->LLM_BCount(STRUCT_AAGUN),
		(int)h->LLM_BCount(STRUCT_SAM),
		(int)h->LLM_BCount(STRUCT_HELIPAD),
		(int)h->LLM_BCount(STRUCT_AIRSTRIP),
		(int)h->LLM_BCount(STRUCT_CONST),
		(int)h->LLM_BCount(STRUCT_REPAIR),
		(int)h->LLM_UCount(UNIT_HARVESTER),
		(int)h->LLM_UCount(UNIT_HTANK),
		(int)h->LLM_UCount(UNIT_MTANK),
		(int)h->LLM_UCount(UNIT_MTANK2),
		(int)h->LLM_UCount(UNIT_LTANK),
		(int)h->LLM_UCount(UNIT_APC),
		(int)h->LLM_UCount(UNIT_JEEP),
		(int)h->LLM_UCount(UNIT_ARTY),
		(int)h->LLM_UCount(UNIT_V2_LAUNCHER),
#ifdef FIXIT_CSII
		(int)h->LLM_UCount(UNIT_CHRONOTANK),
		(int)h->LLM_UCount(UNIT_TESLATANK),
		(int)h->LLM_UCount(UNIT_DEMOTRUCK),
#endif
		(int)h->LLM_UCount(UNIT_MCV),
		(int)h->CurInfantry
	);

	// Splice extra fields in before the closing brace. Army totals go on
	// every house. AI houses also get decision hints + can_build menus +
	// enemy target/threat lists so the LLM never needs to invent names.
	if (n > 0 && n < outsize - 4) {
		if (out[n - 1] == '}') n--;
		n += Append_Army_Totals(h, out + n, outsize - n);
		if (!h->IsHuman) {
			n += Append_Decision_Hints(h, out + n, outsize - n);
			n += Append_Buildable_Lists(h, out + n, outsize - n);
			n += Append_Enemy_Targets(out + n, outsize - n);
			n += Append_Enemy_Exposure(h, out + n, outsize - n);

			// Stuck-unit list: AI-side detector marked these as wedged for
			// 30s+ post-unstick. LLM can issue per-unit actions using the
			// ref "s<cell>". Cap 8 entries — if more, the engine's default
			// escalation handles the rest.
			CELL stuck_cells[8];
			int  stuck_types[8];
			int sc = h->Collect_Stuck_Units(stuck_cells, stuck_types, 8);
			n += _snprintf(out + n, outsize - n, ",\"stuck\":[");
			for (int si = 0; si < sc && n < outsize - 64; si++) {
				bool is_inf = (stuck_types[si] & 0x10000) != 0;
				int  raw    = stuck_types[si] & 0xFFFF;
				char const * type_name = "UNIT";
				if (is_inf) {
					for (int k = 0; k < (int)(sizeof(INFANTRY_NAMES)/sizeof(INFANTRY_NAMES[0])); k++) {
						if ((int)INFANTRY_NAMES[k].type == raw) { type_name = INFANTRY_NAMES[k].name; break; }
					}
				} else {
					for (int k = 0; k < (int)(sizeof(UNIT_NAMES)/sizeof(UNIT_NAMES[0])); k++) {
						if ((int)UNIT_NAMES[k].type == raw) { type_name = UNIT_NAMES[k].name; break; }
					}
				}
				n += _snprintf(out + n, outsize - n,
					"%s{\"ref\":\"s%d\",\"type\":\"%s\",\"x\":%d,\"y\":%d}",
					(si == 0) ? "" : ",",
					(int)stuck_cells[si], type_name,
					Cell_X(stuck_cells[si]), Cell_Y(stuck_cells[si]));
			}
			n += _snprintf(out + n, outsize - n, "]");
		}
		if (n < outsize - 1) { out[n++] = '}'; out[n] = 0; }
	}
	return n;
}

// Helpers used by the JSON-tree reference builder below.
static int Unit_Range_Cells(UnitType u) {
	UnitTypeClass const & t = UnitTypeClass::As_Reference(u);
	if (t.PrimaryWeapon == NULL) return 0;
	return (int)(t.PrimaryWeapon->Range / 256);
}
static int Unit_Damage(UnitType u) {
	UnitTypeClass const & t = UnitTypeClass::As_Reference(u);
	if (t.PrimaryWeapon == NULL) return 0;
	return t.PrimaryWeapon->Attack;
}
static char const * Unit_Warhead(UnitType u) {
	UnitTypeClass const & t = UnitTypeClass::As_Reference(u);
	if (t.PrimaryWeapon == NULL || t.PrimaryWeapon->WarheadPtr == NULL) return "-";
	return t.PrimaryWeapon->WarheadPtr->IniName ? t.PrimaryWeapon->WarheadPtr->IniName : "-";
}
static int Inf_Range_Cells(InfantryType u) {
	InfantryTypeClass const & t = InfantryTypeClass::As_Reference(u);
	if (t.PrimaryWeapon == NULL) return 0;
	return (int)(t.PrimaryWeapon->Range / 256);
}
static int Inf_Damage(InfantryType u) {
	InfantryTypeClass const & t = InfantryTypeClass::As_Reference(u);
	if (t.PrimaryWeapon == NULL) return 0;
	return t.PrimaryWeapon->Attack;
}
static char const * Inf_Warhead(InfantryType u) {
	InfantryTypeClass const & t = InfantryTypeClass::As_Reference(u);
	if (t.PrimaryWeapon == NULL || t.PrimaryWeapon->WarheadPtr == NULL) return "-";
	return t.PrimaryWeapon->WarheadPtr->IniName ? t.PrimaryWeapon->WarheadPtr->IniName : "-";
}
#define APPENDF(...) n += _snprintf(g_cost_reference + n, sizeof(g_cost_reference) - n, __VA_ARGS__)

// One-shot at first publish — emit a hierarchical tech tree the model can
// navigate to find prereqs IMPLICITLY (each building lists what it unlocks).
// All stats pulled live from the engine so they reflect any rule overrides.
static void Build_Cost_Reference(void) {
	if (g_cost_reference_built) return;
	int n = 0;

	// Helper macro local to this function.
	#define UNIT_STAT_JSON(NAME, U) APPENDF(\
		"{\"cost\":%d,\"hp\":%d,\"armor\":\"%s\",\"dmg\":%d,\"range\":%d,\"wh\":\"%s\"}", \
		(int)UnitTypeClass::As_Reference(U).Cost_Of(), \
		(int)UnitTypeClass::As_Reference(U).MaxStrength, \
		Armor_Name(UnitTypeClass::As_Reference(U).Armor), \
		Unit_Damage(U), Unit_Range_Cells(U), Unit_Warhead(U))
	#define INF_STAT_JSON(NAME, U) APPENDF(\
		"{\"cost\":%d,\"hp\":%d,\"armor\":\"%s\",\"dmg\":%d,\"range\":%d,\"wh\":\"%s\"}", \
		(int)InfantryTypeClass::As_Reference(U).Cost_Of(), \
		(int)InfantryTypeClass::As_Reference(U).MaxStrength, \
		Armor_Name(InfantryTypeClass::As_Reference(U).Armor), \
		Inf_Damage(U), Inf_Range_Cells(U), Inf_Warhead(U))
	#define BCOST(S) (int)BuildingTypeClass::As_Reference(S).Cost_Of()

	APPENDF("TECH_TREE (hierarchical: each building shows what it unlocks. "
		"Stats: cost,hp,armor,dmg,range_cells,warhead):\n");
	APPENDF("{\n");

	// --- Economy / utility ---
	APPENDF("  \"power_plant\":     {\"cost\":%d, \"requires\":[]},\n", BCOST(STRUCT_POWER));
	APPENDF("  \"adv_power\":       {\"cost\":%d, \"requires\":[\"power_plant\"], \"faction\":\"soviet\"},\n", BCOST(STRUCT_ADVANCED_POWER));
	APPENDF("  \"refinery\":        {\"cost\":%d, \"requires\":[\"power_plant\"]},\n", BCOST(STRUCT_REFINERY));
	APPENDF("  \"const_yard\":      {\"cost\":%d, \"requires\":[\"war_factory\"]},\n", BCOST(STRUCT_CONST));
	APPENDF("  \"radar\":           {\"cost\":%d, \"requires\":[\"refinery\"]},\n", BCOST(STRUCT_RADAR));
	APPENDF("  \"repair\":          {\"cost\":%d, \"requires\":[\"war_factory\"]},\n", BCOST(STRUCT_REPAIR));

	// --- Barracks (Allied) ---
	APPENDF("  \"barracks\":        {\"cost\":%d, \"requires\":[\"power_plant\"], \"faction\":\"allied\", \"trains\":{\n", BCOST(STRUCT_BARRACKS));
	APPENDF("      \"RIFLEMAN\":");   INF_STAT_JSON("RIFLEMAN", INFANTRY_E1); APPENDF(",\n");
	APPENDF("      \"GRENADIER\":");  INF_STAT_JSON("GRENADIER", INFANTRY_E2); APPENDF(",\n");
	APPENDF("      \"ROCKET_INF\":"); INF_STAT_JSON("ROCKET_INF", INFANTRY_E3); APPENDF(",\n");
	APPENDF("      \"FLAMER\":");     INF_STAT_JSON("FLAMER", INFANTRY_E4); APPENDF(",\n");
	APPENDF("      \"DOG\":");        INF_STAT_JSON("DOG", INFANTRY_DOG); APPENDF(",\n");
	APPENDF("      \"ENGINEER\":");   INF_STAT_JSON("ENGINEER", INFANTRY_RENOVATOR); APPENDF(",\n");
	APPENDF("      \"MEDIC\":");      INF_STAT_JSON("MEDIC", INFANTRY_MEDIC); APPENDF(",\n");
#ifdef FIXIT_CSII
	APPENDF("      \"MECHANIC\":");   INF_STAT_JSON("MECHANIC", INFANTRY_MECHANIC); APPENDF(",\n");
#endif
	APPENDF("      \"TANYA\":");      INF_STAT_JSON("TANYA", INFANTRY_TANYA); APPENDF("\n");
	APPENDF("  }},\n");

	// --- Tent (Soviet) ---
	APPENDF("  \"tent\":            {\"cost\":%d, \"requires\":[\"power_plant\"], \"faction\":\"soviet\", \"trains\":\"same as barracks (Soviet variant)\"},\n", BCOST(STRUCT_TENT));

	// --- War factory ---
	APPENDF("  \"war_factory\":     {\"cost\":%d, \"requires\":[\"refinery\"], \"produces\":{\n", BCOST(STRUCT_WEAP));
	APPENDF("      \"LIGHT_TANK\":");   UNIT_STAT_JSON("LIGHT_TANK", UNIT_LTANK); APPENDF(",\n");
	APPENDF("      \"MEDIUM_TANK\":");  UNIT_STAT_JSON("MEDIUM_TANK", UNIT_MTANK2); APPENDF(", \"faction\":\"allied\",\n");
	APPENDF("      \"HEAVY_TANK\":");   UNIT_STAT_JSON("HEAVY_TANK", UNIT_MTANK); APPENDF(", \"requires_also\":[\"radar\"], \"faction\":\"soviet\",\n");
	APPENDF("      \"V2_LAUNCHER\":");  UNIT_STAT_JSON("V2_LAUNCHER", UNIT_V2_LAUNCHER); APPENDF(", \"requires_also\":[\"radar\"], \"faction\":\"soviet\", \"role\":\"siege\",\n");
	APPENDF("      \"ARTILLERY\":");    UNIT_STAT_JSON("ARTILLERY", UNIT_ARTY); APPENDF(", \"faction\":\"allied\", \"role\":\"siege\",\n");
	APPENDF("      \"APC\":");          UNIT_STAT_JSON("APC", UNIT_APC); APPENDF(",\n");
	APPENDF("      \"JEEP\":");         UNIT_STAT_JSON("JEEP", UNIT_JEEP); APPENDF(",\n");
#ifdef FIXIT_PHASETRANSPORT
	APPENDF("      \"PHASE_TRANSPORT\":"); UNIT_STAT_JSON("PHASE_TRANSPORT", UNIT_PHASE);
	APPENDF(", \"role\":\"cloaked APC, dragon rocket weapon, all factions\", \"tech_level\":5,\n");
#endif
	APPENDF("      \"NOTE\":\"engine prereqs computed live; can_build_units in each house is authoritative\"\n");
	APPENDF("  }},\n");

	// --- Tech centers ---
	APPENDF("  \"soviet_tech\":     {\"cost\":%d, \"requires\":[\"radar\",\"war_factory\"], \"faction\":\"soviet\", \"unlocks_in_war_factory\":{\n", BCOST(STRUCT_SOVIET_TECH));
	APPENDF("      \"MAMMOTH_TANK\":"); UNIT_STAT_JSON("MAMMOTH_TANK", UNIT_HTANK); APPENDF(",\n");
#ifdef FIXIT_CSII
	APPENDF("      \"TESLA_TANK\":");   UNIT_STAT_JSON("TESLA_TANK", UNIT_TESLATANK); APPENDF(",\n");
	APPENDF("      \"DEMO_TRUCK\":");   UNIT_STAT_JSON("DEMO_TRUCK", UNIT_DEMOTRUCK); APPENDF("\n");
#endif
	APPENDF("  }, \"unlocks_in_barracks\":{\n");
#ifdef FIXIT_CSII
	APPENDF("      \"SHOCK_TROOPER\":"); INF_STAT_JSON("SHOCK_TROOPER", INFANTRY_SHOCK);
	APPENDF(", \"role\":\"elite Soviet anti-armor infantry, tesla weapon\"\n");
#endif
	APPENDF("  }},\n");

	APPENDF("  \"tech_center\":     {\"cost\":%d, \"requires\":[\"radar\",\"war_factory\"], \"faction\":\"allied\"},\n", BCOST(STRUCT_ADVANCED_TECH));

	// --- Allied superweapons ---
	APPENDF("  \"chronosphere\":    {\"cost\":%d, \"requires\":[\"tech_center\"], \"faction\":\"allied\", \"unlocks_in_war_factory\":{\n", BCOST(STRUCT_CHRONOSPHERE));
#ifdef FIXIT_CSII
	APPENDF("      \"CHRONO_TANK\":");  UNIT_STAT_JSON("CHRONO_TANK", UNIT_CHRONOTANK); APPENDF("\n");
#endif
	APPENDF("  }},\n");

	// --- Soviet superweapons ---
	APPENDF("  \"iron_curtain\":    {\"cost\":%d, \"requires\":[\"soviet_tech\"], \"faction\":\"soviet\", \"effect\":\"10s invulnerability on selected unit/structure\"},\n", BCOST(STRUCT_IRON_CURTAIN));
	APPENDF("  \"mslo\":            {\"cost\":%d, \"requires\":[\"tech_center\"], \"effect\":\"nuclear missile, area damage\"},\n", BCOST(STRUCT_MSLO));

	// --- Air ---
	APPENDF("  \"helipad\":         {\"cost\":%d, \"requires\":[\"radar\"]},\n", BCOST(STRUCT_HELIPAD));
	APPENDF("  \"airstrip\":        {\"cost\":%d, \"requires\":[\"radar\"], \"faction\":\"soviet\"},\n", BCOST(STRUCT_AIRSTRIP));

	// --- Defenses ---
	APPENDF("  \"defenses\":{\n");
	APPENDF("      \"PILLBOX\":      {\"cost\":%d, \"role\":\"anti-infantry\"},\n", BCOST(STRUCT_PILLBOX));
	APPENDF("      \"CAMO_PILLBOX\": {\"cost\":%d, \"role\":\"anti-infantry, cloaked\"},\n", BCOST(STRUCT_CAMOPILLBOX));
	APPENDF("      \"FLAME_TURRET\": {\"cost\":%d, \"role\":\"anti-infantry, fire\"},\n", BCOST(STRUCT_FLAME_TURRET));
	APPENDF("      \"TURRET\":       {\"cost\":%d, \"role\":\"anti-armor\", \"faction\":\"allied\"},\n", BCOST(STRUCT_TURRET));
	APPENDF("      \"TESLA\":        {\"cost\":%d, \"role\":\"anti-everything heavy\", \"faction\":\"soviet\", \"requires\":[\"soviet_tech\"], \"power_required\":150},\n", BCOST(STRUCT_TESLA));
	APPENDF("      \"AAGUN\":        {\"cost\":%d, \"role\":\"anti-air\", \"faction\":\"allied\"},\n", BCOST(STRUCT_AAGUN));
	APPENDF("      \"SAM\":          {\"cost\":%d, \"role\":\"anti-air\", \"faction\":\"soviet\"}\n", BCOST(STRUCT_SAM));
	APPENDF("  }\n");

	APPENDF("}\n\n");

	// Compact warhead matchup table.
	APPENDF("WARHEAD_MATCHUPS:\n");
	APPENDF("  AP   -> strong vs heavy/light armor, weak vs infantry\n");
	APPENDF("  HE   -> strong vs structures + light armor, ok vs infantry\n");
	APPENDF("  SA   -> strong vs infantry, useless vs heavy armor\n");
	APPENDF("  Fire -> strong vs infantry, wood structures\n");
	APPENDF("  HollowPoint -> ONLY damages infantry\n");
	APPENDF("  Super -> heavy damage vs everything (Tesla, V2, nuke)\n");

	#undef UNIT_STAT_JSON
	#undef INF_STAT_JSON
	#undef BCOST

	g_cost_reference[sizeof(g_cost_reference) - 1] = 0;
	g_cost_reference_built = true;
	Log("tech tree reference built (%d bytes)", n);
	Log("REFERENCE:\n%s", g_cost_reference);
}
#undef APPENDF

// Build the multi-house battlefield snapshot. AIs are listed under "ai" and
// human players under "humans" (almost always 1). Returns false if no AI
// houses exist (skip the call entirely in that case).
static bool Build_Snapshot_JSON(char * out, int outsize) {
	// Cache strongest-human firepower for ratio computations downstream.
	g_strongest_human_firepower = Compute_Strongest_Human_Firepower();
	if (g_strongest_human_firepower < 1) g_strongest_human_firepower = 1;

	// Refresh the power grid (influence map) — used by enemy_exposure
	// quadrant queries and the flank rally planner.
	Compute_Power_Grid();

	int n = _snprintf(out, outsize,
		"{\"schema\":\"ra-ai-snapshot/3\",\"frame\":%lu,\"ai\":[",
		(unsigned long)Frame);

	bool first = true;
	int ai_count = 0;
	for (int i = 0; i < Houses.Count() && n < outsize - 512; i++) {
		HouseClass * h = Houses.Ptr(i);
		if (h == NULL || !h->IsActive || h->IsHuman) continue;
		// Skip non-player slots: civilians, dinosaurs, GDI/Nod legacy.
		HousesType slot = h->Class->House;
		if (slot == HOUSE_NEUTRAL || slot == HOUSE_JP ||
		    slot == HOUSE_GOOD    || slot == HOUSE_BAD) continue;
		// Skip phantom slots — skirmish pre-init flags all 8 country
		// slots IsActive even when only 4 are in play. A house with no
		// buildings AND no units is a placeholder, not a real player.
		if (h->CurBuildings == 0 && h->CurUnits == 0 && h->CurInfantry == 0) continue;
		if (!first) n += _snprintf(out + n, outsize - n, ",");
		n += Append_House_JSON(h, out + n, outsize - n);
		first = false;
		ai_count++;
	}

	n += _snprintf(out + n, outsize - n, "],\"humans\":[");
	first = true;
	for (int i = 0; i < Houses.Count() && n < outsize - 256; i++) {
		HouseClass * h = Houses.Ptr(i);
		if (h == NULL || !h->IsActive || !h->IsHuman) continue;
		HousesType slot = h->Class->House;
		if (slot == HOUSE_NEUTRAL || slot == HOUSE_JP ||
		    slot == HOUSE_GOOD    || slot == HOUSE_BAD) continue;
		if (h->CurBuildings == 0 && h->CurUnits == 0 && h->CurInfantry == 0) continue;
		if (!first) n += _snprintf(out + n, outsize - n, ",");
		n += Append_House_JSON(h, out + n, outsize - n);
		first = false;
	}
	n += _snprintf(out + n, outsize - n, "]}");
	if (n >= outsize) out[outsize - 1] = 0;

	return ai_count > 0;
}

// ---- Ollama envelope -------------------------------------------------------

// Wrap the snapshot in an Ollama /api/generate body. We need to escape the
// snapshot's quotes/backslashes since it's nested as the prompt string.
static int JSON_Escape(char const * in, char * out, int outsize) {
	int o = 0;
	for (int i = 0; in[i] != 0 && o < outsize - 8; i++) {
		char c = in[i];
		switch (c) {
			case '"':  out[o++] = '\\'; out[o++] = '"';  break;
			case '\\': out[o++] = '\\'; out[o++] = '\\'; break;
			case '\n': out[o++] = '\\'; out[o++] = 'n';  break;
			case '\r': out[o++] = '\\'; out[o++] = 'r';  break;
			case '\t': out[o++] = '\\'; out[o++] = 't';  break;
			default:
				if ((unsigned char)c < 0x20) {
					o += _snprintf(out + o, outsize - o, "\\u%04x", (unsigned char)c);
				} else {
					out[o++] = c;
				}
				break;
		}
	}
	out[o] = 0;
	return o;
}

// JSON-structured system prompt. Reasoning models follow well-typed
// reference data more reliably than prose. Tech prereqs are NOT in this
// prompt — the snapshot's per-house can_build_units array is the source
// of truth (the engine computes Can_Build live every cycle).
// Runtime system prompt — kept minimal because the Modelfile bakes the
// full strategy reference, decision tree, and hard rules. This only
// carries a short reminder so the snapshot isn't seen with zero context.
static char const * SYSTEM_PROMPT =
	"You are the strategic commander. The system prompt has ALL strategy "
	"definitions, decision tree, raid rules, exposure rules, and pursuit "
	"rules. Read the snapshot below, apply the decision tree to EACH "
	"house in ai[], and output one JSON object with one key per house. "
	"target and target_unit MUST be copied from snapshot arrays. "
	"PUSH and RAID when exposure is high — hoarding is losing.";

// Response template — kept minimal since the Modelfile bakes the full
// strategy reference, decision tree, raid rules, exposure rules. Only
// remind output shape + key requirement.
static char const * RESPONSE_TEMPLATE =
	"OUTPUT: pure JSON. First char '{', last char '}'. No prose.\n"
	"Default: strategy=ARMY_BUILD, reason=armor_below_threshold, pursuit=LOCAL.\n\n"
	"Each house key: {\"strategy\":\"...\",\"reason\":\"...\",\"target\":\"...\","
	"\"target_unit\":\"...\",\"pursuit\":\"HOLD|LOCAL|FULL\"}\n"
	"target from enemy_buildings_present[], target_unit from enemy_threats[].type, or \"\".\n"
	"Include pursuit on EVERY house.\n\n"
	"Apply the decision tree to EACH house in ai[]. "
	"PUSH and RAID when exposure is high or when can_raid flags are true. "
	"Hoarding tanks forever and never attacking is a FAILURE STATE — the "
	"purpose of building an army is to USE it.\n\n"
	"OPTIONAL tactical_orders[] (up to 4 per house): differentiate unit roles.\n"
	"  Example: [{\"unit_type\":\"V2_LAUNCHER\",\"target\":\"TURRET\"},\n"
	"            {\"unit_type\":\"HEAVY_TANK\",\"target\":\"CONST_YARD\"}]\n"
	"  Engine finds nearest own-unit of unit_type and sends it to attack\n"
	"  nearest enemy matching target. Use for combined arms: V2s on defenses,\n"
	"  tanks on production, helis on harvesters. target can be a building or\n"
	"  unit type name.";

static int Build_Ollama_Body(char const * snapshot_json, char * out, int outsize) {
	// Scan the snapshot's ai[] array for real house ids and build a
	// strong, per-cycle reminder of the exact keys the model must emit.
	// Fixes the "LLM echoes example ids (house_4, house_5) from the
	// prompt instead of reading ai[].id" failure mode that killed 60% of
	// cycles in the 20260415_165823 log.
	char id_line[512];
	char id_line_bottom[512];
	int il = _snprintf(id_line, sizeof(id_line),
		"MANDATORY KEYS FOR THIS RESPONSE: ");
	bool first_id = true;
	int id_count = 0;
	{
		char const * p = snapshot_json;
		// Only consider ids that appear inside the "ai":[ ... ] block.
		char const * ai_start = strstr(p, "\"ai\":[");
		char const * ai_end   = ai_start ? strstr(ai_start, "],\"humans\"") : NULL;
		if (ai_start != NULL && ai_end != NULL) {
			char const * q = ai_start;
			while (q < ai_end) {
				char const * idk = strstr(q, "\"id\":");
				if (idk == NULL || idk > ai_end) break;
				idk += 5;
				while (*idk == ' ') idk++;
				int hid = atoi(idk);
				il += _snprintf(id_line + il, (int)sizeof(id_line) - il,
					"%shouse_%d", first_id ? "" : ", ", hid);
				first_id = false;
				id_count++;
				q = idk + 1;
			}
		}
	}
	if (first_id) {
		// No ids found — leave lines empty, scenarios will still apply.
		id_line[0] = 0;
		id_line_bottom[0] = 0;
	} else {
		_snprintf(id_line + il, (int)sizeof(id_line) - il,
			"\nYour response MUST contain EXACTLY %d top-level keys — one per house listed above.\n"
			"If your response has fewer than %d keys, you have FAILED the task and must regenerate.\n"
			"Do NOT emit house_4, house_5, house_12 or any other id not listed above.\n"
			"The example output shapes below use placeholder ids — ignore the ids, copy the SHAPE.\n",
			id_count, id_count);
		// Repeat at the bottom so it's freshest in context AFTER the
		// response template. Models tend to ignore instructions far
		// back in the prompt when the snapshot is large.
		_snprintf(id_line_bottom, sizeof(id_line_bottom),
			"FINAL REMINDER — your response MUST be a single JSON object with EXACTLY %d keys: ",
			id_count);
		int bl = (int)strlen(id_line_bottom);
		char const * first = strchr(id_line, ':');
		if (first != NULL) {
			first++;
			while (*first == ' ') first++;
			char const * nl = strchr(first, '\n');
			int len = nl ? (int)(nl - first) : (int)strlen(first);
			if (bl + len < (int)sizeof(id_line_bottom) - 4) {
				memcpy(id_line_bottom + bl, first, len);
				id_line_bottom[bl + len] = '.';
				id_line_bottom[bl + len + 1] = 0;
			}
		}
	}

	// Order: ID mandate FIRST (before system prompt so it's the very
	// first instruction the model reads and sets expectations), then
	// system prompt, reference data, snapshot, response template,
	// bottom ID reminder LAST so both ends of the context window carry
	// the key requirement. Previous ordering put IDs between snapshot
	// and template, which the model kept ignoring in ~90% of cycles.
	char prompt[32768];
	int p = _snprintf(prompt, sizeof(prompt),
		"%s\n\n%s\n\n%s\n\nCURRENT BATTLEFIELD SNAPSHOT:\n%s\n\n%s\n\n%s",
		id_line,
		SYSTEM_PROMPT,
		g_cost_reference_built ? g_cost_reference : "",
		snapshot_json,
		RESPONSE_TEMPLATE,
		id_line_bottom);
	if (p < 0 || p >= (int)sizeof(prompt)) prompt[sizeof(prompt) - 1] = 0;

	// Escape the prompt for embedding in the JSON body.
	static char escaped[40000];
	JSON_Escape(prompt, escaped, sizeof(escaped));

	// NOTE on format:json — deepseek-r1 (and other reasoning models) emit a
	// <think>...</think> block BEFORE the answer. Constrained-JSON mode
	// fights that and produces broken output. We use plain text mode and
	// strip the think block in the worker before the JSON parser runs.
	// Bigger num_predict so the model has room to reason then answer.
	// JSON SCHEMA CONSTRAINT — Ollama 0.5+ accepts a schema object in
	// the `format` field. This forces the model's sampler to only emit
	// tokens that produce JSON matching the schema. Eliminates the
	// "strategy=Ammo_Balance" class of hallucinations at the sampler
	// level. `additionalProperties` is used so arbitrary house_<id>
	// keys pass validation.
	int n = _snprintf(out, outsize,
		"{"
		"\"model\":\"%s\","
		"\"prompt\":\"%s\","
		"\"stream\":false,"
		"\"format\":{"
			"\"type\":\"object\","
			"\"additionalProperties\":{"
				"\"type\":\"object\","
				"\"properties\":{"
					"\"strategy\":{\"type\":\"string\",\"enum\":["
						"\"GROW\",\"ARMY_BUILD\",\"SIEGE_PREP\","
						"\"PUSH_BUILDING\",\"PUSH_UNIT\",\"STAGE_ATTACK\","
						"\"BUILD_DEFENSES\",\"SURRENDER\",\"DEFEND\",\"ABB\"]},"
					"\"reason\":{\"type\":\"string\"},"
					"\"target\":{\"type\":\"string\"},"
					"\"target_unit\":{\"type\":\"string\"},"
					"\"pursuit\":{\"type\":\"string\",\"enum\":[\"HOLD\",\"LOCAL\",\"FULL\"]},"
					"\"stuck_actions\":{\"type\":\"array\",\"items\":{"
						"\"type\":\"object\","
						"\"properties\":{"
							"\"ref\":{\"type\":\"string\"},"
							"\"action\":{\"type\":\"string\",\"enum\":[\"scatter\",\"recall\",\"abandon\",\"teleport\"]}"
						"},"
						"\"required\":[\"ref\",\"action\"]"
					"}},"
					"\"tactical_orders\":{\"type\":\"array\",\"items\":{"
						"\"type\":\"object\","
						"\"properties\":{"
							"\"unit_type\":{\"type\":\"string\"},"
							"\"action\":{\"type\":\"string\",\"enum\":[\"attack_type\"]},"
							"\"target\":{\"type\":\"string\"}"
						"},"
						"\"required\":[\"unit_type\",\"target\"]"
					"}}"
				"},"
				"\"required\":[\"strategy\"]"
			"}"
		"},"
		"\"options\":{\"temperature\":0.15,\"num_predict\":3072}"
		"}",
		OLLAMA_MODEL, escaped
	);
	return (n > 0) ? n : 0;
}

// ---- Response parsing ------------------------------------------------------
//
// Ollama returns: {"model":"...","response":"<INNER JSON STRING>","done":true,...}
// We need to (a) extract the response string, (b) un-escape it, (c) parse
// the inner object's known fields. All hand-rolled; no JSON lib dependency.

static bool Find_String_Field(char const * json, char const * key, char * out, int outsize) {
	out[0] = 0;
	if (json == NULL) return false;

	// Build "key" with quotes.
	char needle[64];
	_snprintf(needle, sizeof(needle), "\"%s\"", key);
	char const * p = strstr(json, needle);
	if (p == NULL) return false;
	p += strlen(needle);
	while (*p == ' ' || *p == ':' || *p == '\t') p++;
	if (*p != '"') return false;
	p++;

	int o = 0;
	while (*p != 0 && o < outsize - 1) {
		if (*p == '\\' && p[1] != 0) {
			char esc = p[1];
			switch (esc) {
				case '"':  out[o++] = '"';  break;
				case '\\': out[o++] = '\\'; break;
				case '/':  out[o++] = '/';  break;
				case 'n':  out[o++] = '\n'; break;
				case 'r':  out[o++] = '\r'; break;
				case 't':  out[o++] = '\t'; break;
				case 'u':
					// Skip 4 hex chars (we don't care about Unicode here).
					if (p[2] && p[3] && p[4] && p[5]) {
						out[o++] = '?';
						p += 4;
					}
					break;
				default: out[o++] = esc; break;
			}
			p += 2;
		} else if (*p == '"') {
			out[o] = 0;
			return true;
		} else {
			out[o++] = *p++;
		}
	}
	out[o] = 0;
	return false;
}

// Extract the object value following `"key"` (i.e. capture the matching
// {...} including its braces). Brace-balanced, string-aware. Used to pull
// each `"house_<id>": {...}` block out of the LLM's top-level reply so we
// can run the field parsers scoped to that house.
static bool Extract_Object_Field(char const * json, char const * key, char * out, int outsize) {
	out[0] = 0;
	if (json == NULL) return false;
	char needle[64];
	_snprintf(needle, sizeof(needle), "\"%s\"", key);
	char const * p = strstr(json, needle);
	if (p == NULL) return false;
	p += strlen(needle);
	while (*p == ' ' || *p == ':' || *p == '\t' || *p == '\n' || *p == '\r') p++;
	if (*p != '{') return false;

	int depth = 0;
	bool in_string = false;
	bool escape = false;
	int o = 0;
	while (*p != 0 && o < outsize - 1) {
		out[o++] = *p;
		if (escape) { escape = false; p++; continue; }
		if (in_string) {
			if (*p == '\\')      escape = true;
			else if (*p == '"')  in_string = false;
			p++; continue;
		}
		if (*p == '"')      in_string = true;
		else if (*p == '{') depth++;
		else if (*p == '}') {
			depth--;
			if (depth == 0) { out[o] = 0; return true; }
		}
		p++;
	}
	out[o] = 0;
	return false;
}

static bool Find_Bool_Field(char const * json, char const * key) {
	char needle[64];
	_snprintf(needle, sizeof(needle), "\"%s\"", key);
	char const * p = strstr(json, needle);
	if (p == NULL) return false;
	p += strlen(needle);
	while (*p == ' ' || *p == ':' || *p == '\t') p++;
	return (strncmp(p, "true", 4) == 0);
}

// Parse the validated advice from the inner LLM JSON response. Returns
// false if the response was malformed enough that nothing usable came out.
static bool Parse_Inner_Advice(char const * inner_json, LLMAdvice & advice) {
	char buf[128];

	advice.Strategy       = AISTRAT_NONE;
	advice.Reason         = AIREASON_NONE;
	advice.Pursuit        = AIPURSUIT_DEFAULT;
	advice.StuckActionCount = 0;
	advice.TacticalOrderCount = 0;
	advice.BuildNext      = UNIT_NONE;
	advice.BuildStruct    = STRUCT_NONE;
	advice.AttackNow      = false;
	advice.TargetPriority = STRUCT_NONE;
	advice.TargetUnitType = UNIT_NONE;
	advice.CancelBuilding = false;
	advice.CancelUnit     = false;

	// Read the strategy + reason + targets the LLM picked from menus.
	if (Find_String_Field(inner_json, "strategy", buf, sizeof(buf))) {
		advice.Strategy = Lookup_Strategy(buf);
	}
	if (Find_String_Field(inner_json, "reason", buf, sizeof(buf))) {
		advice.Reason = Lookup_Reason(buf);
	}
	if (Find_String_Field(inner_json, "pursuit", buf, sizeof(buf))) {
		advice.Pursuit = Lookup_Pursuit(buf);
	}

	// stuck_actions:[{"ref":"s<cell>","action":"scatter|recall|abandon|teleport"},...]
	{
		char const * arr = strstr(inner_json, "\"stuck_actions\"");
		if (arr != NULL) {
			arr = strchr(arr, '[');
			char const * end = arr ? strchr(arr, ']') : NULL;
			if (arr != NULL && end != NULL) {
				char const * p = arr;
				while (p < end && advice.StuckActionCount < 8) {
					char const * ref_key = strstr(p, "\"ref\"");
					if (ref_key == NULL || ref_key > end) break;
					char const * qs = strchr(ref_key + 5, '"');
					if (qs == NULL) break;
					qs = strchr(qs + 1, '"');
					if (qs == NULL) break;
					qs++;
					char const * qe = strchr(qs, '"');
					if (qe == NULL || qe > end) break;
					char ref[32];
					int rlen = (int)(qe - qs);
					if (rlen >= (int)sizeof(ref)) rlen = (int)sizeof(ref) - 1;
					memcpy(ref, qs, rlen); ref[rlen] = 0;

					char const * act_key = strstr(qe, "\"action\"");
					if (act_key == NULL || act_key > end) break;
					char const * as = strchr(act_key + 8, '"');
					if (as == NULL) break;
					as = strchr(as + 1, '"');
					if (as == NULL) break;
					as++;
					char const * ae = strchr(as, '"');
					if (ae == NULL || ae > end) break;
					char action[32];
					int alen = (int)(ae - as);
					if (alen >= (int)sizeof(action)) alen = (int)sizeof(action) - 1;
					memcpy(action, as, alen); action[alen] = 0;

					// Parse ref: expect s<cell>
					int cell = -1;
					if ((ref[0] == 's' || ref[0] == 'S') && ref[1] != 0) {
						cell = atoi(ref + 1);
					}
					LLMAdvice::StuckActionType act = LLMAdvice::STUCK_ACTION_NONE;
					if      (_stricmp(action, "scatter")  == 0) act = LLMAdvice::STUCK_ACTION_SCATTER;
					else if (_stricmp(action, "recall")   == 0) act = LLMAdvice::STUCK_ACTION_RECALL;
					else if (_stricmp(action, "abandon")  == 0) act = LLMAdvice::STUCK_ACTION_ABANDON;
					else if (_stricmp(action, "teleport") == 0) act = LLMAdvice::STUCK_ACTION_TELEPORT;

					if (cell > 0 && act != LLMAdvice::STUCK_ACTION_NONE) {
						int idx = advice.StuckActionCount++;
						advice.StuckActions[idx].Cell   = cell;
						advice.StuckActions[idx].Action = act;
					}
					p = ae + 1;
				}
			}
		}
	}

	// tactical_orders:[{"unit_type":"V2_LAUNCHER","action":"attack_type","target":"TURRET"}, ...]
	// Parses type + target + action. Action resolves to attack_building
	// or attack_unit based on whether target lookups hit a StructType or
	// UnitType table. Cap at 4 orders per cycle.
	{
		char const * arr = strstr(inner_json, "\"tactical_orders\"");
		if (arr != NULL) {
			arr = strchr(arr, '[');
			char const * end = arr ? strchr(arr, ']') : NULL;
			if (arr != NULL && end != NULL) {
				char const * p = arr;
				while (p < end && advice.TacticalOrderCount < 4) {
					char const * ut_k = strstr(p, "\"unit_type\"");
					if (ut_k == NULL || ut_k > end) break;
					char const * ut_qs = strchr(ut_k + 11, '"');
					if (ut_qs == NULL) break;
					ut_qs = strchr(ut_qs + 1, '"');
					if (ut_qs == NULL) break;
					ut_qs++;
					char const * ut_qe = strchr(ut_qs, '"');
					if (ut_qe == NULL || ut_qe > end) break;
					char ut_buf[48];
					int ut_len = (int)(ut_qe - ut_qs);
					if (ut_len >= (int)sizeof(ut_buf)) ut_len = (int)sizeof(ut_buf) - 1;
					memcpy(ut_buf, ut_qs, ut_len); ut_buf[ut_len] = 0;

					char const * tg_k = strstr(ut_qe, "\"target\"");
					if (tg_k == NULL || tg_k > end) break;
					char const * tg_qs = strchr(tg_k + 8, '"');
					if (tg_qs == NULL) break;
					tg_qs = strchr(tg_qs + 1, '"');
					if (tg_qs == NULL) break;
					tg_qs++;
					char const * tg_qe = strchr(tg_qs, '"');
					if (tg_qe == NULL || tg_qe > end) break;
					char tg_buf[48];
					int tg_len = (int)(tg_qe - tg_qs);
					if (tg_len >= (int)sizeof(tg_buf)) tg_len = (int)sizeof(tg_buf) - 1;
					memcpy(tg_buf, tg_qs, tg_len); tg_buf[tg_len] = 0;

					UnitType ur = Lookup_Unit(ut_buf);
					// Try building first, then unit. Action follows the hit.
					StructType tgs = Lookup_Struct(tg_buf);
					UnitType   tgu = (tgs == STRUCT_NONE) ? Lookup_Unit(tg_buf) : UNIT_NONE;

					if (ur != UNIT_NONE && (tgs != STRUCT_NONE || tgu != UNIT_NONE)) {
						int idx = advice.TacticalOrderCount++;
						advice.TacticalOrders[idx].UnitRole = ur;
						if (tgs != STRUCT_NONE) {
							advice.TacticalOrders[idx].Action = LLMAdvice::TACTIC_ATTACK_BUILDING;
							advice.TacticalOrders[idx].TargetStruct = tgs;
							advice.TacticalOrders[idx].TargetUnit   = UNIT_NONE;
						} else {
							advice.TacticalOrders[idx].Action = LLMAdvice::TACTIC_ATTACK_UNIT;
							advice.TacticalOrders[idx].TargetStruct = STRUCT_NONE;
							advice.TacticalOrders[idx].TargetUnit   = tgu;
						}
					}
					p = tg_qe + 1;
				}
			}
		}
	}

	StructType target_struct = STRUCT_NONE;
	UnitType   target_unit   = UNIT_NONE;
	char target_raw[128];
	target_raw[0] = 0;
	if (Find_String_Field(inner_json, "target", buf, sizeof(buf))) {
		target_struct = Lookup_Struct(buf);
		strncpy(target_raw, buf, sizeof(target_raw) - 1);
		target_raw[sizeof(target_raw) - 1] = 0;
		// STRICT VALIDATION: target field should be a building type from
		// enemy_buildings_present[]. The model frequently writes house
		// names ("TURKEY"), unit names ("TANK"), the literal word "enemy",
		// or snapshot field names ("enemy_exposure"). Log every rejection
		// so we can see the rate and mine for new aliases.
		if (target_struct == STRUCT_NONE && buf[0] != 0) {
			Log("TARGET_REJECT '%s' — not a valid building type", buf);
		}
	}
	if (Find_String_Field(inner_json, "target_unit", buf, sizeof(buf))) {
		target_unit = Lookup_Unit(buf);
	}
	// CROSS-FIELD RESCUE: model often puts a unit name in the `target`
	// slot instead of `target_unit` (logged as FUZZY_MISS [struct]
	// 'MAMMOTH_TANK'). If target didn't match a building AND target_unit
	// is empty, try parsing the raw target as a unit name.
	if (target_struct == STRUCT_NONE && target_unit == UNIT_NONE && target_raw[0] != 0) {
		UnitType maybe = Lookup_Unit(target_raw);
		if (maybe != UNIT_NONE) {
			target_unit = maybe;
			Log("CROSS_FIELD target='%s' rescued as target_unit", target_raw);
		}
	}

	// Strategy dispatch — translate the chosen tactic into the per-cycle
	// fields the existing AI_Unit / AI_Attack overrides already consume.
	switch (advice.Strategy) {
		case AISTRAT_GROW:
			// Engine top-3 picker handles unit choice (don't override).
			advice.BuildNext = UNIT_NONE;
			advice.AttackNow = false;
			break;

		case AISTRAT_ARMY_BUILD:
			// Engine picks the offensive unit (reliable). No attack yet.
			advice.BuildNext = UNIT_NONE;
			advice.AttackNow = false;
			break;

		case AISTRAT_SIEGE_PREP:
			// Force V2_LAUNCHER if available; else ARTILLERY. Engine's
			// Can_Build check at the override site will silently drop if
			// neither is available, fallback to top-3 picker.
			advice.BuildNext = UNIT_V2_LAUNCHER;  // engine prefers if buildable
			advice.AttackNow = false;
			break;

		case AISTRAT_PUSH_BUILDING:
			advice.BuildNext = UNIT_NONE;         // engine picks
			advice.AttackNow = true;
			advice.TargetPriority = target_struct;
			break;

		case AISTRAT_PUSH_UNIT:
			advice.BuildNext = UNIT_NONE;
			advice.AttackNow = true;
			advice.TargetUnitType = target_unit;
			advice.TargetPriority = target_struct;  // optional fallback
			break;

		case AISTRAT_STAGE_ATTACK:
			// Pre-push staging: send combat units to rally, HOLD them
			// there until critical mass. AttackNow=false so AI_Attack
			// won't fire a HUNT wave. AI tick auto-promotes to
			// PUSH_BUILDING once 60%+ of armor is at the rally.
			advice.BuildNext = UNIT_NONE;
			advice.AttackNow = false;
			advice.TargetPriority = target_struct;  // anchor for rally direction
			break;

		case AISTRAT_BUILD_DEFENSES:
			// No attack. Engine's Check_Build_Defense sees our advice
			// and bumps defense urgency to URGENCY_CRITICAL so the next
			// build slot pulls pillbox/turret/tesla/sam from the ladder.
			advice.BuildNext = UNIT_NONE;
			advice.AttackNow = false;
			break;

		case AISTRAT_SURRENDER:
			// The LLM has decided this house is in a terminal position.
			// Engine will Fire_Sale all remaining buildings for credit
			// refund and send every remaining unit on MISSION_HUNT to
			// die gloriously. No more build, no more defend.
			advice.BuildNext = UNIT_NONE;
			advice.AttackNow = false;
			break;

		case AISTRAT_DEFEND:
			advice.BuildNext = UNIT_NONE;
			advice.AttackNow = false;
			break;

		case AISTRAT_ABB:
			// "Always Be Building Tanks" — engine-side override picks the
			// best tank available (mammoth > heavy > medium > light, with
			// faction fallbacks). Set sentinel; AI_Unit walks the chain.
			advice.BuildNext = UNIT_HTANK;  // Mammoth as the optimistic pick
			advice.AttackNow = false;
			break;

		case AISTRAT_RAID_CHRONO:
			// Surgical: ~2 chrono tanks teleport onto target struct.
			// Engine suppresses the main wave and runs a dedicated raid
			// dispatcher. TargetPriority carries the intended HVT.
			advice.BuildNext      = UNIT_NONE;
			advice.AttackNow      = true;
			advice.TargetPriority = target_struct;
			break;

		case AISTRAT_RAID_ENGINEER:
			// APC + engineers capture run. Engineers hijack a CY or
			// tech center, which is often a game-ending move.
			advice.BuildNext      = UNIT_NONE;
			advice.AttackNow      = true;
			advice.TargetPriority = target_struct;
			break;

		default:
			break;
	}

	// EARLY-GAME COOLDOWN: for the first 10 game-minutes (9000 frames),
	// override any aggressive strategy to ARMY_BUILD. The LLM's first
	// response always triggers a rush before anyone has a base —
	// everyone charges with starting units and dies. Let economies
	// establish before allowing real attacks.
	if ((unsigned long)Frame < 9000 && advice.AttackNow) {
		advice.Strategy  = AISTRAT_ARMY_BUILD;
		advice.AttackNow = false;
		advice.Pursuit   = AIPURSUIT_LOCAL;
	}

	// ENGINE OVERRIDE: raid strategies are only valid when the house has
	// the inventory. The model repeatedly picks RAID_CHRONO/ENGINEER even
	// when can_raid flags are false. Downgrade to PUSH_BUILDING so the
	// attack intent is preserved but the delivery mechanism is achievable.
	// (Raids are also removed from the JSON schema enum, but fuzzy lookup
	// aliases can still resolve to them.)
	if (advice.Strategy == AISTRAT_RAID_CHRONO || advice.Strategy == AISTRAT_RAID_ENGINEER) {
		advice.Strategy = AISTRAT_PUSH_BUILDING;
		advice.AttackNow = true;
	}

	// ENGINE OVERRIDE: attack strategies MUST use FULL pursuit. The model
	// frequently sets HOLD on PUSH/RAID, which causes the pursuit leash
	// to yank units back the moment they leave base — creating the
	// "dancing tanks" behavior. HOLD pursuit on an attack is a logical
	// contradiction; override it here so the leash can't interfere.
	if (advice.AttackNow) {
		advice.Pursuit = AIPURSUIT_FULL;
	}

	advice.ReceivedTickMs = GetTickCount();
	return true;
}

// ---- WinHTTP POST ----------------------------------------------------------

static bool Post_To_Ollama(char const * body, int body_len, char * response_out, int response_outsize) {
	response_out[0] = 0;
	if (g_hConnect == NULL) return false;

	HINTERNET hReq = WinHttpOpenRequest(g_hConnect, L"POST", OLLAMA_PATH,
		NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, 0);
	if (hReq == NULL) return false;

	wchar_t const * headers = L"Content-Type: application/json\r\n";
	BOOL ok = WinHttpSendRequest(hReq, headers, (DWORD)-1L,
		(LPVOID)body, (DWORD)body_len, (DWORD)body_len, 0);
	if (!ok) { WinHttpCloseHandle(hReq); return false; }

	ok = WinHttpReceiveResponse(hReq, NULL);
	if (!ok) { WinHttpCloseHandle(hReq); return false; }

	int total = 0;
	for (;;) {
		DWORD avail = 0;
		if (!WinHttpQueryDataAvailable(hReq, &avail)) break;
		if (avail == 0) break;
		if (total + (int)avail >= response_outsize - 1) avail = response_outsize - 1 - total;
		if (avail == 0) break;
		DWORD read = 0;
		if (!WinHttpReadData(hReq, response_out + total, avail, &read)) break;
		total += (int)read;
		if (read == 0) break;
	}
	response_out[total] = 0;

	WinHttpCloseHandle(hReq);
	return total > 0;
}

// ---- Worker thread ---------------------------------------------------------

// Reverse-lookup: enum -> friendly name string. Moved up from below so
// the worker can use them when building the JSONL decisions record.
static char const * Name_Of_Unit(UnitType u) {
	for (int i = 0; i < (int)(sizeof(UNIT_NAMES) / sizeof(UNIT_NAMES[0])); i++) {
		if (UNIT_NAMES[i].type == u) return UNIT_NAMES[i].name;
	}
	return NULL;
}
static char const * Name_Of_Struct(StructType s) {
	for (int i = 0; i < (int)(sizeof(STRUCT_NAMES) / sizeof(STRUCT_NAMES[0])); i++) {
		if (STRUCT_NAMES[i].type == s) return STRUCT_NAMES[i].name;
	}
	return NULL;
}

static DWORD WINAPI Worker_Proc(LPVOID) {
	Log("worker thread started");
	for (;;) {
		WaitForSingleObject(g_wake_event, INFINITE);
		if (g_shutdown) break;

		// Snapshot the request under CS so the game thread can't trample it.
		static char request[8192];
		bool have_request = false;
		EnterCriticalSection(&g_cs);
		if (g_request_pending) {
			memcpy(request, (const void *)g_request_json, sizeof(request));
			g_request_pending = false;
			have_request = true;
		}
		LeaveCriticalSection(&g_cs);
		if (!have_request) continue;

		// Build the Ollama request body.
		static char body[48000];
		int body_len = Build_Ollama_Body(request, body, sizeof(body));
		if (body_len <= 0) { Log("body build failed"); continue; }

		Log("POST -> ollama (body=%d bytes)", body_len);

		static char response[65536];
		bool ok = Post_To_Ollama(body, body_len, response, sizeof(response));
		if (!ok) {
			Log("POST failed (Ollama not running? wrong model name?)");
			continue;
		}

		// Pull the inner LLM response out of Ollama's envelope. Bigger
		// buffer because reasoning models can produce long <think> blocks
		// before the answer.
		char inner[24576];
		if (!Find_String_Field(response, "response", inner, sizeof(inner))) {
			Log("ollama response missing 'response' field. raw=%.500s", response);
			continue;
		}

		// Log the FULL raw model response (think tags included) up to a
		// large cap so we can diagnose empty / truncated answers.
		Log("RAW response (%d chars): %.4000s", (int)strlen(inner), inner);

		// JSONL: raw response as a single record. JSON-escape the inner
		// text so it can live inside a string field.
		{
			static char escaped_inner[48000];
			JSON_Escape(inner, escaped_inner, sizeof(escaped_inner));
			static char jline[50000];
			_snprintf(jline, sizeof(jline),
				"{\"type\":\"raw_response\",\"text\":\"%s\"}",
				escaped_inner);
			jline[sizeof(jline) - 1] = 0;
			Log_JSONL(jline);
		}

		// Reasoning-model preamble strip: deepseek-r1 etc. wrap their
		// internal reasoning in <think>...</think> before emitting the
		// actual answer. Skip past the closing tag if present so our
		// JSON parser sees only the answer body.
		{
			char * close = strstr(inner, "</think>");
			if (close != NULL) {
				close += strlen("</think>");
				memmove(inner, close, strlen(close) + 1);
			}
		}

		// Markdown-fence strip: reasoning models often wrap JSON in
		// ```json ... ``` blocks. Find the first '{' and treat that as
		// the start of the JSON; everything before is preamble noise.
		{
			char * brace = strchr(inner, '{');
			if (brace != NULL && brace != inner) {
				memmove(inner, brace, strlen(brace) + 1);
			}
			// Trim trailing fence/whitespace after last '}' so end markers
			// like "```" don't hang off the JSON.
			int len = (int)strlen(inner);
			while (len > 0 && inner[len - 1] != '}') { inner[--len] = 0; }
		}

		// Multi-house parse: walk every potential house ID, look for
		// `"house_<id>"` block in the inner JSON, parse it. Silently
		// drop any entry that targets a human house — the model
		// occasionally emits commands for the human player and we
		// don't want those banners or the slot hijacked.
		//
		// JSONL accumulation: build one "parsed" record with the full
		// decisions array as we go.
		static char jline_parsed[8192];
		int jp = _snprintf(jline_parsed, sizeof(jline_parsed),
			"{\"type\":\"parsed\",\"decisions\":[");
		bool jfirst = true;
		int parsed_count = 0;
		for (int hid = 0; hid < HOUSE_COUNT; hid++) {
			char block_key[32];
			_snprintf(block_key, sizeof(block_key), "house_%d", hid);
			char block[1024];
			if (!Extract_Object_Field(inner, block_key, block, sizeof(block))) continue;

			HouseClass * target = HouseClass::As_Pointer((HousesType)hid);
			if (target == NULL || !target->IsActive || target->IsHuman) {
				Log("dropped advice for non-AI house %d", hid);
				continue;
			}
			// Same filter as the snapshot: skirmish pre-inits all country
			// slots IsActive=true even when only a few are playing. Drop
			// anything with no game presence so the model can't command
			// phantom houses by inventing IDs.
			if (target->CurBuildings == 0 && target->CurUnits == 0 &&
			    target->CurInfantry == 0) {
				Log("dropped advice for phantom AI house %d (no presence)", hid);
				continue;
			}
			HousesType slot = target->Class->House;
			if (slot == HOUSE_NEUTRAL || slot == HOUSE_JP ||
			    slot == HOUSE_GOOD    || slot == HOUSE_BAD) {
				Log("dropped advice for non-player slot %d", hid);
				continue;
			}

			LLMAdvice fresh;
			Parse_Inner_Advice(block, fresh);

			// AUTO-AGGRESSION OVERRIDE: if the LLM has picked a passive
			// strategy (ARMY_BUILD / GROW) for 3+ consecutive cycles on
			// a house that has enough armor to fight (>=20), force-
			// convert to PUSH_BUILDING. Breaks the hoarding-forever
			// loop the model falls into when it hits its "default
			// ARMY_BUILD" fallback.
			if (fresh.Strategy == AISTRAT_ARMY_BUILD || fresh.Strategy == AISTRAT_GROW) {
				g_passive_streak[hid]++;
				int armor_hid = (int)target->CurUnits
				              - (int)target->LLM_UCount(UNIT_HARVESTER)
				              - (int)target->LLM_UCount(UNIT_MCV);
				if (g_passive_streak[hid] >= 3 && armor_hid >= 20) {
					Log("AUTO_AGGRO house=%d armor=%d streak=%d — forcing PUSH_BUILDING",
						hid, armor_hid, g_passive_streak[hid]);
					fresh.Strategy   = AISTRAT_PUSH_BUILDING;
					fresh.AttackNow  = true;
					fresh.Pursuit    = AIPURSUIT_FULL;
					g_passive_streak[hid] = 0;
				}
			} else {
				g_passive_streak[hid] = 0;
			}

			EnterCriticalSection(&g_cs);
			g_advice[hid] = fresh;
			g_advice_fresh[hid] = true;
			LeaveCriticalSection(&g_cs);

			Log("ADVICE house=%d strategy=%s reason=%s target=%d target_unit=%d attack_now=%d pursuit=%s",
				hid, Strategy_Name(fresh.Strategy), Reason_Name(fresh.Reason),
				(int)fresh.TargetPriority, (int)fresh.TargetUnitType,
				(int)fresh.AttackNow, Pursuit_Name(fresh.Pursuit));

			// JSONL: append this decision to the parsed record.
			if (jp < (int)sizeof(jline_parsed) - 256) {
				jp += _snprintf(jline_parsed + jp, sizeof(jline_parsed) - jp,
					"%s{\"house\":%d,\"strategy\":\"%s\",\"reason\":\"%s\","
					"\"target\":\"%s\",\"target_unit\":\"%s\",\"attack_now\":%s}",
					jfirst ? "" : ",", hid,
					Strategy_Name(fresh.Strategy), Reason_Name(fresh.Reason),
					fresh.TargetPriority != STRUCT_NONE ? Name_Of_Struct(fresh.TargetPriority) : "",
					fresh.TargetUnitType != UNIT_NONE ? Name_Of_Unit(fresh.TargetUnitType) : "",
					fresh.AttackNow ? "true" : "false");
				jfirst = false;
			}
			parsed_count++;
		}

		// FALLBACK PARSER: if the strict house_<id> pass found nothing,
		// the model is probably emitting generic keys like "output",
		// "output_2", "ai_1", etc. (observed 100% of a 70-minute game
		// getting dropped this way). Scan the inner JSON for ANY
		// top-level object that contains a "strategy" field.
		//
		// SINGLE-OBJECT BROADCAST: if we find exactly ONE object, apply
		// that advice to ALL active AI houses. Better than 6/7 houses
		// running blind. (Observed in a 134-min game: model emitted
		// one {"output":{...}} per cycle and only h13 was getting
		// advice because of positional mapping.)
		if (parsed_count == 0 && inner != NULL) {
			// Build ordered list of valid AI house IDs.
			int valid_ids[HOUSE_COUNT]; int n_valid = 0;
			for (int hid2 = 0; hid2 < HOUSE_COUNT; hid2++) {
				HouseClass * t = HouseClass::As_Pointer((HousesType)hid2);
				if (t == NULL || !t->IsActive || t->IsHuman) continue;
				if (t->CurBuildings == 0 && t->CurUnits == 0 && t->CurInfantry == 0) continue;
				HousesType slot = t->Class->House;
				if (slot == HOUSE_NEUTRAL || slot == HOUSE_JP ||
				    slot == HOUSE_GOOD    || slot == HOUSE_BAD) continue;
				valid_ids[n_valid++] = hid2;
			}

			// First pass: count "strategy" objects in the response.
			int strategy_count = 0;
			{
				char const * q = inner;
				while (q != NULL) {
					char const * s = strstr(q, "\"strategy\"");
					if (s == NULL) break;
					strategy_count++;
					q = s + 10;
				}
			}

			// Scan for top-level objects by finding "strategy" occurrences.
			char const * p = inner;
			int assigned = 0;
			while (p != NULL && assigned < n_valid) {
				char const * s = strstr(p, "\"strategy\"");
				if (s == NULL) break;
				// Walk back to the containing '{'.
				char const * open = s;
				int depth = 0;
				while (open > inner) {
					if (*open == '}') depth++;
					else if (*open == '{') {
						if (depth == 0) break;
						depth--;
					}
					open--;
				}
				if (*open != '{') { p = s + 10; continue; }

				// Walk forward to the matching '}'.
				char const * close = open;
				int d2 = 0;
				while (*close != 0) {
					if (*close == '{') d2++;
					else if (*close == '}') {
						d2--;
						if (d2 == 0) break;
					}
					close++;
				}
				if (*close != '}') break;

				int blen = (int)(close - open) + 1;
				if (blen >= 1024) blen = 1023;
				char block[1024];
				memcpy(block, open, blen);
				block[blen] = 0;

				LLMAdvice fresh;
				Parse_Inner_Advice(block, fresh);

				// Determine which houses this advice covers. If the model
				// emitted ONE object, broadcast to every active AI house.
				// Otherwise, map positionally to the Nth house.
				int start_h = assigned;
				int end_h = (strategy_count == 1) ? n_valid : (assigned + 1);

				for (int hi = start_h; hi < end_h; hi++) {
					int target_hid = valid_ids[hi];

					// Per-house copy so auto-aggro can modify without cross-contaminating.
					LLMAdvice per_house = fresh;

					// AUTO-AGGRO (now also in fallback path). Moved here
					// because 100% of cycles go through fallback.
					HouseClass * target = HouseClass::As_Pointer((HousesType)target_hid);
					if (target != NULL) {
						if (per_house.Strategy == AISTRAT_ARMY_BUILD || per_house.Strategy == AISTRAT_GROW) {
							g_passive_streak[target_hid]++;
							int armor_hid = (int)target->CurUnits
							              - (int)target->LLM_UCount(UNIT_HARVESTER)
							              - (int)target->LLM_UCount(UNIT_MCV);
							if (g_passive_streak[target_hid] >= 3 && armor_hid >= 20) {
								Log("AUTO_AGGRO (fallback) house=%d armor=%d streak=%d — forcing PUSH_BUILDING",
									target_hid, armor_hid, g_passive_streak[target_hid]);
								per_house.Strategy   = AISTRAT_PUSH_BUILDING;
								per_house.AttackNow  = true;
								per_house.Pursuit    = AIPURSUIT_FULL;
								g_passive_streak[target_hid] = 0;
							}
						} else {
							g_passive_streak[target_hid] = 0;
						}
					}

					EnterCriticalSection(&g_cs);
					g_advice[target_hid] = per_house;
					g_advice_fresh[target_hid] = true;
					LeaveCriticalSection(&g_cs);

					Log("ADVICE (fallback%s) house=%d strategy=%s reason=%s pursuit=%s",
						(strategy_count == 1) ? "/broadcast" : "",
						target_hid, Strategy_Name(per_house.Strategy),
						Reason_Name(per_house.Reason), Pursuit_Name(per_house.Pursuit));
				}

				// JSONL: log the first assigned house's advice.
				int log_hid = valid_ids[assigned];
				LLMAdvice const & log_adv = g_advice[log_hid];
				if (jp < (int)sizeof(jline_parsed) - 256) {
					jp += _snprintf(jline_parsed + jp, sizeof(jline_parsed) - jp,
						"%s{\"house\":%d,\"strategy\":\"%s\",\"reason\":\"%s\","
						"\"target\":\"%s\",\"target_unit\":\"%s\",\"attack_now\":%s,\"fallback\":true,\"broadcast\":%s}",
						jfirst ? "" : ",", log_hid,
						Strategy_Name(log_adv.Strategy), Reason_Name(log_adv.Reason),
						log_adv.TargetPriority != STRUCT_NONE ? Name_Of_Struct(log_adv.TargetPriority) : "",
						log_adv.TargetUnitType != UNIT_NONE ? Name_Of_Unit(log_adv.TargetUnitType) : "",
						log_adv.AttackNow ? "true" : "false",
						(strategy_count == 1) ? "true" : "false");
					jfirst = false;
				}

				// If we broadcast, we consumed all houses in one pass — stop.
				if (strategy_count == 1) {
					assigned = n_valid;
					parsed_count = n_valid;
					break;
				}
				assigned++;
				parsed_count++;
				p = close + 1;
			}
			if (assigned > 0) {
				Log("FALLBACK_PARSE mapped %d generic objects to house ids", assigned);
			}
		}
		// Close out the JSONL parsed record and write it.
		if (jp < (int)sizeof(jline_parsed) - 4) {
			_snprintf(jline_parsed + jp, sizeof(jline_parsed) - jp, "]}");
			Log_JSONL(jline_parsed);
		}

		// Hallucinated-ID detector: scan inner JSON for any `"house_N"`
		// keys and flag those that didn't resolve to a real playing AI
		// house in the loop above. Shows up in the log as HALLUCINATED so
		// we can see whether the ID-reminder in Build_Ollama_Body is
		// working or the model is still echoing example ids.
		{
			char const * scan = inner;
			while (scan != NULL) {
				char const * k = strstr(scan, "\"house_");
				if (k == NULL) break;
				int hallu_id = atoi(k + 7);
				HouseClass * target = (hallu_id >= 0 && hallu_id < HOUSE_COUNT)
					? HouseClass::As_Pointer((HousesType)hallu_id) : NULL;
				bool valid = target != NULL && target->IsActive && !target->IsHuman &&
					(target->CurBuildings > 0 || target->CurUnits > 0 || target->CurInfantry > 0);
				HousesType slot = target ? target->Class->House : HOUSE_NONE;
				if (slot == HOUSE_NEUTRAL || slot == HOUSE_JP ||
				    slot == HOUSE_GOOD    || slot == HOUSE_BAD) valid = false;
				if (!valid) {
					Log("HALLUCINATED house_%d (not in current AI set)", hallu_id);
				}
				scan = k + 7;
			}
		}

		if (parsed_count == 0) {
			Log("WARN no house_* keys found in response. inner=%.4000s", inner);
		} else {
			Log("  parsed %d house block(s). inner=\n%s", parsed_count, inner);
		}
	}
	Log("worker thread exiting");
	return 0;
}

} // namespace

// ---- Public API ------------------------------------------------------------

// Write a compact JSON stats file for the live web dashboard. Called
// every ~60 frames (~4s) from HouseClass::AI on house 0's tick. File is
// overwritten atomically (write to .tmp, rename) so the browser never
// reads a half-written file.
void LLMAdvisor_Compute_Power_Grid(void) { Compute_Power_Grid(); }
int  LLMAdvisor_Power_By_Quadrant(int cell, int house_id, int out_dir[4]) {
	return Power_By_Quadrant((CELL)cell, house_id, out_dir);
}

// Scan the grid for the sector with the best "fight score".
// Scoring philosophy: a fight needs TWO sides. A sector with one house's
// 20,000 power (e.g. USSR Mammoth hoard) is NOT interesting to watch —
// it's an idle army. We want to see CONFLICT.
//
// Formula:
//   1 house present:   score = min(total, 2000)   heavily capped
//   2+ houses present: score = weaker_side_power * houses_present^2
// Weaker-side bonus means a balanced fight (equal forces) scores higher
// than a lopsided one. houses_present^2 rewards 3-way+ battle royales.
int LLMAdvisor_Get_Hottest_Fight_Cell(int * out_score) {
	int best_score = 0;
	int best_gx = -1, best_gy = -1;
	for (int gy = 0; gy < PGRID_ROWS; gy++) {
		for (int gx = 0; gx < PGRID_COLS; gx++) {
			int total = 0;
			int houses_present = 0;
			int weaker_side = 0x7fffffff;  // min across houses_present entries
			for (int hid = 0; hid < HOUSE_COUNT; hid++) {
				int p = g_power_grid[gy][gx].power[hid];
				if (p > 0) {
					total += p;
					houses_present++;
					if (p < weaker_side) weaker_side = p;
				}
			}
			if (total <= 0) continue;

			int score;
			if (houses_present == 1) {
				// Cap: a lone army can show up as a backup filler scene
				// but can never dominate the camera when a real fight exists.
				score = (total < 2000) ? total : 2000;
			} else {
				// Real fight. Weight by weaker side (balanced > lopsided)
				// and by participant count (3-ways > 2-ways).
				score = weaker_side * houses_present * houses_present;
			}

			if (score > best_score) {
				best_score = score;
				best_gx = gx;
				best_gy = gy;
			}
		}
	}
	if (out_score != NULL) *out_score = best_score;
	if (best_gx < 0) return 0;

	// Refine: instead of centering on the sector's geographic midpoint
	// (which may be off-center from the actual fight), scan units/buildings
	// inside the sector and center on the most interesting one. Priority:
	//   1) unit actively firing on a target (TarCom set) with highest power
	//   2) highest-power unit in the sector
	//   3) fall back to sector midpoint
	int sx_min = g_pgrid_origin_x + best_gx * g_pgrid_cell_w;
	int sy_min = g_pgrid_origin_y + best_gy * g_pgrid_cell_h;
	int sx_max = sx_min + g_pgrid_cell_w;
	int sy_max = sy_min + g_pgrid_cell_h;

	COORDINATE best_combat_coord = 0; int best_combat_power = -1;
	COORDINATE best_power_coord  = 0; int best_power_val   = -1;

	for (int ui = 0; ui < Units.Count(); ui++) {
		UnitClass * u = Units.Ptr(ui);
		if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
		CELL c = Coord_Cell(u->Coord);
		int cx = Cell_X(c), cy = Cell_Y(c);
		if (cx < sx_min || cx >= sx_max || cy < sy_min || cy >= sy_max) continue;
		int pw = (int)u->Class->MaxStrength;
		if (u->Class->PrimaryWeapon != NULL) pw += u->Class->PrimaryWeapon->Attack * 3;
		if (u->TarCom != TARGET_NONE) {
			// Actively firing — prioritize these.
			if (pw > best_combat_power) {
				best_combat_power = pw;
				best_combat_coord = u->Coord;
			}
		}
		if (pw > best_power_val) {
			best_power_val  = pw;
			best_power_coord = u->Coord;
		}
	}
	// Infantry can be the hottest thing in a sector (Tanya, V2 crews, etc.)
	for (int ii = 0; ii < Infantry.Count(); ii++) {
		InfantryClass * inf = Infantry.Ptr(ii);
		if (inf == NULL || inf->IsInLimbo || inf->Strength <= 0) continue;
		CELL c = Coord_Cell(inf->Coord);
		int cx = Cell_X(c), cy = Cell_Y(c);
		if (cx < sx_min || cx >= sx_max || cy < sy_min || cy >= sy_max) continue;
		int pw = (int)inf->Class->MaxStrength;
		if (inf->Class->PrimaryWeapon != NULL) pw += inf->Class->PrimaryWeapon->Attack * 3;
		if (inf->TarCom != TARGET_NONE && pw > best_combat_power) {
			best_combat_power = pw;
			best_combat_coord = inf->Coord;
		}
	}

	COORDINATE focus_coord = 0;
	if (best_combat_coord != 0) {
		focus_coord = best_combat_coord;
	} else if (best_power_coord != 0) {
		focus_coord = best_power_coord;
	} else {
		int mid_x = sx_min + g_pgrid_cell_w / 2;
		int mid_y = sy_min + g_pgrid_cell_h / 2;
		focus_coord = Cell_Coord(XY_Cell(mid_x, mid_y));
	}
	return (int)Coord_Cell(focus_coord);
}

void LLMAdvisor_Write_Web_Stats(void) {
	static char buf[8192];
	int n = 0;
	n += _snprintf(buf + n, sizeof(buf) - n,
		"{\"frame\":%lu,\"game_minutes\":%.1f,\"houses\":[",
		(unsigned long)Frame, (float)Frame / 900.0f);

	bool first = true;
	for (int i = 0; i < Houses.Count() && n < (int)sizeof(buf) - 512; i++) {
		HouseClass * h = Houses.Ptr(i);
		if (h == NULL || !h->IsActive) continue;
		HousesType slot = h->Class->House;
		if (slot == HOUSE_NEUTRAL || slot == HOUSE_JP ||
		    slot == HOUSE_GOOD    || slot == HOUSE_BAD) continue;
		if (h->CurBuildings == 0 && h->CurUnits == 0 && h->CurInfantry == 0 && !h->IsDefeated) continue;

		int armor = (int)h->CurUnits - (int)h->LLM_UCount(UNIT_HARVESTER) - (int)h->LLM_UCount(UNIT_MCV);
		if (armor < 0) armor = 0;

		// Get current LLM strategy for this house.
		LLMAdvice adv = LLMAdvisor_Snapshot_Advice(h->ID);
		char const * strat = Strategy_Name(adv.Strategy);
		char const * pursuit = Pursuit_Name(adv.Pursuit);

		// Compute military_power: HP + firepower×3 across all combat units + infantry.
		int mp_hp = 0, mp_fp = 0;
		for (int ui = 0; ui < Units.Count(); ui++) {
			UnitClass * u = Units.Ptr(ui);
			if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
			if ((HouseClass *)u->House != h) continue;
			UnitType ut = *u;
			if (ut == UNIT_HARVESTER || ut == UNIT_MCV) continue;
			mp_hp += (int)u->Class->MaxStrength;
			if (u->Class->PrimaryWeapon != NULL) mp_fp += u->Class->PrimaryWeapon->Attack;
		}
		for (int ii = 0; ii < Infantry.Count(); ii++) {
			InfantryClass * inf = Infantry.Ptr(ii);
			if (inf == NULL || inf->IsInLimbo || inf->Strength <= 0) continue;
			if ((HouseClass *)inf->House != h) continue;
			mp_hp += (int)inf->Class->MaxStrength;
			if (inf->Class->PrimaryWeapon != NULL) mp_fp += inf->Class->PrimaryWeapon->Attack;
		}
		int military_power = mp_hp + mp_fp * 3;

		n += _snprintf(buf + n, sizeof(buf) - n,
			"%s{\"id\":%d,\"name\":\"%s\",\"color\":\"%s\","
			"\"alive\":%s,\"is_human\":%d,"
			"\"credits\":%ld,\"armor\":%d,\"infantry\":%d,"
			"\"buildings\":%d,\"harvesters\":%d,"
			"\"power\":%d,\"drain\":%d,"
			"\"strategy\":\"%s\",\"pursuit\":\"%s\","
			"\"cy\":%d,\"wf\":%d,\"ref\":%d,\"defenses\":%d,"
			"\"military_power\":%d}",
			first ? "" : ",",
			(int)h->ID, House_Label(h), Color_Name(h->RemapColor),
			h->IsDefeated ? "false" : "true",
			h->IsHuman ? 1 : 0,
			(long)h->Credits, armor, (int)h->CurInfantry,
			(int)h->CurBuildings, (int)h->LLM_UCount(UNIT_HARVESTER),
			(int)h->LLM_Power(), (int)h->LLM_Drain(),
			strat, pursuit,
			(int)h->LLM_BCount(STRUCT_CONST),
			(int)h->LLM_BCount(STRUCT_WEAP),
			(int)h->LLM_BCount(STRUCT_REFINERY),
			(int)(h->LLM_BCount(STRUCT_PILLBOX) + h->LLM_BCount(STRUCT_CAMOPILLBOX) +
			      h->LLM_BCount(STRUCT_TURRET) + h->LLM_BCount(STRUCT_FLAME_TURRET) +
			      h->LLM_BCount(STRUCT_TESLA) + h->LLM_BCount(STRUCT_SAM) +
			      h->LLM_BCount(STRUCT_AAGUN)),
			military_power);
		first = false;
	}
	n += _snprintf(buf + n, sizeof(buf) - n, "]}");
	buf[sizeof(buf) - 1] = 0;

	FILE * fp = fopen("game_stats.json.tmp", "w");
	if (fp != NULL) {
		fputs(buf, fp);
		fclose(fp);
		remove("game_stats.json");
		rename("game_stats.json.tmp", "game_stats.json");
	}
}

void LLMAdvisor_Init(void) {
	if (g_initialized) return;

	InitializeCriticalSection(&g_cs);
	InitializeCriticalSection(&g_log_cs);
	g_log_cs_inited = true;

	// Timestamped per-game JSONL decisions log. Format:
	// ra_decisions_YYYYMMDD_HHMMSS.jsonl
	{
		SYSTEMTIME st;
		GetLocalTime(&st);
		_snprintf(g_jsonl_path, sizeof(g_jsonl_path),
			"ra_decisions_%04d%02d%02d_%02d%02d%02d.jsonl",
			st.wYear, st.wMonth, st.wDay,
			st.wHour, st.wMinute, st.wSecond);
		g_jsonl_path[sizeof(g_jsonl_path) - 1] = 0;
		g_jsonl_inited = true;
	}
	for (int i = 0; i < HOUSE_COUNT; i++) {
		g_advice[i].Strategy = AISTRAT_NONE;
		g_advice[i].Reason = AIREASON_NONE;
		g_advice[i].Pursuit = AIPURSUIT_DEFAULT;
		g_advice[i].BuildNext = UNIT_NONE;
		g_advice[i].BuildStruct = STRUCT_NONE;
		g_advice[i].AttackNow = false;
		g_advice[i].TargetPriority = STRUCT_NONE;
		g_advice[i].TargetUnitType = UNIT_NONE;
		g_advice[i].CancelBuilding = false;
		g_advice[i].CancelUnit = false;
		g_advice[i].ReceivedTickMs = 0;
		g_advice_fresh[i] = false;
		g_prev_credits[i] = 0;
		g_prev_credits_valid[i] = false;
	}

	g_wake_event = CreateEvent(NULL, FALSE, FALSE, NULL);

	g_hSession = WinHttpOpen(L"RA-AI-Advisor/1.0",
		WINHTTP_ACCESS_TYPE_NO_PROXY, WINHTTP_NO_PROXY_NAME,
		WINHTTP_NO_PROXY_BYPASS, 0);
	if (g_hSession != NULL) {
		// Generous timeouts — Ollama can take a few seconds for first
		// inference if the model just got loaded into VRAM.
		// qwen2.5:14b-instruct cold-loads ~9GB. 90s is a forgiving cap.
		DWORD resolveTO = 5000, connectTO = 5000, sendTO = 90000, receiveTO = 90000;
		WinHttpSetTimeouts(g_hSession, resolveTO, connectTO, sendTO, receiveTO);
		g_hConnect = WinHttpConnect(g_hSession, OLLAMA_HOST_W, OLLAMA_PORT, 0);
	}

	DWORD tid = 0;
	g_worker = CreateThread(NULL, 0, Worker_Proc, NULL, 0, &tid);

	g_initialized = true;
	Log("init complete (session=%p connect=%p worker=%p)",
		g_hSession, g_hConnect, g_worker);
}

void LLMAdvisor_Tick(HouseClass * ai_house) {
	// Snapshot now covers ALL AI houses in one request (commander view).
	// Any AI house can trigger the publish; we fire it at most once per
	// PUBLISH_INTERVAL_MS regardless of which house got us here. The
	// HouseClass* parameter is kept for ABI compatibility / future
	// per-house gating, but the snapshot itself enumerates everyone.
	(void)ai_house;
	if (!g_initialized) return;

	DWORD now = GetTickCount();
	if (g_last_publish_tick != 0 && (now - g_last_publish_tick) < PUBLISH_INTERVAL_MS) return;

	// Pause detection: if Frame hasn't advanced since our last publish even
	// though the wall-clock interval elapsed, the game is paused/in a menu.
	// Skip without touching g_last_publish_tick so the next unpaused Tick
	// fires immediately instead of waiting another full interval.
	unsigned long cur_frame = (unsigned long)Frame;
	if (g_last_publish_tick != 0 && cur_frame == g_frame_at_last_publish) return;

	// Lazy-build the cost reference on first publish — TypeClass arrays are
	// fully populated by the time any AI house ticks.
	Build_Cost_Reference();

	// Build the multi-house snapshot on the game thread (game state reads).
	static char snapshot[24576];  // 24KB — grown from 8KB as snapshot gained power_grid, enemy_exposure, stuck, can_build lists
	if (!Build_Snapshot_JSON(snapshot, sizeof(snapshot))) {
		// No AI houses in play yet (e.g. mid-loading); just push the
		// timer forward to avoid spamming this branch.
		g_last_publish_tick = now;
		return;
	}

	EnterCriticalSection(&g_cs);
	if (!g_request_pending) {  // worker still chewing on the previous one? skip.
		strncpy((char *)g_request_json, snapshot, sizeof(g_request_json));
		g_request_json[sizeof(g_request_json) - 1] = 0;
		g_request_pending = true;
		g_last_publish_tick = now;
		g_frame_at_last_publish = cur_frame;
		SetEvent(g_wake_event);

		// JSONL: full snapshot with type tag + frame, as one line.
		// Buffer: 32KB to accommodate power grid + enemy_exposure + stuck
		// arrays + can_build lists at 7+ houses. Was 10KB — silently
		// truncated as the snapshot grew, causing 90% of lines to be
		// dropped by the parser (invalid JSON).
		{
			static char jline[32768];
			int jn = _snprintf(jline, sizeof(jline),
				"{\"type\":\"snapshot\",\"frame\":%lu,\"data\":%s}",
				(unsigned long)Frame, snapshot);
			jline[sizeof(jline) - 1] = 0;
			if (jn < 0 || jn >= (int)sizeof(jline)) {
				Log("WARN snapshot JSONL truncated at %d/%d bytes", jn, (int)sizeof(jline));
			} else {
				Log_JSONL(jline);
			}
		}

		// Stamp current credits per house so the NEXT snapshot reports
		// `credits_prev` and `credits_delta` for each AI house. We snap
		// every active house (human + AI) so trends work for "humans" too.
		for (int i = 0; i < Houses.Count(); i++) {
			HouseClass * h = Houses.Ptr(i);
			if (h == NULL || !h->IsActive) continue;
			if (h->ID < 0 || h->ID >= HOUSE_COUNT) continue;
			g_prev_credits[h->ID] = (long)h->Credits;
			g_prev_credits_valid[h->ID] = true;
		}
	}
	LeaveCriticalSection(&g_cs);
}

bool LLMAdvisor_Drain_Notification(char * out, int outsize) {
	if (!g_initialized || out == NULL || outsize <= 0) return false;
	out[0] = 0;

	// Find next house with a fresh advice flag set, drain it.
	LLMAdvice copy;
	int hid = -1;
	EnterCriticalSection(&g_cs);
	for (int i = 0; i < HOUSE_COUNT; i++) {
		if (g_advice_fresh[i]) {
			copy = g_advice[i];
			g_advice_fresh[i] = false;
			hid = i;
			break;
		}
	}
	LeaveCriticalSection(&g_cs);
	if (hid < 0) return false;

	// Look up the house's country + color for the banner.
	char const * label = "?";
	char const * color = "?";
	HouseClass * h = HouseClass::As_Pointer((HousesType)hid);
	if (h != NULL) {
		label = House_Label(h);
		color = Color_Name(h->RemapColor);
	}

	int n = _snprintf(out, outsize, "LLM[%s/%s]: %s",
		label, color, Strategy_Name(copy.Strategy));
	if (copy.TargetUnitType != UNIT_NONE) {
		char const * nm = Name_Of_Unit(copy.TargetUnitType);
		if (nm != NULL) n += _snprintf(out + n, outsize - n, " -> %s", nm);
	} else if (copy.TargetPriority != STRUCT_NONE) {
		char const * nm = Name_Of_Struct(copy.TargetPriority);
		if (nm != NULL) n += _snprintf(out + n, outsize - n, " -> %s", nm);
	}
	if (copy.Reason != AIREASON_NONE) {
		n += _snprintf(out + n, outsize - n, " (%s)", Reason_Name(copy.Reason));
	}
	out[outsize - 1] = 0;
	return true;
}

// Public wrapper around the internal Log(). Lets HouseClass write
// per-house state snapshots into the same log file with consistent
// timestamp + thread-safe locking.
void LLMAdvisor_Log(char const * fmt, ...) {
	if (fmt == NULL) return;
	char buf[2048];
	va_list args;
	va_start(args, fmt);
	_vsnprintf(buf, sizeof(buf), fmt, args);
	va_end(args);
	buf[sizeof(buf) - 1] = 0;
	Log("%s", buf);
}

LLMAdvice LLMAdvisor_Snapshot_Advice(int house_id) {
	LLMAdvice copy;
	copy.BuildNext = UNIT_NONE;
	copy.BuildStruct = STRUCT_NONE;
	copy.AttackNow = false;
	copy.TargetPriority = STRUCT_NONE;
	copy.ReceivedTickMs = 0;

	if (!g_initialized || house_id < 0 || house_id >= HOUSE_COUNT) return copy;

	EnterCriticalSection(&g_cs);
	copy = g_advice[house_id];
	LeaveCriticalSection(&g_cs);
	return copy;
}

void LLMAdvisor_Force_Push(int house_id) {
	if (!g_initialized || house_id < 0 || house_id >= HOUSE_COUNT) return;
	EnterCriticalSection(&g_cs);
	g_advice[house_id].Strategy       = AISTRAT_PUSH_BUILDING;
	g_advice[house_id].AttackNow      = true;
	g_advice[house_id].Pursuit        = AIPURSUIT_FULL;
	g_advice[house_id].ReceivedTickMs = GetTickCount();
	g_passive_streak[house_id]        = 0;
	LeaveCriticalSection(&g_cs);
}

void LLMAdvisor_Clear_Stuck_Actions(int house_id) {
	if (!g_initialized || house_id < 0 || house_id >= HOUSE_COUNT) return;
	EnterCriticalSection(&g_cs);
	g_advice[house_id].StuckActionCount = 0;
	LeaveCriticalSection(&g_cs);
}

AIPursuit LLMAdvisor_Get_Pursuit(int house_id) {
	if (!g_initialized || house_id < 0 || house_id >= HOUSE_COUNT) {
		return AIPURSUIT_LOCAL;
	}
	EnterCriticalSection(&g_cs);
	AIPursuit p = g_advice[house_id].Pursuit;
	LeaveCriticalSection(&g_cs);
	// Safe default for any house the LLM hasn't advised yet: LOCAL.
	// Stops the "armor chases retreating enemies across the map"
	// emergent behavior without requiring an LLM round-trip first.
	if (p == AIPURSUIT_DEFAULT) return AIPURSUIT_LOCAL;
	return p;
}
