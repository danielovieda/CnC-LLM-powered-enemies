#include "function.h"
#include "aiboost.h"
#include "ini.h"
#include "rawfile.h"
#include <stdio.h>

AIBoostSettings AIBoost = {
	/* AIMaxChronotanks            */ 2,
	/* AIHarvesterHuntMadness      */ 0,
	/* AISuperWeaponFirePercent    */ 25,
	/* AIBoostIQLevel              */ 1,
	/* AIDynamicBoostIQMin         */ -2,
	/* AIDynamicBoostIQMax         */ 2,
	/* AIDynamicBoostEnabled       */ 1,
	/* AIForcedStrategyMode        */ -1,
	/* AIHumanGroundWarTankTrigger */ 8,
	/* HarvesterLoadBalancing      */ 1,
	/* HarvesterQueueJumping       */ 1,
	/* HarvyThrashWeight           */ 64,
	/* HarvyCommunalismWeight      */ 128,
	/* HarvyQueueJumpCutoff        */ 256,
	/* HarvesterMemoryPercent      */ 50,
	/* NavQueueBailoutEnabled      */ 1,
	/* AIOnlyMode                  */ 1,  // default ON for hands-off data collection
	/* GameSpeedMultiplier         */ 2,  // 2x speed in spectator mode
};

/*
**	Write a human-readable stamp file next to the binary showing whether
**	the INI was found and what values got applied. Lets the user confirm
**	at a glance that their edits are taking effect.
*/
static void AIBoost_Write_Stamp(bool ini_found)
{
	FILE * fp = fopen("AIBOOST_LOADED.txt", "w");
	if (fp == NULL) return;
	fprintf(fp, "AIBOOST init at game start: INI %s\n", ini_found ? "FOUND -- values below override defaults" : "NOT FOUND -- defaults in use");
	fprintf(fp, "--------------------------------------------------------\n");
	fprintf(fp, "AIMaxChronotanks             = %d\n", AIBoost.AIMaxChronotanks);
	fprintf(fp, "AIHarvesterHuntMadness       = %d\n", AIBoost.AIHarvesterHuntMadness);
	fprintf(fp, "AISuperWeaponFirePercent     = %d\n", AIBoost.AISuperWeaponFirePercent);
	fprintf(fp, "AIBoostIQLevel               = %d\n", AIBoost.AIBoostIQLevel);
	fprintf(fp, "AIDynamicBoostIQMin          = %d\n", AIBoost.AIDynamicBoostIQMin);
	fprintf(fp, "AIDynamicBoostIQMax          = %d\n", AIBoost.AIDynamicBoostIQMax);
	fprintf(fp, "AIDynamicBoostEnabled        = %d\n", AIBoost.AIDynamicBoostEnabled);
	fprintf(fp, "AIForcedStrategyMode         = %d\n", AIBoost.AIForcedStrategyMode);
	fprintf(fp, "AIHumanGroundWarTankTrigger  = %d\n", AIBoost.AIHumanGroundWarTankTrigger);
	fprintf(fp, "HarvesterLoadBalancing       = %d\n", AIBoost.HarvesterLoadBalancing);
	fprintf(fp, "HarvesterQueueJumping        = %d\n", AIBoost.HarvesterQueueJumping);
	fprintf(fp, "HarvyThrashWeight            = %d\n", AIBoost.HarvyThrashWeight);
	fprintf(fp, "HarvyCommunalismWeight       = %d\n", AIBoost.HarvyCommunalismWeight);
	fprintf(fp, "HarvyQueueJumpCutoff         = %d\n", AIBoost.HarvyQueueJumpCutoff);
	fprintf(fp, "HarvesterMemoryPercent       = %d\n", AIBoost.HarvesterMemoryPercent);
	fprintf(fp, "NavQueueBailoutEnabled       = %d\n", AIBoost.NavQueueBailoutEnabled);
	fprintf(fp, "AIOnlyMode                   = %d\n", AIBoost.AIOnlyMode);
	fprintf(fp, "GameSpeedMultiplier          = %d\n", AIBoost.GameSpeedMultiplier);
	fclose(fp);
}

/*
**	Load optional AIBOOST.INI overrides from disk (next to the binary).
**	Uses RawFileClass so we read the real filesystem, not the game's MIX
**	VFS. If absent or empty, hardcoded defaults above are used unchanged.
*/
void AIBoost_Init(void)
{
	RawFileClass file("AIBOOST.INI");
	bool ini_found = false;

	if (file.Is_Available()) {
		INIClass ini;
		if (ini.Load(file)) {
			ini_found = true;
			static char const * const SECTION = "AIBoost";
			AIBoost.AIMaxChronotanks        = ini.Get_Int(SECTION, "AIMaxChronotanks",         AIBoost.AIMaxChronotanks);
			AIBoost.AIHarvesterHuntMadness  = ini.Get_Int(SECTION, "AIHarvesterHuntMadness",   AIBoost.AIHarvesterHuntMadness);
			AIBoost.AISuperWeaponFirePercent= ini.Get_Int(SECTION, "AISuperWeaponFirePercent", AIBoost.AISuperWeaponFirePercent);
			AIBoost.AIBoostIQLevel          = ini.Get_Int(SECTION, "AIBoostIQLevel",           AIBoost.AIBoostIQLevel);
			AIBoost.AIDynamicBoostIQMin     = ini.Get_Int(SECTION, "AIDynamicBoostIQMin",      AIBoost.AIDynamicBoostIQMin);
			AIBoost.AIDynamicBoostIQMax     = ini.Get_Int(SECTION, "AIDynamicBoostIQMax",      AIBoost.AIDynamicBoostIQMax);
			AIBoost.AIDynamicBoostEnabled   = ini.Get_Int(SECTION, "AIDynamicBoostEnabled",    AIBoost.AIDynamicBoostEnabled);
			AIBoost.AIForcedStrategyMode    = ini.Get_Int(SECTION, "AIForcedStrategyMode",     AIBoost.AIForcedStrategyMode);
			AIBoost.AIHumanGroundWarTankTrigger = ini.Get_Int(SECTION, "AIHumanGroundWarTankTrigger", AIBoost.AIHumanGroundWarTankTrigger);
			AIBoost.HarvesterLoadBalancing  = ini.Get_Int(SECTION, "HarvesterLoadBalancing",    AIBoost.HarvesterLoadBalancing);
			AIBoost.HarvesterQueueJumping   = ini.Get_Int(SECTION, "HarvesterQueueJumping",     AIBoost.HarvesterQueueJumping);
			AIBoost.HarvyThrashWeight       = ini.Get_Int(SECTION, "HarvyThrashWeight",         AIBoost.HarvyThrashWeight);
			AIBoost.HarvyCommunalismWeight  = ini.Get_Int(SECTION, "HarvyCommunalismWeight",    AIBoost.HarvyCommunalismWeight);
			AIBoost.HarvyQueueJumpCutoff    = ini.Get_Int(SECTION, "HarvyQueueJumpCutoff",      AIBoost.HarvyQueueJumpCutoff);
			AIBoost.HarvesterMemoryPercent  = ini.Get_Int(SECTION, "HarvesterMemoryPercent",    AIBoost.HarvesterMemoryPercent);
			AIBoost.NavQueueBailoutEnabled  = ini.Get_Int(SECTION, "NavQueueBailoutEnabled",    AIBoost.NavQueueBailoutEnabled);
			AIBoost.AIOnlyMode              = ini.Get_Int(SECTION, "AIOnlyMode",               AIBoost.AIOnlyMode);
			AIBoost.GameSpeedMultiplier     = ini.Get_Int(SECTION, "GameSpeedMultiplier",      AIBoost.GameSpeedMultiplier);
		}
	}

	AIBoost_Write_Stamp(ini_found);
}
