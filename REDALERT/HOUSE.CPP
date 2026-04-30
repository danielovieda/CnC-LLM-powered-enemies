//
// Copyright 2020 Electronic Arts Inc.
//
// TiberianDawn.DLL and RedAlert.dll and corresponding source code is free 
// software: you can redistribute it and/or modify it under the terms of 
// the GNU General Public License as published by the Free Software Foundation, 
// either version 3 of the License, or (at your option) any later version.

// TiberianDawn.DLL and RedAlert.dll and corresponding source code is distributed 
// in the hope that it will be useful, but with permitted additional restrictions 
// under Section 7 of the GPL. See the GNU General Public License in LICENSE.TXT 
// distributed with this program. You should have received a copy of the 
// GNU General Public License along with permitted additional restrictions 
// with this program. If not, see https://github.com/electronicarts/CnC_Remastered_Collection

/* $Header: /counterstrike/HOUSE.CPP 4     3/13/97 7:11p Steve_tall $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : HOUSE.CPP                                                    *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : May 21, 1994                                                 *
 *                                                                                             *
 *                  Last Update : November 4, 1996 [JLB]                                       *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   HouseClass::AI -- Process house logic.                                                    *
 *   HouseClass::AI_Aircraft -- Determines what aircraft to build next.                        *
 *   HouseClass::AI_Attack -- Handles offensive attack logic.                                  *
 *   HouseClass::AI_Base_Defense -- Handles maintaining a strong base defense.                 *
 *   HouseClass::AI_Building -- Determines what building to build.                             *
 *   HouseClass::AI_Fire_Sale -- Check for and perform a fire sale.                            *
 *   HouseClass::AI_Infantry -- Determines the infantry unit to build.                         *
 *   HouseClass::AI_Money_Check -- Handles money production logic.                             *
 *   HouseClass::AI_Power_Check -- Handle the power situation.                                 *
 *   HouseClass::AI_Unit -- Determines what unit to build next.                                *
 *   HouseClass::Abandon_Production -- Abandons production of item type specified.             *
 *   HouseClass::Active_Add -- Add an object to active duty for this house.                    *
 *   HouseClass::Active_Remove -- Remove this object from active duty for this house.          *
 *   HouseClass::Adjust_Capacity -- Adjusts the house Tiberium storage capacity.               *
 *   HouseClass::Adjust_Drain -- Adjust the power drain value of the house.                    *
 *   HouseClass::Adjust_Power -- Adjust the power value of the house.                          *
 *   HouseClass::Adjust_Threat -- Adjust threat for the region specified.                      *
 *   HouseClass::As_Pointer -- Converts a house number into a house object pointer.            *
 *   HouseClass::Assign_Handicap -- Assigns the specified handicap rating to the house.        *
 *   HouseClass::Attacked -- Lets player know if base is under attack.                         *
 *   HouseClass::Available_Money -- Fetches the total credit worth of the house.               *
 *   HouseClass::Begin_Production -- Starts production of the specified object type.           *
 *   HouseClass::Blowup_All -- blows up everything                                             *
 *   HouseClass::Can_Build -- General purpose build legality checker.                          *
 *   HouseClass::Clobber_All -- removes all objects for this house                             *
 *   HouseClass::Computer_Paranoid -- Cause the computer players to becom paranoid.            *
 *   HouseClass::Debug_Dump -- Dumps the house status data to the mono screen.                 *
 *   HouseClass::Detach -- Removes specified object from house tracking systems.               *
 *   HouseClass::Do_All_To_Hunt -- Send all units to hunt.                                     *
 *   HouseClass::Does_Enemy_Building_Exist -- Checks for enemy building of specified type.     *
 *   HouseClass::Expert_AI -- Handles expert AI processing.                                    *
 *   HouseClass::Factory_Count -- Fetches the number of factories for specified type.          *
 *   HouseClass::Factory_Counter -- Fetches a pointer to the factory counter value.            *
 *   HouseClass::Fetch_Factory -- Finds the factory associated with the object type specified. *
 *   HouseClass::Find_Build_Location -- Finds a suitable building location.                    *
 *   HouseClass::Find_Building -- Finds a building of specified type.                          *
 *   HouseClass::Find_Cell_In_Zone -- Finds a legal placement cell within the zone.            *
 *   HouseClass::Find_Juicy_Target -- Finds a suitable field target.                           *
 *   HouseClass::Fire_Sale -- Cause all buildings to be sold.                                  *
 *   HouseClass::Flag_Attach -- Attach flag to specified cell (or thereabouts).                *
 *   HouseClass::Flag_Attach -- Attaches the house flag the specified unit.                    *
 *   HouseClass::Flag_Remove -- Removes the flag from the specified target.                    *
 *   HouseClass::Flag_To_Die -- Flags the house to blow up soon.                               *
 *   HouseClass::Flag_To_Lose -- Flags the house to die soon.                                  *
 *   HouseClass::Flag_To_Win -- Flags the house to win soon.                                   *
 *   HouseClass::Get_Quantity -- Fetches the total number of aircraft of the specified type.   *
 *   HouseClass::Get_Quantity -- Gets the quantity of the building type specified.             *
 *   HouseClass::Harvested -- Adds Tiberium to the harvest storage.                            *
 *   HouseClass::HouseClass -- Constructor for a house object.                                 *
 *   HouseClass::Init -- init's in preparation for new scenario                                *
 *   HouseClass::Init_Data -- Initializes the multiplayer color data.                          *
 *   HouseClass::Is_Allowed_To_Ally -- Determines if this house is allied to make allies.      *
 *   HouseClass::Is_Ally -- Checks to see if the object is an ally.                            *
 *   HouseClass::Is_Ally -- Determines if the specified house is an ally.                      *
 *   HouseClass::Is_Hack_Prevented -- Is production of the specified type and id prohibted?    *
 *   HouseClass::Is_No_YakMig -- Determines if no more yaks or migs should be allowed.         *
 *   HouseClass::MPlayer_Defeated -- multiplayer; house is defeated                            *
 *   HouseClass::Make_Ally -- Make the specified house an ally.                                *
 *   HouseClass::Make_Enemy -- Make an enemy of the house specified.                           *
 *   HouseClass::Manual_Place -- Inform display system of building placement mode.             *
 *   HouseClass::One_Time -- Handles one time initialization of the house array.               *
 *   HouseClass::Place_Object -- Places the object (building) at location specified.           *
 *   HouseClass::Place_Special_Blast -- Place a special blast effect at location specified.    *
 *   HouseClass::Power_Fraction -- Fetches the current power output rating.                    *
 *   HouseClass::Production_Begun -- Records that production has begun.                        *
 *   HouseClass::Read_INI -- Reads house specific data from INI.                               *
 *   HouseClass::Recalc_Attributes -- Recalcs all houses existence bits.                       *
 *   HouseClass::Recalc_Center -- Recalculates the center point of the base.                   *
 *   HouseClass::Refund_Money -- Refunds money to back to the house.                           *
 *   HouseClass::Remap_Table -- Fetches the remap table for this house object.                 *
 *   HouseClass::Sell_Wall -- Tries to sell the wall at the specified location.                *
 *   HouseClass::Set_Factory -- Assign specified factory to house tracking.                    *
 *   HouseClass::Silo_Redraw_Check -- Flags silos to be redrawn if necessary.                  *
 *   HouseClass::Special_Weapon_AI -- Fires special weapon.                                    *
 *   HouseClass::Spend_Money -- Removes money from the house.                                  *
 *   HouseClass::Suggest_New_Building -- Examines the situation and suggests a building.       *
 *   HouseClass::Suggest_New_Object -- Determine what would the next buildable object be.      *
 *   HouseClass::Suggested_New_Team -- Determine what team should be created.                  *
 *   HouseClass::Super_Weapon_Handler -- Handles the super weapon charge and discharge logic.  *
 *   HouseClass::Suspend_Production -- Temporarily puts production on hold.                    *
 *   HouseClass::Tally_Score -- Fills in the score system for this round                       *
 *   HouseClass::Tiberium_Fraction -- Calculates the tiberium fraction of capacity.            *
 *   HouseClass::Tracking_Add -- Informs house of new inventory item.                          *
 *   HouseClass::Tracking_Remove -- Remove object from house tracking system.                  *
 *   HouseClass::Where_To_Go -- Determines where the object should go and wait.                *
 *   HouseClass::Which_Zone -- Determines what zone a coordinate lies in.                      *
 *   HouseClass::Which_Zone -- Determines which base zone the specified cell lies in.          *
 *   HouseClass::Which_Zone -- Determines which base zone the specified object lies in.        *
 *   HouseClass::Write_INI -- Writes the house data to the INI database.                       *
 *   HouseClass::Zone_Cell -- Finds the cell closest to the center of the zone.                *
 *   HouseClass::delete -- Deallocator function for a house object.                            *
 *   HouseClass::new -- Allocator for a house class.                                           *
 *   HouseClass::operator HousesType -- Conversion to HousesType operator.                     *
 *   HouseClass::~HouseClass -- Default destructor for a house object.                         *
 *   HouseStaticClass::HouseStaticClass -- Default constructor for house static class.         *
 *   HouseClass::AI_Raise_Power -- Try to raise power levels by selling off buildings.         *
 *   HouseClass::AI_Raise_Money -- Raise emergency cash by selling buildings.                  *
 *   HouseClass::Random_Cell_In_Zone -- Find a (technically) legal cell in the zone specified. *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include	"function.h"
#include	"aiboost.h"
#include	"llmadvisor.h"
#include	"vortex.h"

//#include "WolDebug.h"

/*
** New sidebar for GlyphX multiplayer. ST - 8/7/2019 10:10AM
*/
#include "SidebarGlyphx.h"

TFixedIHeapClass<HouseClass::BuildChoiceClass> HouseClass::BuildChoice;

int TFixedIHeapClass<HouseClass::BuildChoiceClass>::Save(Pipe &) const
{
	return(true);
}

int TFixedIHeapClass<HouseClass::BuildChoiceClass>::Load(Straw &)
{
	return(0);
}

void TFixedIHeapClass<HouseClass::BuildChoiceClass>::Code_Pointers(void)
{
}

void TFixedIHeapClass<HouseClass::BuildChoiceClass>::Decode_Pointers(void)
{
}

extern bool RedrawOptionsMenu;

/***********************************************************************************************
 * HouseClass::operator HousesType -- Conversion to HousesType operator.                       *
 *                                                                                             *
 *    This operator will automatically convert from a houses class object into the HousesType  *
 *    enumerated value.                                                                        *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the object's HousesType value.                                        *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/23/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
HouseClass::operator HousesType(void) const
{
	assert(Houses.ID(this) == ID);

	return(Class->House);
}


/***********************************************************************************************
 * HouseClass::Tiberium_Fraction -- Calculates the tiberium fraction of capacity.              *
 *                                                                                             *
 *    This will calculate the current tiberium (gold) load as a ratio of the maximum storage   *
 *    capacity.                                                                                *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns the current tiberium storage situation as a ratio of load over capacity.   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/31/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
fixed HouseClass::Tiberium_Fraction(void) const
{
	if (Tiberium == 0) {
		return(0);
	}
	return(fixed(Tiberium, Capacity));
}


/***********************************************************************************************
 * HouseClass::As_Pointer -- Converts a house number into a house object pointer.              *
 *                                                                                             *
 *    Use this routine to convert a house number into the house pointer that it represents.    *
 *    A simple index into the Houses template array is not sufficient, since the array order   *
 *    is arbitrary. An actual scan through the house object is required in order to find the   *
 *    house object desired.                                                                    *
 *                                                                                             *
 * INPUT:   house -- The house type number to look up.                                         *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the house object that the house number represents.       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/23/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
HouseClass * HouseClass::As_Pointer(HousesType house)
{
	if (house != HOUSE_NONE) {
		for (int index = 0; index < Houses.Count(); index++) {
			if (Houses.Ptr(index)->Class->House == house) {
				return(Houses.Ptr(index));
			}
		}
	}
	return(0);
}


/***********************************************************************************************
 * HouseClass::One_Time -- Handles one time initialization of the house array.                 *
 *                                                                                             *
 *    This basically calls the constructor for each of the houses in the game. All other       *
 *    data specific to the house is initialized when the scenario is loaded.                   *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Only call this ONCE at the beginning of the game.                               *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/09/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::One_Time(void)
{
	BuildChoice.Set_Heap(STRUCT_COUNT);
}


/***********************************************************************************************
 * HouseClass::Assign_Handicap -- Assigns the specified handicap rating to the house.          *
 *                                                                                             *
 *    The handicap rating will affect combat, movement, and production for the house. It can   *
 *    either make it more or less difficult for the house (controlled by the handicap value).  *
 *                                                                                             *
 * INPUT:   handicap -- The handicap value to assign to this house. The default value for      *
 *                      a house is DIFF_NORMAL.                                                *
 *                                                                                             *
 * OUTPUT:  Returns with the old handicap value.                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/09/1996 JLB : Created.                                                                 *
 *   10/22/1996 JLB : Uses act like value for multiplay only.                                  *
 *=============================================================================================*/
DiffType HouseClass::Assign_Handicap(DiffType handicap)
{
	DiffType old = Difficulty;
	Difficulty = handicap;

	if (Session.Type != GAME_NORMAL) {
		HouseTypeClass const * hptr = &HouseTypeClass::As_Reference(ActLike);
		FirepowerBias = hptr->FirepowerBias * Rule.Diff[handicap].FirepowerBias;
		GroundspeedBias = hptr->GroundspeedBias * Rule.Diff[handicap].GroundspeedBias * Rule.GameSpeedBias;
		AirspeedBias = hptr->AirspeedBias * Rule.Diff[handicap].AirspeedBias * Rule.GameSpeedBias;
		ArmorBias = hptr->ArmorBias * Rule.Diff[handicap].ArmorBias;
		ROFBias = hptr->ROFBias * Rule.Diff[handicap].ROFBias;
		CostBias = hptr->CostBias * Rule.Diff[handicap].CostBias;
		RepairDelay = Rule.Diff[handicap].RepairDelay;
		BuildDelay = Rule.Diff[handicap].BuildDelay;
		BuildSpeedBias = hptr->BuildSpeedBias * Rule.Diff[handicap].BuildSpeedBias * Rule.GameSpeedBias;
	} else {
		FirepowerBias = Rule.Diff[handicap].FirepowerBias;
		GroundspeedBias = Rule.Diff[handicap].GroundspeedBias * Rule.GameSpeedBias;
		AirspeedBias = Rule.Diff[handicap].AirspeedBias * Rule.GameSpeedBias;
		ArmorBias = Rule.Diff[handicap].ArmorBias;
		ROFBias = Rule.Diff[handicap].ROFBias;
		CostBias = Rule.Diff[handicap].CostBias;
		RepairDelay = Rule.Diff[handicap].RepairDelay;
		BuildDelay = Rule.Diff[handicap].BuildDelay;
		BuildSpeedBias = Rule.Diff[handicap].BuildSpeedBias * Rule.GameSpeedBias;
	}

	return(old);
}



#ifdef CHEAT_KEYS

void HouseClass::Print_Zone_Stats(int x, int y, ZoneType zone, MonoClass * mono) const
{
	mono->Set_Cursor(x, y);
	mono->Printf("A:%-5d I:%-5d V:%-5d", ZoneInfo[zone].AirDefense, ZoneInfo[zone].InfantryDefense, ZoneInfo[zone].ArmorDefense);
}


/***********************************************************************************************
 * HouseClass::Debug_Dump -- Dumps the house status data to the mono screen.                   *
 *                                                                                             *
 *    This utility function will output the current status of the house class to the mono      *
 *    screen. Through this information bugs may be fixed or detected.                          *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Debug_Dump(MonoClass * mono) const
{
	mono->Set_Cursor(0, 0);
	mono->Print(Text_String(TXT_DEBUG_HOUSE));

	mono->Set_Cursor(1, 1);mono->Printf("[%d]%14.14s", Class->House, Name());
	mono->Set_Cursor(20, 1);mono->Printf("[%d]%13.13s", ActLike, HouseTypeClass::As_Reference(ActLike).Name());
	mono->Set_Cursor(39, 1);mono->Printf("%2d", Control.TechLevel);
	mono->Set_Cursor(45, 1);mono->Printf("%2d", Difficulty);
	mono->Set_Cursor(52, 1);mono->Printf("%2d", State);
	mono->Set_Cursor(58, 1);mono->Printf("%2d", Blockage);
	mono->Set_Cursor(65, 1);mono->Printf("%2d", IQ);
	mono->Set_Cursor(72, 1);mono->Printf("%5d", (long)RepairTimer);

	mono->Set_Cursor(1, 3);mono->Printf("%08X", AScan);
	mono->Set_Cursor(10, 3);mono->Printf("%8.8s", (BuildAircraft == AIRCRAFT_NONE) ? " " : AircraftTypeClass::As_Reference(BuildAircraft).Graphic_Name());
	mono->Set_Cursor(21, 3);mono->Printf("%3d", CurAircraft);
	mono->Set_Cursor(27, 3);mono->Printf("%8d", Credits);
	mono->Set_Cursor(37, 3);mono->Printf("%5d", Power);
	mono->Set_Cursor(45, 3);mono->Printf("%04X", RadarSpied);
	mono->Set_Cursor(52, 3);mono->Printf("%5d", PointTotal);
	mono->Set_Cursor(62, 3);mono->Printf("%5d", (long)TeamTime);
	mono->Set_Cursor(71, 3);mono->Printf("%5d", (long)AlertTime);

	mono->Set_Cursor(1, 5);mono->Printf("%08X", BScan);
	mono->Set_Cursor(10, 5);mono->Printf("%8.8s", (BuildStructure == STRUCT_NONE) ? " " : BuildingTypeClass::As_Reference(BuildStructure).Graphic_Name());
	mono->Set_Cursor(21, 5);mono->Printf("%3d", CurBuildings);
	mono->Set_Cursor(27, 5);mono->Printf("%8d", Tiberium);
	mono->Set_Cursor(37, 5);mono->Printf("%5d", Drain);
	mono->Set_Cursor(44, 5);mono->Printf("%16.16s", QuarryName[PreferredTarget]);
	mono->Set_Cursor(62, 5);mono->Printf("%5d", (long)TriggerTime);
	mono->Set_Cursor(71, 5);mono->Printf("%5d", (long)BorrowedTime);

	mono->Set_Cursor(1, 7);mono->Printf("%08X", UScan);
	mono->Set_Cursor(10, 7);mono->Printf("%8.8s", (BuildUnit == UNIT_NONE) ? " " : UnitTypeClass::As_Reference(BuildUnit).Graphic_Name());
	mono->Set_Cursor(21, 7);mono->Printf("%3d", CurUnits);
	mono->Set_Cursor(27, 7);mono->Printf("%8d", Control.InitialCredits);
	mono->Set_Cursor(38, 7);mono->Printf("%5d", UnitsLost);
	mono->Set_Cursor(44, 7);mono->Printf("%08X", Allies);
	mono->Set_Cursor(71, 7);mono->Printf("%5d", (long)Attack);

	mono->Set_Cursor(1, 9);mono->Printf("%08X", IScan);
	mono->Set_Cursor(10, 9);mono->Printf("%8.8s", (BuildInfantry == INFANTRY_NONE) ? " " : InfantryTypeClass::As_Reference(BuildInfantry).Graphic_Name());
	mono->Set_Cursor(21, 9);mono->Printf("%3d", CurInfantry);
	mono->Set_Cursor(27, 9);mono->Printf("%8d", Capacity);
	mono->Set_Cursor(38, 9);mono->Printf("%5d", BuildingsLost);
	mono->Set_Cursor(45, 9);mono->Printf("%4d", Radius / CELL_LEPTON_W);
	mono->Set_Cursor(71, 9);mono->Printf("%5d", (long)AITimer);

	mono->Set_Cursor(1, 11);mono->Printf("%08X", VScan);
	mono->Set_Cursor(10, 11);mono->Printf("%8.8s", (BuildVessel == VESSEL_NONE) ? " " : VesselTypeClass::As_Reference(BuildVessel).Graphic_Name());
	mono->Set_Cursor(21, 11);mono->Printf("%3d", CurVessels);
	mono->Set_Cursor(54, 11);mono->Printf("%04X", Coord_Cell(Center));
	mono->Set_Cursor(71, 11);mono->Printf("%5d", (long)DamageTime);


	for (int index = 0; index < ARRAY_SIZE(Scen.GlobalFlags); index++) {
		mono->Set_Cursor(1+index, 15);
		if (Scen.GlobalFlags[index] != 0) {
			mono->Print("1");
		} else {
			mono->Print("0");
		}
		if (index >= 24) break;
	}
	if (Enemy != HOUSE_NONE) {
		char const * name = "";
		name = HouseClass::As_Pointer(Enemy)->Name();
		mono->Set_Cursor(53, 15);mono->Printf("[%d]%21.21s", Enemy, HouseTypeClass::As_Reference(Enemy).Name());
	}

	Print_Zone_Stats(27, 11, ZONE_NORTH, mono);
	Print_Zone_Stats(27, 13, ZONE_CORE, mono);
	Print_Zone_Stats(27, 15, ZONE_SOUTH, mono);
	Print_Zone_Stats(1, 13, ZONE_WEST, mono);
	Print_Zone_Stats(53, 13, ZONE_EAST, mono);

	mono->Fill_Attrib(1, 17, 12, 1, IsActive ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(1, 18, 12, 1, IsHuman ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(1, 19, 12, 1, IsPlayerControl ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(1, 20, 12, 1, IsAlerted ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(1, 21, 12, 1, IsDiscovered ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(1, 22, 12, 1, IsMaxedOut ? MonoClass::INVERSE : MonoClass::NORMAL);

	mono->Fill_Attrib(14, 17, 12, 1, IsDefeated ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(14, 18, 12, 1, IsToDie ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(14, 19, 12, 1, IsToWin ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(14, 20, 12, 1, IsToLose ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(14, 21, 12, 1, IsCivEvacuated ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(14, 22, 12, 1, IsRecalcNeeded ? MonoClass::INVERSE : MonoClass::NORMAL);

	mono->Fill_Attrib(27, 17, 12, 1, IsVisionary ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(27, 18, 12, 1, IsTiberiumShort ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(27, 19, 12, 1, IsSpied ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(27, 20, 12, 1, IsThieved ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(27, 21, 12, 1, IsGPSActive ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(27, 22, 12, 1, IsStarted ? MonoClass::INVERSE : MonoClass::NORMAL);

	mono->Fill_Attrib(40, 17, 12, 1, IsResigner ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(40, 18, 12, 1, IsGiverUpper ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(40, 19, 12, 1, IsBuiltSomething ? MonoClass::INVERSE : MonoClass::NORMAL);
	mono->Fill_Attrib(40, 20, 12, 1, IsBaseBuilding ? MonoClass::INVERSE : MonoClass::NORMAL);
}
#endif


/***********************************************************************************************
 * HouseClass::new -- Allocator for a house class.                                             *
 *                                                                                             *
 *    This is the allocator for a house class. Since there can be only                         *
 *    one of each type of house, this is allocator has restricted                              *
 *    functionality. Any attempt to allocate a house structure for a                           *
 *    house that already exists, just returns a pointer to the previously                      *
 *    allocated house.                                                                         *
 *                                                                                             *
 * INPUT:   house -- The house to allocate a class object for.                                 *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the allocated class object.                              *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/22/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void * HouseClass::operator new(size_t)
{
	void * ptr = Houses.Allocate();
	if (ptr) {
		((HouseClass *)ptr)->IsActive = true;
	}
	return(ptr);
}


/***********************************************************************************************
 * HouseClass::delete -- Deallocator function for a house object.                              *
 *                                                                                             *
 *    This function marks the house object as "deallocated". Such a                            *
 *    house object is available for reallocation later.                                        *
 *                                                                                             *
 * INPUT:   ptr   -- Pointer to the house object to deallocate.                                *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/22/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::operator delete(void * ptr)
{
	if (ptr) {
		((HouseClass *)ptr)->IsActive = false;
	}
	Houses.Free((HouseClass *)ptr);
}


/***********************************************************************************************
 * HouseClass::HouseClass -- Constructor for a house object.                                   *
 *                                                                                             *
 *    This function is the constructor and it marks the house object                           *
 *    as being allocated.                                                                      *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/22/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
#define 	VOX_NOT_READY	VOX_NONE
HouseClass::HouseClass(HousesType house) :
	RTTI(RTTI_HOUSE),
	ID(Houses.ID(this)),
	Class(HouseTypes.Ptr(house)),
	Difficulty(Scen.CDifficulty),
	FirepowerBias(1),
	GroundspeedBias(1),
	AirspeedBias(1),
	ArmorBias(1),
	ROFBias(1),
	CostBias(1),
	BuildSpeedBias(1),
	RepairDelay(0),
	BuildDelay(0),
	ActLike(Class->House),
	IsHuman(false),
	WasHuman(false),
	IsPlayerControl(false),
	IsStarted(false),
	IsAlerted(false),
	IsBaseBuilding(false),
	IsAIBoostedCredits(false),
	IsSurrendered(false),
	AIUnitWheelStep(0),
	AISecretAgentPhase(0),
	AISecretAgentLastFrame(0),
	AINextCreditGiftFrame(0),
	AIWaveCountInCycle(0),
	IsDiscovered(false),
	IsMaxedOut(false),
	IsDefeated(false),
	IsToDie(false),
	IsToLose(false),
	IsToWin(false),
	IsCivEvacuated(false),
	IsRecalcNeeded(true),
	IsVisionary(false),
	IsTiberiumShort(false),
	IsSpied(false),
	IsThieved(false),
	IsGPSActive(false),
	IsBuiltSomething(false),
	IsResigner(false),
	IsGiverUpper(false),
	IsParanoid(false),
	IsToLook(true),
	IsQueuedMovementToggle(false),
	DidRepair(false),
	IQ(Control.IQ),
	State(STATE_BUILDUP),
	JustBuiltStructure(STRUCT_NONE),
	JustBuiltInfantry(INFANTRY_NONE),
	JustBuiltUnit(UNIT_NONE),
	JustBuiltAircraft(AIRCRAFT_NONE),
	JustBuiltVessel(VESSEL_NONE),
	Blockage(0),
	RepairTimer(0),
	AlertTime(0),
	BorrowedTime(0),
	BScan(0),
	ActiveBScan(0),
	OldBScan(0),
	UScan(0),
	ActiveUScan(0),
	OldUScan(0),
	IScan(0),
	ActiveIScan(0),
	OldIScan(0),
	AScan(0),
	ActiveAScan(0),
	OldAScan(0),
	VScan(0),
	ActiveVScan(0),
	OldVScan(0),
	CreditsSpent(0),
	HarvestedCredits(0),
	StolenBuildingsCredits(0),
	CurUnits(0),
	CurBuildings(0),
	CurInfantry(0),
	CurVessels(0),
	CurAircraft(0),
	Tiberium(0),
	Credits(0),
	Capacity(0),
	AircraftTotals(NULL),
	InfantryTotals(NULL),
	UnitTotals(NULL),
	BuildingTotals(NULL),
	VesselTotals(NULL),
	DestroyedAircraft(NULL),
	DestroyedInfantry(NULL),
	DestroyedUnits(NULL),
	DestroyedBuildings(NULL),
	DestroyedVessels(NULL),
	CapturedBuildings(NULL),
	TotalCrates(NULL),
	AircraftFactories(0),
	InfantryFactories(0),
	UnitFactories(0),
	BuildingFactories(0),
	VesselFactories(0),
	Power(0),
	Drain(0),
	AircraftFactory(-1),
	InfantryFactory(-1),
	UnitFactory(-1),
	BuildingFactory(-1),
	VesselFactory(-1),
	Radar(RADAR_NONE),
	FlagLocation(TARGET_NONE),
	FlagHome(0),
	UnitsLost(0),
	BuildingsLost(0),
	WhoLastHurtMe(house),
	StartLocationOverride(-1),
	Center(0),
	Radius(0),
	LATime(0),
	LAType(RTTI_NONE),
	LAZone(ZONE_NONE),
	LAEnemy(HOUSE_NONE),
	ToCapture(TARGET_NONE),
	RadarSpied(0),
	PointTotal(0),
	PreferredTarget(QUARRY_ANYTHING),
	ScreenShakeTime(0),
	Attack(0),
	PrepStuckFrame(0),
	Enemy(HOUSE_NONE),
	// ZoneAttackPressure intentionally not in init list (POD array);
	// zeroed below in body.
	// Start "selected" counters at 1 so the very first BuildingClass::AI()
	// tick already matches the first factory of each type and enables
	// production before AI_Unit has had a chance to run and advance the
	// counter. Without this, brand-new AI houses sit idle for a moment.
	AICurrentSelectedWeap(1),
	AICurrentSelectedBarrack(1),
	AICurrentSelectedTent(1),
	AICurrentSelectedSubPen(1),
	AICurrentSelectedShipYard(1),
	AICurrentSelectedConstYard(1),
	AICurrentNrOfWEAPs(1),
	AICurrentNrOfBarracks(1),
	AICurrentNrOfTents(1),
	AICurrentNrOfSubPens(1),
	AICurrentNrOfShipYards(1),
	AICurrentNrOfConstYards(1),
	DoAntiHarvesterRun(false),
	AIBoostStrategyMode(AI_STRATEGY_DYNAMIC),
	AIBoostStrategyChosen(false),
	FFAgame(false),
	AIDetectedNavalWar(false),
	AIDetectedHumanGroundWar(false),
	CountFriendlyHouses(0),
	CountEnemyHouses(0),
	DynamicIQBoost(0),
	TotalIQBoost(0),
	AITimer(0),
	UnitToTeleport(0),
	BuildStructure(STRUCT_NONE),
	BuildUnit(UNIT_NONE),
	BuildInfantry(INFANTRY_NONE),
	BuildAircraft(AIRCRAFT_NONE),
	BuildVessel(VESSEL_NONE),
	NukeDest(0),
	Allies(0),
	DamageTime(TICKS_PER_MINUTE * Rule.DamageDelay),
	TeamTime(TICKS_PER_MINUTE * Rule.TeamDelay),
	TriggerTime(0),
	SpeakAttackDelay(1),
	SpeakPowerDelay(1),
	SpeakMoneyDelay(1),
	SpeakMaxedDelay(1),
	RemapColor(Class->RemapColor),
	DebugUnlockBuildables(false)
{
	for (int z = 0; z < ZONE_COUNT; z++) ZoneAttackPressure[z] = 0;

	/*
	**	Explicit in-place construction of the super weapons is
	**	required here because the default constructor for super
	**	weapons must serve as a no-initialization constructor (save/load reasons).
	*/
	new (&SuperWeapon[SPC_NUCLEAR_BOMB]) SuperClass(TICKS_PER_MINUTE * Rule.NukeTime, true, VOX_ABOMB_PREPPING, VOX_ABOMB_READY, VOX_NOT_READY, VOX_INSUFFICIENT_POWER);
	new (&SuperWeapon[SPC_SONAR_PULSE]) SuperClass(TICKS_PER_MINUTE * Rule.SonarTime, false, VOX_NONE, VOX_SONAR_AVAILABLE, VOX_NOT_READY, VOX_NOT_READY);
	new (&SuperWeapon[SPC_CHRONOSPHERE]) SuperClass(TICKS_PER_MINUTE * Rule.ChronoTime, true, VOX_CHRONO_CHARGING, VOX_CHRONO_READY, VOX_NOT_READY, VOX_INSUFFICIENT_POWER);
	new (&SuperWeapon[SPC_PARA_BOMB]) SuperClass(TICKS_PER_MINUTE * Rule.ParaBombTime, false, VOX_NONE, VOX_NONE, VOX_NOT_READY, VOX_NOT_READY);
	new (&SuperWeapon[SPC_PARA_INFANTRY]) SuperClass(TICKS_PER_MINUTE * Rule.ParaInfantryTime, false, VOX_NONE, VOX_NONE, VOX_NOT_READY, VOX_NOT_READY);
	new (&SuperWeapon[SPC_SPY_MISSION]) SuperClass(TICKS_PER_MINUTE * Rule.SpyTime, false, VOX_NONE, VOX_SPY_PLANE, VOX_NOT_READY, VOX_NOT_READY);
	new (&SuperWeapon[SPC_IRON_CURTAIN]) SuperClass(TICKS_PER_MINUTE * Rule.IronCurtainTime, true, VOX_IRON_CHARGING, VOX_IRON_READY, VOX_NOT_READY, VOX_INSUFFICIENT_POWER);
	new (&SuperWeapon[SPC_GPS]) SuperClass(TICKS_PER_MINUTE * Rule.GPSTime, true, VOX_NONE, VOX_NONE, VOX_NOT_READY, VOX_INSUFFICIENT_POWER);

	memset(UnitsKilled, '\0', sizeof(UnitsKilled));
	memset(BuildingsKilled, '\0', sizeof(BuildingsKilled));
	memset(BQuantity, '\0', sizeof(BQuantity));
	memset(UQuantity, '\0', sizeof(UQuantity));
	memset(IQuantity, '\0', sizeof(IQuantity));
	memset(AQuantity, '\0', sizeof(AQuantity));
	memset(VQuantity, '\0', sizeof(VQuantity));
	strcpy(IniName, Text_String(TXT_COMPUTER));	// Default computer name.
	HouseTriggers[house].Clear();
	memset((void *)&Regions[0], 0x00, sizeof(Regions));
	Make_Ally(house);
	Assign_Handicap(Scen.CDifficulty);

	/*
	**	Set the time of the first AI attack.
	*/
	Attack = Rule.AttackDelay * Random_Pick(TICKS_PER_MINUTE/2, TICKS_PER_MINUTE*2);

	Init_Unit_Trackers();
}


/***********************************************************************************************
 * HouseClass::~HouseClass -- House class destructor                                           *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 * INPUT:    Nothing                                                                           *
 *                                                                                             *
 * OUTPUT:   Nothing                                                                           *
 *                                                                                             *
 * WARNINGS: None                                                                              *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *    8/6/96 4:48PM ST : Created                                                               *
 *=============================================================================================*/
HouseClass::~HouseClass (void)
{
	Class = 0;

	Free_Unit_Trackers();
}


/***********************************************************************************************
 * HouseStaticClass::HouseStaticClass -- Default constructor for house static class.           *
 *                                                                                             *
 *    This is the default constructor that initializes all the values to their default         *
 *    settings.                                                                                *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/31/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
HouseStaticClass::HouseStaticClass(void) :
	IQ(0),
	TechLevel(1),
	Allies(0),
	MaxUnit(Rule.UnitMax/6),
	MaxBuilding(Rule.BuildingMax/6),
	MaxInfantry(Rule.InfantryMax/6),
	MaxVessel(Rule.VesselMax/6),
	MaxAircraft(Rule.UnitMax/6),
	InitialCredits(0),
	Edge(SOURCE_NORTH)
{
}


/***********************************************************************************************
 * HouseClass::Can_Build -- General purpose build legality checker.                            *
 *                                                                                             *
 *    This routine is called when it needs to be determined if the specified object type can   *
 *    be built by this house. Production and sidebar maintenance use this routine heavily.     *
 *                                                                                             *
 * INPUT:   type  -- Pointer to the type of object that legality is to be checked for.         *
 *                                                                                             *
 *          house -- This is the house to check for legality against. Note that this might     *
 *                   not be 'this' house since the check could be from a captured factory.     *
 *                   Captured factories build what the original owner of them could build.     *
 *                                                                                             *
 * OUTPUT:  Can the specified object be built?                                                 *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/04/1995 JLB : Created.                                                                 *
 *   08/12/1995 JLB : Updated for GDI building sandbag walls in #9.                            *
 *   10/23/1996 JLB : Hack to allow Tanya to both sides in multiplay.                          *
 *   11/04/1996 JLB : Computer uses prerequisite record.                                       *
 *=============================================================================================*/
bool HouseClass::Can_Build(ObjectTypeClass const * type, HousesType house) const
{
	assert(Houses.ID(this) == ID);
	assert(type != NULL);

	/*
	**	An object with a prohibited tech level availability will never be allowed, regardless
	**	of who requests it.
	*/
	if (((TechnoTypeClass const *)type)->Level == -1) return(false);

	/*
	** Hard quantity caps for special units: Tanya and Phase Transport
	** capped at 2 per house. Applies to both AI and human players.
	** Note: UQuantity / IQuantity for Aftermath units are stored under
	** wrapped indices (see Tracking_Add in HOUSE.CPP), so we count
	** directly by iterating the per-house lists.
	*/
	if (type->What_Am_I() == RTTI_INFANTRYTYPE) {
		InfantryType it = (InfantryType)((InfantryTypeClass const *)type)->Type;
		if (it == INFANTRY_TANYA) {
			int n = 0;
			for (int i = 0; i < Infantry.Count(); i++) {
				InfantryClass const * inf = Infantry.Ptr(i);
				if (inf != NULL && !inf->IsInLimbo && inf->Strength > 0 &&
				    (HouseClass const *)inf->House == this &&
				    *inf == INFANTRY_TANYA) n++;
			}
			if (n >= 2) return(false);
		}
	}
#ifdef FIXIT_PHASETRANSPORT
	if (type->What_Am_I() == RTTI_UNITTYPE) {
		UnitType ut = (UnitType)((UnitTypeClass const *)type)->Type;
		if (ut == UNIT_PHASE) {
			int n = 0;
			for (int i = 0; i < Units.Count(); i++) {
				UnitClass const * u = Units.Ptr(i);
				if (u != NULL && !u->IsInLimbo && u->Strength > 0 &&
				    (HouseClass const *)u->House == this &&
				    *u == UNIT_PHASE) n++;
			}
			if (n >= 2) return(false);
		}
	}
#endif

#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
	/*
	** If this is a CounterStrike II-only unit, and we're playing a multiplayer
	** game in 'downshifted' mode against CounterStrike or Red Alert, then
	** don't allow building this unit.
	*/
	if (!NewUnitsEnabled) {
		switch(type->What_Am_I()) {
			case RTTI_INFANTRYTYPE:
				if ( ((InfantryTypeClass *)type)->ID >= INFANTRY_RA_COUNT)
					return(false);
				break;
			case RTTI_UNITTYPE:
				if ( ((UnitTypeClass *)type)->ID >= UNIT_RA_COUNT)
					return(false);
				break;
			case RTTI_VESSELTYPE:
				if ( ((VesselTypeClass *)type)->ID >= VESSEL_RA_COUNT)
					return(false);
				break;
			default:
				break;
		}
	}
#endif

	/*
	**	The computer can always build everything.
	*/
	if (!IsHuman && Session.Type == GAME_NORMAL) return(true);

	/*
	**	Special hack to get certain objects to exist for both sides in the game.
	*/
	int own = type->Get_Ownable();

	/*
	**	Check to see if this owner can build the object type specified.
	*/
	if (((1L << house) & own) == 0) {
		return(false);
	}

	/*
	**	Perform some equivalency fixups for the building existence flags.
	*/
	long flags = ActiveBScan;

	/*
	**	The computer records prerequisite buildings because it can't relay on the
	**	sidebar to keep track of this information.
	*/
	if (!IsHuman) {
		flags = OldBScan;
	}

	int pre = ((TechnoTypeClass const *)type)->Prerequisite;

	/*
	**	Advanced power also serves as a prerequisite for normal power.
	*/
	if (flags & STRUCTF_ADVANCED_POWER) flags |= STRUCTF_POWER;

	/*
	**	Either tech center counts as a prerequisite.
	*/
	if (Session.Type != GAME_NORMAL) {
		if ((flags & (STRUCTF_SOVIET_TECH|STRUCTF_ADVANCED_TECH)) != 0) flags |= STRUCTF_SOVIET_TECH|STRUCTF_ADVANCED_TECH;
	}

	int level = Control.TechLevel;
#ifdef CHEAT_KEYS
	if (Debug_Cheat) {
		level = 98;
		pre = 0;
	}
#endif

	// ST - 8/23/2019 4:53PM
	if (DebugUnlockBuildables) {
		level = 98;
		pre = 0;
	}			

	/*
	**	See if the prerequisite requirements have been met.
	*/
	return((pre & flags) == pre && ((TechnoTypeClass const *)type)->Level <= (unsigned)level);
}


/***************************************************************************
 * HouseClass::Init -- init's in preparation for new scenario              *
 *                                                                         *
 * INPUT:                                                                  *
 *      none.                                                              *
 *                                                                         *
 * OUTPUT:                                                                 *
 *      none.                                                              *
 *                                                                         *
 * WARNINGS:                                                               *
 *      none.                                                              *
 *                                                                         *
 * HISTORY:                                                                *
 *   12/07/1994 BR : Created.                                              *
 *   12/17/1994 JLB : Resets tracker bits.                                 *
 *=========================================================================*/
void HouseClass::Init(void)
{
	Houses.Free_All();

	for (HousesType index = HOUSE_FIRST; index < HOUSE_COUNT; index++) {
		HouseTriggers[index].Clear();
	}
}

// Object selection list is switched with player context for GlyphX. ST - 8/7/2019 10:11AM
extern void Logic_Switch_Player_Context(HouseClass *house);
extern bool MPSuperWeaponDisable;

/***********************************************************************************************
 * HouseClass::AI -- Process house logic.                                                      *
 *                                                                                             *
 *    This handles the AI for the house object. It should be called once per house per game    *
 *    tick. It processes all house global tasks such as low power damage accumulation and      *
 *    house specific trigger events.                                                           *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/27/1994 JLB : Created.                                                                 *
 *   07/17/1995 JLB : Limits EVA speaking unless the player can do something.                  *
 *=============================================================================================*/
extern void Recalculate_Placement_Distances();


/***********************************************************************************************
 * HouseClass::Super_Unstick -- Scatter own units idle near production buildings.              *
 *                                                                                             *
 *    Periodic sweep for AI-controlled houses. If one of our units/infantry is sitting idle    *
 *    close to one of our production buildings (factory, airstrip, refinery, barracks, etc.), *
 *    force a Scatter so exit cells stay clear and new units can spawn/leave.                  *
 *=============================================================================================*/
void HouseClass::Super_Unstick(void)
{
	assert(Houses.ID(this) == ID);
	if (IsHuman) return;

	static StructType const _production[] = {
		STRUCT_WEAP, STRUCT_AIRSTRIP, STRUCT_REFINERY,
		STRUCT_HELIPAD, STRUCT_BARRACKS, STRUCT_TENT, STRUCT_KENNEL,
		STRUCT_REPAIR
	};

	/*
	**	Pass 1 -- factory-exit sweep. Any of our idle non-harvester units/
	**	infantry clustered close to a production building get scattered so
	**	exit cells stay clear. Harvesters are skipped here because legitimate
	**	refinery queuing looks the same as being stuck (Pass 3 handles them
	**	with a dedicated health check).  Refineries get a wider sweep zone
	**	since harvester approach paths are fragile and easily blocked.
	*/
	for (int bindex = 0; bindex < Buildings.Count(); bindex++) {
		BuildingClass * b = Buildings.Ptr(bindex);
		if (b == NULL || b->IsInLimbo || (HouseClass *)b->House != this || b->Strength <= 0) continue;

		StructType st = *b;
		bool is_production = false;
		for (int s = 0; s < ARRAY_SIZE(_production); s++) {
			if (_production[s] == st) { is_production = true; break; }
		}
		if (!is_production) continue;

		COORDINATE bcoord = b->Center_Coord();
		// 9-cell radius around refineries, 6 cells elsewhere.
		int const nudge_range = (st == STRUCT_REFINERY) ? (CELL_LEPTON_W * 9)
		                                                : (CELL_LEPTON_W * 6);

		for (int uindex = 0; uindex < Units.Count(); uindex++) {
			UnitClass * u = Units.Ptr(uindex);
			if (u == NULL || u->IsInLimbo || (HouseClass *)u->House != this || u->Strength <= 0) continue;
			if (*u == UNIT_HARVESTER) continue;           // Pass 3 owns harvester logic
			if (Target_Legal(u->NavCom) || Target_Legal(u->TarCom)) continue;
			if (u->Mission != MISSION_GUARD && u->Mission != MISSION_GUARD_AREA && u->Mission != MISSION_NONE) continue;
			if (Distance(u->Center_Coord(), bcoord) < nudge_range) {
				u->Scatter(0, true, true);
			}
		}

		for (int iindex = 0; iindex < Infantry.Count(); iindex++) {
			InfantryClass * i = Infantry.Ptr(iindex);
			if (i == NULL || i->IsInLimbo || (HouseClass *)i->House != this || i->Strength <= 0) continue;
			if (Target_Legal(i->NavCom) || Target_Legal(i->TarCom)) continue;
			if (i->Mission != MISSION_GUARD && i->Mission != MISSION_GUARD_AREA && i->Mission != MISSION_NONE) continue;
			if (Distance(i->Center_Coord(), bcoord) < nudge_range) {
				i->Scatter(0, true, true);
			}
		}
	}

	// Pass 3 (harvester watchdog) moved to Harvester_Watchdog() so it can
	// run for human-controlled houses too -- they have the same freeze
	// patterns when refineries get clogged.
	Harvester_Watchdog();

	/*
	**	Pass 2 -- base-interior geofence. Any idle armed unit/infantry that
	**	is in ZONE_CORE (inside the base) gets redirected to the perimeter
	**	via Where_To_Go so defenders ring the base instead of idling on top
	**	of structures. Unarmed units (harvesters, engineers, MCVs) are left
	**	alone since they have legitimate reasons to be inside the base.
	*/
	for (int uindex = 0; uindex < Units.Count(); uindex++) {
		UnitClass * u = Units.Ptr(uindex);
		if (u == NULL || u->IsInLimbo || (HouseClass *)u->House != this || u->Strength <= 0) continue;
		if (!u->Is_Weapon_Equipped()) continue;
		if (Target_Legal(u->NavCom) || Target_Legal(u->TarCom)) continue;
		if (u->Mission != MISSION_GUARD && u->Mission != MISSION_GUARD_AREA) continue;
		if (Which_Zone(u) != ZONE_CORE) continue;

		CELL dest = Where_To_Go(u);
		if (dest != 0) {
			u->ArchiveTarget = ::As_Target(dest);
			u->Assign_Mission(MISSION_GUARD_AREA);
			u->Assign_Destination(::As_Target(dest));
		}
	}

	for (int iindex = 0; iindex < Infantry.Count(); iindex++) {
		InfantryClass * i = Infantry.Ptr(iindex);
		if (i == NULL || i->IsInLimbo || (HouseClass *)i->House != this || i->Strength <= 0) continue;
		if (!i->Is_Weapon_Equipped()) continue;
		if (Target_Legal(i->NavCom) || Target_Legal(i->TarCom)) continue;
		if (i->Mission != MISSION_GUARD && i->Mission != MISSION_GUARD_AREA) continue;
		if (Which_Zone(i) != ZONE_CORE) continue;

		// Don't fight the squad protocol: if this infantry is already
		// grouped with at least 2 other friendly infantry nearby, leave
		// it alone -- the cluster is fine even if it happens to be in
		// ZONE_CORE.
		int friends = 0;
		for (int jj = 0; jj < Infantry.Count(); jj++) {
			if (jj == iindex) continue;
			InfantryClass const * f = Infantry.Ptr(jj);
			if (f == NULL || f->IsInLimbo || (HouseClass *)f->House != this || f->Strength <= 0) continue;
			if (::Distance(i->Center_Coord(), f->Center_Coord()) < CELL_LEPTON_W * 3) {
				if (++friends >= 2) break;
			}
		}
		if (friends >= 2) continue;

		CELL dest = Where_To_Go(i);
		if (dest != 0) {
			i->ArchiveTarget = ::As_Target(dest);
			i->Assign_Mission(MISSION_GUARD_AREA);
			i->Assign_Destination(::As_Target(dest));
		}
	}

	/*
	**	Pass 4a -- harvester right-of-way. Any idle non-harvester AI unit
	**	(or infantry) standing on an ore tile, or within 5 cells of an
	**	owned harvester, gets scattered. This clears the path between the
	**	ore field and the refinery so harvesters don't bump into idle
	**	tanks.
	*/
	{
		// Pre-collect harvester positions for cheap lookup.
		COORDINATE harv_coords[64];
		int harv_count = 0;
		for (int hi = 0; hi < Units.Count() && harv_count < 64; hi++) {
			UnitClass const * h = Units.Ptr(hi);
			if (h == NULL || h->IsInLimbo || (HouseClass *)h->House != this || h->Strength <= 0) continue;
			if (*h != UNIT_HARVESTER) continue;
			harv_coords[harv_count++] = h->Center_Coord();
		}

		int const ROW_RADIUS = CELL_LEPTON_W * 5;

		for (int ui = 0; ui < Units.Count(); ui++) {
			UnitClass * u = Units.Ptr(ui);
			if (u == NULL || u->IsInLimbo || (HouseClass *)u->House != this || u->Strength <= 0) continue;
			if (*u == UNIT_HARVESTER) continue;
			if (Target_Legal(u->NavCom) || Target_Legal(u->TarCom)) continue;
			if (u->Mission != MISSION_GUARD && u->Mission != MISSION_GUARD_AREA && u->Mission != MISSION_NONE) continue;

			COORDINATE uc = u->Center_Coord();
			CELL ucell = Coord_Cell(uc);
			bool needs_move = false;

			if (Map[ucell].Land_Type() == LAND_TIBERIUM) {
				needs_move = true;
			} else {
				for (int hi = 0; hi < harv_count; hi++) {
					if (::Distance(uc, harv_coords[hi]) < ROW_RADIUS) {
						needs_move = true;
						break;
					}
				}
			}

			if (needs_move) {
				u->Scatter(0, true, true);
			}
		}

		for (int ii = 0; ii < Infantry.Count(); ii++) {
			InfantryClass * i = Infantry.Ptr(ii);
			if (i == NULL || i->IsInLimbo || (HouseClass *)i->House != this || i->Strength <= 0) continue;
			if (Target_Legal(i->NavCom) || Target_Legal(i->TarCom)) continue;
			if (i->Mission != MISSION_GUARD && i->Mission != MISSION_GUARD_AREA && i->Mission != MISSION_NONE) continue;

			COORDINATE ic = i->Center_Coord();
			CELL icell = Coord_Cell(ic);
			bool needs_move = false;

			if (Map[icell].Land_Type() == LAND_TIBERIUM) {
				needs_move = true;
			} else {
				for (int hi = 0; hi < harv_count; hi++) {
					if (::Distance(ic, harv_coords[hi]) < ROW_RADIUS) {
						needs_move = true;
						break;
					}
				}
			}

			if (needs_move) {
				i->Scatter(0, true, true);
			}
		}
	}

	/*
	**	Pass 4 -- cluster jam breaker. When several idle AI units are packed
	**	into a tight cluster with nothing to do, they're almost certainly
	**	wedged against each other and the engine's pathfinder can't decide
	**	who moves first. Scatter every member simultaneously so they each
	**	pick a different adjacent free cell and disperse. Harvesters are
	**	skipped (Pass 3 handles them with MISSION_HARVEST re-plan).
	*/
	for (int u1 = 0; u1 < Units.Count(); u1++) {
		UnitClass * a = Units.Ptr(u1);
		if (a == NULL || a->IsInLimbo || (HouseClass *)a->House != this || a->Strength <= 0) continue;
		if (*a == UNIT_HARVESTER) continue;
		if (Target_Legal(a->NavCom) || Target_Legal(a->TarCom)) continue;
		if (a->Mission != MISSION_GUARD && a->Mission != MISSION_GUARD_AREA && a->Mission != MISSION_NONE) continue;

		COORDINATE ac = a->Center_Coord();
		int tight = 0;
		for (int u2 = 0; u2 < Units.Count(); u2++) {
			if (u2 == u1) continue;
			UnitClass const * b = Units.Ptr(u2);
			if (b == NULL || b->IsInLimbo || (HouseClass *)b->House != this || b->Strength <= 0) continue;
			if (::Distance(ac, b->Center_Coord()) < CELL_LEPTON_W * 2) {
				if (++tight >= 2) break;  // 3 total including self
			}
		}
		if (tight >= 2) {
			a->Scatter(0, true, true);
		}
	}

	// Same for infantry but require a tighter jam (5 bodies in 2 cells)
	// since infantry legitimately stand close together in squads.
	for (int i1 = 0; i1 < Infantry.Count(); i1++) {
		InfantryClass * a = Infantry.Ptr(i1);
		if (a == NULL || a->IsInLimbo || (HouseClass *)a->House != this || a->Strength <= 0) continue;
		if (Target_Legal(a->NavCom) || Target_Legal(a->TarCom)) continue;
		if (a->Mission != MISSION_GUARD && a->Mission != MISSION_GUARD_AREA && a->Mission != MISSION_NONE) continue;

		COORDINATE ac = a->Center_Coord();
		int tight = 0;
		for (int i2 = 0; i2 < Infantry.Count(); i2++) {
			if (i2 == i1) continue;
			InfantryClass const * b = Infantry.Ptr(i2);
			if (b == NULL || b->IsInLimbo || (HouseClass *)b->House != this || b->Strength <= 0) continue;
			if (::Distance(ac, b->Center_Coord()) < CELL_LEPTON_W * 2) {
				if (++tight >= 4) break;  // 5 bodies in 2 cells = serious jam
			}
		}
		if (tight >= 4) {
			a->Scatter(0, true, true);
		}
	}
}


/***********************************************************************************************
 * HouseClass::Radar_Reveal_Cloaks -- Force enemy cloaked units near our radar to uncloak.     *
 *                                                                                             *
 *    For every owned radar dome, scan a 10-cell radius for enemy units, infantry, and         *
 *    vessels that are currently cloaked. Force each to uncloak so base defenses can target    *
 *    them. Lets radar play a real anti-stealth role rather than just enabling the radar map.  *
 *=============================================================================================*/
void HouseClass::Radar_Reveal_Cloaks(void)
{
	assert(Houses.ID(this) == ID);

	int const REVEAL_RADIUS = CELL_LEPTON_W * 10;

	for (int bi = 0; bi < Buildings.Count(); bi++) {
		BuildingClass const * b = Buildings.Ptr(bi);
		if (b == NULL || b->IsInLimbo || (HouseClass *)b->House != this || b->Strength <= 0) continue;
		if (*b != STRUCT_RADAR) continue;

		COORDINATE rcoord = b->Center_Coord();

		for (int ui = 0; ui < Units.Count(); ui++) {
			UnitClass * u = Units.Ptr(ui);
			if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
			if (Is_Ally(u)) continue;
			if (!u->IsCloakable) continue;
			if (::Distance(rcoord, u->Center_Coord()) <= REVEAL_RADIUS) {
				u->Do_Uncloak();
			}
		}
		for (int ii = 0; ii < Infantry.Count(); ii++) {
			InfantryClass * i = Infantry.Ptr(ii);
			if (i == NULL || i->IsInLimbo || i->Strength <= 0) continue;
			if (Is_Ally(i)) continue;
			if (!i->IsCloakable) continue;
			if (::Distance(rcoord, i->Center_Coord()) <= REVEAL_RADIUS) {
				i->Do_Uncloak();
			}
		}
		for (int vi = 0; vi < Vessels.Count(); vi++) {
			VesselClass * v = Vessels.Ptr(vi);
			if (v == NULL || v->IsInLimbo || v->Strength <= 0) continue;
			if (Is_Ally(v)) continue;
			if (!v->IsCloakable) continue;
			if (::Distance(rcoord, v->Center_Coord()) <= REVEAL_RADIUS) {
				v->Do_Uncloak();
			}
		}
	}
}


/***********************************************************************************************
 * HouseClass::Harvester_Watchdog -- Re-kick parked harvesters into MISSION_HARVEST.           *
 *                                                                                             *
 *    Runs for every house (human + AI). After the FINDHOME and MISSION_ENTER patches, a       *
 *    harvester that gets bumped out of MISSION_HARVEST (e.g. refinery refused dock, dock      *
 *    handshake failed) ends up parked in MISSION_GUARD next to the refinery doing nothing.    *
 *    This watchdog reassigns MISSION_HARVEST so it re-enters the state machine. Harvesters    *
 *    currently in MISSION_HARVEST / UNLOAD / ENTER are never touched.                         *
 *=============================================================================================*/
void HouseClass::Harvester_Watchdog(void)
{
	assert(Houses.ID(this) == ID);
	for (int uindex = 0; uindex < Units.Count(); uindex++) {
		UnitClass * u = Units.Ptr(uindex);
		if (u == NULL || u->IsInLimbo || (HouseClass *)u->House != this || u->Strength <= 0) continue;
		if (*u != UNIT_HARVESTER) continue;
		if (u->Mission == MISSION_HARVEST) continue;
		if (u->Mission == MISSION_UNLOAD)  continue;
		if (u->Mission == MISSION_ENTER)   continue;
		if (u->Mission == MISSION_MOVE && Target_Legal(u->NavCom)) continue;
		if (u->IsTethered) continue;

		// AGGRESSIVE UNSTICK: if the harvester is in this watchdog at
		// all, it's been parked for at least one tick interval (~20s
		// game). Crush any friendly infantry within 2 cells outright --
		// they're blocking the harvester's path. Cruel but effective.
		COORDINATE hcoord = u->Center_Coord();
		for (int ii = 0; ii < Infantry.Count(); ii++) {
			InfantryClass * inf = Infantry.Ptr(ii);
			if (inf == NULL || inf->IsInLimbo || inf->Strength <= 0) continue;
			if ((HouseClass *)inf->House != this) continue;
			if (::Distance(hcoord, inf->Center_Coord()) > CELL_LEPTON_W * 2) continue;
			int dmg = inf->Strength;   // one-shot kill
			inf->Take_Damage(dmg, 0, WARHEAD_HE, NULL, true);
		}

		// If the harvester has cargo, set TarCom so MISSION_HARVEST's
		// LOOKING state immediately routes to FINDHOME (its built-in
		// "skip ore search" hack at UNIT.CPP:2929). Empty harvesters
		// proceed normally through LOOKING -> ore -> HARVESTING.
		if (u->Tiberium > 0) {
			u->Assign_Target(u->As_Target());
		}
		u->Assign_Mission(MISSION_HARVEST);
	}
}


/***********************************************************************************************
 * HouseClass::AI_Rebalance -- Layered defense + economic sell-off.                            *
 *                                                                                             *
 *    Runs periodically for AI-controlled houses. Two behaviors:                               *
 *                                                                                             *
 *    1. Layered defense: when the base has expanded, interior (ZONE_CORE) defensive           *
 *       buildings are obsolete relative to perimeter defenses. Sell the innermost defense     *
 *       so the AI can redirect that money toward defenses on the new outer ring.              *
 *                                                                                             *
 *    2. Economic triage: if harvester count is critically low but we still have a refinery,   *
 *       and money is also low, sell a redundant defense to fund a new harvester/units.        *
 *=============================================================================================*/
void HouseClass::AI_Rebalance(void)
{
	assert(Houses.ID(this) == ID);
	if (IsHuman) return;
	if (CurBuildings < 5) return;   // base is too small to bother rebalancing

	// Ordered weakest -> strongest. Pillbox before Turret keeps the Allied
	// anti-armor option (Turret) around longer. Tesla coils are deliberately
	// NOT in this list -- we never sell them; they're the Soviet AI's best
	// defensive asset and selling one is almost always the wrong call.
	static StructType const _sellable_defense[] = {
		STRUCT_FLAME_TURRET, STRUCT_PILLBOX, STRUCT_CAMOPILLBOX,
		STRUCT_TURRET, STRUCT_SAM, STRUCT_AAGUN
	};

	// ---- 1. Layered defense: sell redundant ZONE_CORE defenses ----
	int perimeter_defense = 0;
	for (ZoneType z = ZONE_NORTH; z < ZONE_COUNT; z++) {
		perimeter_defense += ZoneInfo[z].AirDefense
		                   + ZoneInfo[z].ArmorDefense
		                   + ZoneInfo[z].InfantryDefense;
	}
	int avg_perimeter = perimeter_defense / (ZONE_COUNT - ZONE_NORTH);
	int core_defense = ZoneInfo[ZONE_CORE].AirDefense
	                 + ZoneInfo[ZONE_CORE].ArmorDefense
	                 + ZoneInfo[ZONE_CORE].InfantryDefense;

	if (core_defense > avg_perimeter && avg_perimeter > 0) {
		for (int s = 0; s < ARRAY_SIZE(_sellable_defense); s++) {
			BuildingClass * b = Find_Building(_sellable_defense[s], ZONE_CORE);
			if (b != NULL) {
				b->IsSurvivorless = true;   // no free infantry from sell
				b->Sell_Back(1);
				return;  // one sale per tick; revisit next cycle
			}
		}
	}

	// ---- 2. Economic triage: funds for harvesters/units ----
	bool harvester_starved = (BQuantity[STRUCT_REFINERY] > 0 &&
	                          UQuantity[UNIT_HARVESTER] < BQuantity[STRUCT_REFINERY]);
	bool cash_starved = (Available_Money() < 1400);
	bool cash_critical = (Available_Money() < 600);
	// Tesla intentionally excluded -- it is not in _sellable_defense so
	// including it here would over-count and cause false "over-defended".
	int total_defenses = BQuantity[STRUCT_PILLBOX] + BQuantity[STRUCT_CAMOPILLBOX]
	                   + BQuantity[STRUCT_TURRET]  + BQuantity[STRUCT_FLAME_TURRET]
	                   + BQuantity[STRUCT_SAM]     + BQuantity[STRUCT_AAGUN];

	// Any of the following triggers a weak-defense sell-off:
	//   a) harvester starvation + general cash shortage (+ 3 defenses), or
	//   b) critical cash shortage when we're clearly over-defended (+ 5), or
	//   c) heavily over-defended base regardless of money (+ 10).
	bool overbuilt = (total_defenses > 10);
	bool economic_sell = (harvester_starved && cash_starved && total_defenses > 3)
	                  || (cash_critical && total_defenses > 5)
	                  || overbuilt;

	if (economic_sell) {
		// Prefer selling from the core first, then fall back to any zone.
		for (int s = 0; s < ARRAY_SIZE(_sellable_defense); s++) {
			BuildingClass * b = Find_Building(_sellable_defense[s], ZONE_CORE);
			if (b != NULL) { b->IsSurvivorless = true; b->Sell_Back(1); return; }
		}
		for (int s = 0; s < ARRAY_SIZE(_sellable_defense); s++) {
			BuildingClass * b = Find_Building(_sellable_defense[s]);
			if (b != NULL) { b->IsSurvivorless = true; b->Sell_Back(1); return; }
		}
	}
}


/***********************************************************************************************
 * HouseClass::AI_Attack_Prep -- Monitor force ratio vs. designated enemy and launch accordingly
 *                                                                                             *
 *    ATTACK_PREP_PROTOCOL:                                                                    *
 *    - Compare our total combat force (units + infantry) to the Enemy house.                  *
 *    - If we are at or above 115% of enemy force -> clear the Attack timer so the next tick   *
 *      triggers a coordinated wave.                                                           *
 *    - If we have been stuck below 80% of enemy force for 5+ minutes, launch anyway (we will  *
 *      never catch up otherwise).                                                             *
 *=============================================================================================*/
/***********************************************************************************************
 * HouseClass::AI_Squad_Up -- Pull lone idle infantry into squads of 5.                        *
 *                                                                                             *
 *    Loose idle infantry spread around the base are (a) useless defensively and (b) clog      *
 *    harvester approach paths. This pass finds lone AI infantry (fewer than 4 friends within  *
 *    3 cells) and orders them to move toward the densest nearby friendly infantry cluster     *
 *    within 15 cells. Over a few ticks they collapse into squads which pull more infantry in. *
 *    Only runs on infantry that are already in/near our base (Which_Zone != ZONE_NONE) so     *
 *    attacking units aren't recalled.                                                         *
 *=============================================================================================*/
void HouseClass::AI_Squad_Up(void)
{
	assert(Houses.ID(this) == ID);
	if (IsHuman) return;

	int const COHESION  = CELL_LEPTON_W * 3;
	int const SEARCH    = CELL_LEPTON_W * 15;
	int const SQUAD_TGT = 4;   // 4 friends + self = 5-squad

	for (int i1 = 0; i1 < Infantry.Count(); i1++) {
		InfantryClass * a = Infantry.Ptr(i1);
		if (a == NULL || a->IsInLimbo || (HouseClass *)a->House != this || a->Strength <= 0) continue;
		if (!a->Is_Weapon_Equipped()) continue;
		if (Target_Legal(a->NavCom) || Target_Legal(a->TarCom)) continue;
		if (a->Mission != MISSION_GUARD && a->Mission != MISSION_GUARD_AREA) continue;
		if (Which_Zone(a) == ZONE_NONE) continue;   // stay out of attacking squads' way

		COORDINATE acoord = a->Center_Coord();

		// Count friends already near us.
		int nearby = 0;
		for (int j = 0; j < Infantry.Count(); j++) {
			if (j == i1) continue;
			InfantryClass const * b = Infantry.Ptr(j);
			if (b == NULL || b->IsInLimbo || (HouseClass *)b->House != this || b->Strength <= 0) continue;
			if (::Distance(acoord, b->Center_Coord()) < COHESION) {
				nearby++;
				if (nearby >= SQUAD_TGT) break;
			}
		}
		if (nearby >= SQUAD_TGT) continue;   // already in a squad

		// Find densest friendly-infantry cluster within SEARCH. Prefer
		// clusters that are NOT in ZONE_CORE so the squad forms on the
		// perimeter (stops conflict with the geofence in Super_Unstick).
		COORDINATE best_center = 0;
		int best_count = 0;
		bool best_is_perimeter = false;
		for (int c = 0; c < Infantry.Count(); c++) {
			if (c == i1) continue;
			InfantryClass const * centerman = Infantry.Ptr(c);
			if (centerman == NULL || centerman->IsInLimbo ||
			    (HouseClass *)centerman->House != this || centerman->Strength <= 0) continue;
			COORDINATE ccoord = centerman->Center_Coord();
			if (::Distance(acoord, ccoord) > SEARCH) continue;

			int count = 1;
			for (int k = 0; k < Infantry.Count(); k++) {
				if (k == c || k == i1) continue;
				InfantryClass const * nb = Infantry.Ptr(k);
				if (nb == NULL || nb->IsInLimbo ||
				    (HouseClass *)nb->House != this || nb->Strength <= 0) continue;
				if (::Distance(ccoord, nb->Center_Coord()) < COHESION) count++;
			}
			bool perimeter = (Which_Zone(ccoord) != ZONE_CORE && Which_Zone(ccoord) != ZONE_NONE);

			// Prefer perimeter clusters even if they're a bit smaller:
			// a perimeter cluster wins over an interior one unless the
			// interior one has 3+ more members.
			bool take = false;
			if (best_center == 0) take = true;
			else if (perimeter && !best_is_perimeter) take = true;
			else if (perimeter == best_is_perimeter && count > best_count) take = true;
			else if (!perimeter && best_is_perimeter && count > best_count + 3) take = true;

			if (take) {
				best_count = count;
				best_center = ccoord;
				best_is_perimeter = perimeter;
			}
		}

		CELL dest = 0;
		if (best_count >= 2 && best_center != 0) {
			dest = Coord_Cell(best_center);
		} else {
			// No usable cluster -- seed a new squad on the perimeter.
			dest = Where_To_Go(a);
		}

		if (dest != 0) {
			a->Assign_Mission(MISSION_MOVE);
			a->Assign_Destination(::As_Target(dest));
		}
	}
}


/***********************************************************************************************
 * HouseClass::AI_Demo_Trucks -- Suicide-run any owned demo trucks at enemy HVTs.              *
 *                                                                                             *
 *    Demo trucks are worthless idling in base. This pass grabs any AI-owned DEMOTRUCK that    *
 *    is not already locked onto an enemy building and gives it a kamikaze assignment against  *
 *    whatever Choose_Strategic_Target considers the best HVT. Because we assign a specific    *
 *    building target up front, Greatest_Threat is never consulted -- so demo trucks cannot    *
 *    wander off to chase harvesters or infantry.                                              *
 *=============================================================================================*/
void HouseClass::AI_Demo_Trucks(void)
{
	assert(Houses.ID(this) == ID);
	if (IsHuman) return;

	TARGET strategic = TARGET_NONE;

	for (int ui = 0; ui < Units.Count(); ui++) {
		UnitClass * u = Units.Ptr(ui);
		if (u == NULL || u->IsInLimbo || (HouseClass *)u->House != this || u->Strength <= 0) continue;
		if (*u != UNIT_DEMOTRUCK) continue;

		// If already targeting an enemy building, leave it be.
		if (Is_Target_Building(u->TarCom)) continue;

		// Lazy-compute the target once per pass.
		if (!Target_Legal(strategic)) {
			strategic = Choose_Strategic_Target();
			if (!Target_Legal(strategic)) return;
		}

		u->Assign_Target(strategic);
		u->Assign_Destination(strategic);
		u->Assign_Mission(MISSION_ATTACK);
	}
}


/***********************************************************************************************
 * HouseClass::AI_Recovery -- Sell high-tech / defense to recover after losing all refineries. *
 *                                                                                             *
 *    Triggered when we have zero refineries AND can't afford to build a new one. Sells one    *
 *    building per tick in this order: superweapons -> tech -> gap -> helipad/airstrip ->      *
 *    repair depot -> defenses (weakest first) -> random sellable. Stops as soon as we have    *
 *    enough cash for a refinery.                                                              *
 *=============================================================================================*/
void HouseClass::AI_Recovery(void)
{
	assert(Houses.ID(this) == ID);
	if (IsHuman) return;
	if (BQuantity[STRUCT_CONST] == 0) return;       // can't build anything anyway; let COLLAPSE handle

	bool no_refinery   = (BQuantity[STRUCT_REFINERY] == 0);
	bool no_harvester  = (UQuantity[UNIT_HARVESTER] == 0);
	bool no_war_factory = (BQuantity[STRUCT_WEAP] == 0);

	// Healthy economy -> nothing to recover.
	if (!no_refinery && !no_harvester) return;

	// Cash threshold per blocker (in priority order):
	//   no refinery     -> need ~2000 (spawns free harvester on completion)
	//   no harvester    -> need ~1400 (harvester from war factory)
	//   no war factory  -> need ~2000 (need WF before harvester can be built)
	int needed = no_refinery ? 2000 : (no_war_factory ? 2000 : 1400);
	if (Available_Money() >= needed) {
		// We have the money. Queue what's actually missing.
		if (no_refinery) {
			BuildingTypeClass const * rb = &BuildingTypeClass::As_Reference(STRUCT_REFINERY);
			if (Can_Build(rb, ActLike)) BuildStructure = STRUCT_REFINERY;
		} else if (no_war_factory) {
			BuildingTypeClass const * wb = &BuildingTypeClass::As_Reference(STRUCT_WEAP);
			if (Can_Build(wb, ActLike)) BuildStructure = STRUCT_WEAP;
		} else if (no_harvester) {
			// Have WF + refinery, just need a harvester. Force-queue it.
			UnitTypeClass const * hb = &UnitTypeClass::As_Reference(UNIT_HARVESTER);
			if (Can_Build(hb, ActLike)) BuildUnit = UNIT_HARVESTER;
		}
		return;
	}

	// CRITICAL state. Cancel any in-progress structure so we stop
	// burning cash on something we can't afford to finish.
	Abandon_Production(RTTI_BUILDINGTYPE);

	// Sell priority ladder -- highest value tech first, then everything
	// else except the last-line essentials (CY + power).
	static StructType const _recovery_order[] = {
		STRUCT_IRON_CURTAIN, STRUCT_CHRONOSPHERE, STRUCT_MSLO,
		STRUCT_ADVANCED_TECH, STRUCT_SOVIET_TECH,
		STRUCT_GAP, STRUCT_FORWARD_COM, STRUCT_RADAR,
		STRUCT_HELIPAD, STRUCT_AIRSTRIP, STRUCT_HOSPITAL,
		STRUCT_REPAIR, STRUCT_SUB_PEN, STRUCT_SHIP_YARD,
		STRUCT_KENNEL, STRUCT_STORAGE,
		STRUCT_FLAME_TURRET, STRUCT_PILLBOX, STRUCT_CAMOPILLBOX,
		STRUCT_TURRET, STRUCT_SAM, STRUCT_AAGUN, STRUCT_TESLA,
		STRUCT_BARRACKS, STRUCT_TENT, STRUCT_WEAP
	};

	// Sell up to 4 buildings per call. Sell_Back is deferred (building
	// enters sell animation, BQuantity decrements later), so the same
	// building can be returned by Find_Building multiple times within
	// this tick. Track last_sold to skip re-selling the same instance.
	int sold = 0;
	int const MAX_SELLS = 4;
	BuildingClass * last_sold = NULL;
	for (int s = 0; s < ARRAY_SIZE(_recovery_order) && sold < MAX_SELLS; s++) {
		BuildingClass * b = Find_Building(_recovery_order[s]);
		if (b == NULL || b == last_sold) continue;
		b->IsSurvivorless = true;
		b->Sell_Back(1);
		last_sold = b;
		sold++;
		if (Available_Money() >= needed) return;
	}

	// Still nothing? Sell anything left except CY, power, and refineries.
	for (int i = 0; i < Buildings.Count() && sold < MAX_SELLS; i++) {
		BuildingClass * b = Buildings.Ptr(i);
		if (b == NULL || b->IsInLimbo || (HouseClass *)b->House != this || b->Strength <= 0) continue;
		StructType st = *b;
		if (st == STRUCT_CONST) continue;
		if (st == STRUCT_POWER || st == STRUCT_ADVANCED_POWER) continue;
		if (st == STRUCT_REFINERY) continue;          // protected on this pass
		b->IsSurvivorless = true;
		b->Sell_Back(1);
		sold++;
		if (Available_Money() >= needed) return;
	}

	// LAST RESORT: still under threshold AND no refinery exists or the
	// only economy structure is a non-functional refinery (no harvester +
	// no WF to build one). Sell down to a single refinery to fund the
	// rebuild. Otherwise the house just sits there starving.
	if (sold < MAX_SELLS && no_harvester && no_war_factory && BQuantity[STRUCT_REFINERY] > 1) {
		for (int i = 0; i < Buildings.Count() && sold < MAX_SELLS && BQuantity[STRUCT_REFINERY] > 1; i++) {
			BuildingClass * b = Buildings.Ptr(i);
			if (b == NULL || b->IsInLimbo || (HouseClass *)b->House != this || b->Strength <= 0) continue;
			if (*b != STRUCT_REFINERY) continue;
			b->IsSurvivorless = true;
			b->Sell_Back(1);
			sold++;
			if (Available_Money() >= needed) return;
		}
	}
}


/***********************************************************************************************
 * HouseClass::Recall_Scarce_Units -- Hold army at base when units are low.                    *
 *                                                                                             *
 *    Don't-chase protocol. When the AI's combat-vehicle count drops below a scarcity          *
 *    threshold (15), pull every unit back to the base core. Stops the AI from dribbling       *
 *    survivors out to chase a retreating raid — instead they garrison until reinforcements    *
 *    arrive. Fires every ~4 seconds; skips chronotanks (they can teleport, don't need recall) *
 *    and harvesters (they have their own watchdog).                                           *
 *=============================================================================================*/
void HouseClass::Recall_Scarce_Units(void)
{
	if (IsHuman) return;

	// If the LLM authorized an attack, do NOT recall. The whole point
	// of the push is committing the army — pulling back mid-fight is
	// exactly the "attack and retreat" behavior the player keeps seeing.
	LLMAdvice adv = LLMAdvisor_Snapshot_Advice(this->ID);
	if (adv.AttackNow && adv.ReceivedTickMs != 0 &&
	    (GetTickCount() - adv.ReceivedTickMs) < 45000) {
		return;
	}

	int armor = (int)CurUnits - (int)UQuantity[UNIT_HARVESTER] - (int)UQuantity[UNIT_MCV];
	int const SCARCITY_THRESHOLD = 8;
	if (armor >= SCARCITY_THRESHOLD) return;

	if (Center == 0) return;   // no base center -> nothing to recall to
	CELL base_cell = Coord_Cell(Center);
	TARGET base_target = ::As_Target(base_cell);

	for (int ui = 0; ui < Units.Count(); ui++) {
		UnitClass * u = Units.Ptr(ui);
		if (u == NULL || u->IsInLimbo) continue;
		if ((HouseClass *)u->House != this) continue;
		if (u->Strength <= 0) continue;
		if (*u == UNIT_HARVESTER || *u == UNIT_MCV) continue;
#ifdef FIXIT_CSII
		if (*u == UNIT_CHRONOTANK) continue;  // chronos recall themselves
#endif

		// Already close to the base core? Let them guard.
		CELL ucell = Coord_Cell(u->Coord);
		int dx = Cell_X(ucell) - Cell_X(base_cell);
		int dy = Cell_Y(ucell) - Cell_Y(base_cell);
		int d2 = dx*dx + dy*dy;
		if (d2 <= 100) {   // within ~10 cells
			// Nearby already — downgrade to area-guard if currently
			// pursuing something (abandon chase).
			if (u->Mission == MISSION_HUNT || u->Mission == MISSION_ATTACK) {
				u->Assign_Target(TARGET_NONE);
				u->Assign_Mission(MISSION_GUARD_AREA);
			}
			continue;
		}

		// Far from base — recall. Abandon any chase, walk home.
		u->Assign_Target(TARGET_NONE);
		u->Assign_Destination(base_target);
		u->Assign_Mission(MISSION_MOVE);
	}

	for (int ii = 0; ii < Infantry.Count(); ii++) {
		InfantryClass * inf = Infantry.Ptr(ii);
		if (inf == NULL || inf->IsInLimbo) continue;
		if ((HouseClass *)inf->House != this) continue;
		if (inf->Strength <= 0) continue;
		// Skip Tanya + specialists — they have their own protocols.
		if (*inf == INFANTRY_TANYA || *inf == INFANTRY_RENOVATOR ||
		    *inf == INFANTRY_SPY   || *inf == INFANTRY_THIEF ||
		    *inf == INFANTRY_MEDIC) continue;
#ifdef FIXIT_CSII
		if (*inf == INFANTRY_MECHANIC) continue;
#endif
		CELL icell = Coord_Cell(inf->Coord);
		int dx = Cell_X(icell) - Cell_X(base_cell);
		int dy = Cell_Y(icell) - Cell_Y(base_cell);
		int d2 = dx*dx + dy*dy;
		if (d2 <= 100) {
			if (inf->Mission == MISSION_HUNT || inf->Mission == MISSION_ATTACK) {
				inf->Assign_Target(TARGET_NONE);
				inf->Assign_Mission(MISSION_GUARD_AREA);
			}
			continue;
		}
		inf->Assign_Target(TARGET_NONE);
		inf->Assign_Destination(base_target);
		inf->Assign_Mission(MISSION_MOVE);
	}
}


/***********************************************************************************************
 * HouseClass::Execute_Chrono_Raid -- teleport 2-3 chrono tanks onto an enemy HVT.               *
 *                                                                                               *
 *    LLM-triggered surgical raid. Finds up to 3 idle/guard chrono tanks owned by this house,    *
 *    teleports them to ring positions around the target cell, and sets MISSION_HUNT with the     *
 *    target as ArchiveTarget. No rally phase — direct delivery. After firing, chronos will       *
 *    re-scan via Snap_To_Nearby_HVT or be recalled by Recall_Scarce_Units.                      *
 *=============================================================================================*/
bool HouseClass::Execute_Chrono_Raid(TARGET target)
{
#ifdef FIXIT_CSII
	if (!Target_Legal(target)) return false;

	COORDINATE tcoord = ::As_Coord(target);
	CELL tcell = Coord_Cell(tcoord);
	int const MAX_CHRONOS = 3;
	int sent = 0;

	static int const RING_DX[8] = { 0, 2, 2, 2, 0,-2,-2,-2};
	static int const RING_DY[8] = {-2,-2, 0, 2, 2, 2, 0,-2};

	for (int ui = 0; ui < Units.Count() && sent < MAX_CHRONOS; ui++) {
		UnitClass * u = Units.Ptr(ui);
		if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
		if ((HouseClass *)u->House != this) continue;
		if (*u != UNIT_CHRONOTANK) continue;

		int slot = sent % 8;
		int ox = Cell_X(tcell) + RING_DX[slot];
		int oy = Cell_Y(tcell) + RING_DY[slot];
		CELL landing = XY_Cell(ox, oy);
		CELL safe = Map.Nearby_Location(landing, SPEED_WHEEL, -1, MZONE_NORMAL, false);
		if (safe == 0) safe = tcell;

		u->Teleport_To(safe);
		Sound_Effect(VOC_CHRONO, u->Coord);
		u->Assign_Target(target);
		u->ArchiveTarget = target;
		u->Assign_Mission(MISSION_HUNT);
		sent++;
	}

	if (sent > 0) {
		LLMAdvisor_Log("RAID_CHRONO h=%d sent=%d target_cell=%d", ID, sent, (int)tcell);
	}
	return sent > 0;
#else
	return false;
#endif
}

/***********************************************************************************************
 * HouseClass::Execute_Engineer_Raid -- APC + engineers capture an enemy building.                *
 *                                                                                               *
 *    LLM-triggered capture raid. Finds an available APC and loads up to 3 engineers, then       *
 *    sends the APC directly toward the target building. When the APC arrives it auto-unloads    *
 *    and the engineers will capture on contact (engine MISSION_CAPTURE handles the rest).        *
 *=============================================================================================*/
bool HouseClass::Execute_Engineer_Raid(TARGET target)
{
	if (!Target_Legal(target)) return false;

	// Find the first available APC.
	UnitClass * apc = NULL;
	for (int ui = 0; ui < Units.Count(); ui++) {
		UnitClass * u = Units.Ptr(ui);
		if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
		if ((HouseClass *)u->House != this) continue;
		if (*u != UNIT_APC) continue;
		if (u->Is_Something_Attached()) continue;  // already full
		apc = u;
		break;
	}
	if (apc == NULL) return false;

	// Load up to 3 engineers into the APC.
	int loaded = 0;
	for (int ii = 0; ii < Infantry.Count() && loaded < 3; ii++) {
		InfantryClass * inf = Infantry.Ptr(ii);
		if (inf == NULL || inf->IsInLimbo || inf->Strength <= 0) continue;
		if ((HouseClass *)inf->House != this) continue;
		if (*inf != INFANTRY_RENOVATOR) continue;
		// Only pick idle/guard engineers, not ones already on a mission.
		if (inf->Mission != MISSION_GUARD && inf->Mission != MISSION_GUARD_AREA &&
		    inf->Mission != MISSION_NONE) continue;

		inf->Assign_Target(TARGET_NONE);
		inf->Assign_Destination(apc->As_Target());
		inf->Assign_Mission(MISSION_ENTER);
		loaded++;
	}
	if (loaded == 0) return false;

	// Send the APC toward the target building. MISSION_UNLOAD near the
	// target will spill the engineers; they auto-MISSION_CAPTURE on the
	// nearest enemy building.
	apc->Assign_Target(TARGET_NONE);
	apc->ArchiveTarget = target;
	apc->Assign_Destination(target);
	apc->Assign_Mission(MISSION_HUNT);

	LLMAdvisor_Log("RAID_ENGINEER h=%d engineers=%d target_cell=%d",
		ID, loaded, (int)Coord_Cell(::As_Coord(target)));
	return true;
}


/***********************************************************************************************
 * HouseClass::Snap_To_Nearby_HVT -- chain attacks without waiting for the next wave.            *
 *                                                                                               *
 *    After an attack wave destroys its HVT, units sitting inside enemy territory fall idle      *
 *    because Mission_Hunt's ring scan has a tight radius (~6 cells for most vehicles). The      *
 *    next attack wave would re-rally them, but cadence is ~60s — so they stand around in the    *
 *    enemy base waiting while the target repairs. This sweep closes the gap: every ~2s, any     *
 *    AI unit in MISSION_HUNT with no TarCom and a dead ArchiveTarget gets auto-retargeted to    *
 *    the nearest enemy HVT within 15 cells. Priority ladder matches Choose_Strategic_Target:    *
 *    CY / superweapons / tech > war factory / refinery / airstrip / helipad > everything else.  *
 *=============================================================================================*/
void HouseClass::Snap_To_Nearby_HVT(void)
{
	if (IsHuman) return;

	int const SNAP_RADIUS_CELLS = 15;
	int const SNAP_RADIUS_SQ    = SNAP_RADIUS_CELLS * SNAP_RADIUS_CELLS;

	// Priority for chaining through nearby buildings.
	auto hvt_priority = [](StructType s) -> int {
		switch (s) {
			case STRUCT_CONST:          return 10;
			case STRUCT_MSLO:           return 9;
			case STRUCT_CHRONOSPHERE:   return 9;
			case STRUCT_IRON_CURTAIN:   return 9;
			case STRUCT_ADVANCED_TECH:  return 8;
			case STRUCT_SOVIET_TECH:    return 8;
			case STRUCT_WEAP:           return 7;
			case STRUCT_AIRSTRIP:       return 7;
			case STRUCT_HELIPAD:        return 7;
			case STRUCT_REFINERY:       return 6;
			case STRUCT_ADVANCED_POWER: return 5;
			case STRUCT_POWER:          return 5;
			case STRUCT_BARRACKS:       return 4;
			case STRUCT_TENT:           return 4;
			case STRUCT_RADAR:          return 4;
			case STRUCT_TESLA:          return 3;
			case STRUCT_TURRET:         return 2;
			case STRUCT_PILLBOX:        return 2;
			case STRUCT_CAMOPILLBOX:    return 2;
			case STRUCT_FLAME_TURRET:   return 2;
			case STRUCT_SAM:            return 2;
			case STRUCT_AAGUN:          return 2;
			default:                    return 1;
		}
	};

	for (int ui = 0; ui < Units.Count(); ui++) {
		UnitClass * u = Units.Ptr(ui);
		if (u == NULL || u->IsInLimbo) continue;
		if ((HouseClass *)u->House != this) continue;
		if (u->Strength <= 0) continue;
		if (*u == UNIT_HARVESTER || *u == UNIT_MCV) continue;
		// Only snap units that are in HUNT/ATTACK and genuinely without a
		// live target. Don't rip units off of a real engagement.
		if (u->Mission != MISSION_HUNT && u->Mission != MISSION_ATTACK) continue;
		if (u->TarCom != TARGET_NONE) continue;

		CELL ucell = Coord_Cell(u->Coord);
		BuildingClass * best = NULL;
		int best_score = -1;
		for (int bi = 0; bi < Buildings.Count(); bi++) {
			BuildingClass * b = Buildings.Ptr(bi);
			if (b == NULL || b->IsInLimbo || b->Strength <= 0) continue;
			if ((HouseClass *)b->House == this) continue;
			if ((HouseClass *)b->House != NULL && Is_Ally(b->House)) continue;
			int dx = Cell_X(Coord_Cell(b->Coord)) - Cell_X(ucell);
			int dy = Cell_Y(Coord_Cell(b->Coord)) - Cell_Y(ucell);
			int dsq = dx*dx + dy*dy;
			if (dsq > SNAP_RADIUS_SQ) continue;

			// Score: priority * 100 - distance. Closer + higher-tier wins.
			int score = hvt_priority(*b->Class) * 100 - dsq;
			if (score > best_score) {
				best_score = score;
				best = b;
			}
		}
		if (best != NULL) {
			TARGET tgt = best->As_Target();
			u->Assign_Target(tgt);
			u->ArchiveTarget = tgt;
			u->Assign_Destination(tgt);
			u->Assign_Mission(MISSION_HUNT);
		}
	}

	for (int ii = 0; ii < Infantry.Count(); ii++) {
		InfantryClass * inf = Infantry.Ptr(ii);
		if (inf == NULL || inf->IsInLimbo) continue;
		if ((HouseClass *)inf->House != this) continue;
		if (inf->Strength <= 0) continue;
		if (*inf == INFANTRY_MEDIC || *inf == INFANTRY_RENOVATOR) continue;
#ifdef FIXIT_CSII
		if (*inf == INFANTRY_MECHANIC) continue;
#endif
		if (inf->Mission != MISSION_HUNT && inf->Mission != MISSION_ATTACK) continue;
		if (inf->TarCom != TARGET_NONE) continue;

		CELL icell = Coord_Cell(inf->Coord);
		BuildingClass * best = NULL;
		int best_score = -1;
		for (int bi = 0; bi < Buildings.Count(); bi++) {
			BuildingClass * b = Buildings.Ptr(bi);
			if (b == NULL || b->IsInLimbo || b->Strength <= 0) continue;
			if ((HouseClass *)b->House == this) continue;
			if ((HouseClass *)b->House != NULL && Is_Ally(b->House)) continue;
			int dx = Cell_X(Coord_Cell(b->Coord)) - Cell_X(icell);
			int dy = Cell_Y(Coord_Cell(b->Coord)) - Cell_Y(icell);
			int dsq = dx*dx + dy*dy;
			if (dsq > SNAP_RADIUS_SQ) continue;
			int score = hvt_priority(*b->Class) * 100 - dsq;
			if (score > best_score) {
				best_score = score;
				best = b;
			}
		}
		if (best != NULL) {
			TARGET tgt = best->As_Target();
			inf->Assign_Target(tgt);
			inf->ArchiveTarget = tgt;
			inf->Assign_Destination(tgt);
			inf->Assign_Mission(MISSION_HUNT);
		}
	}
}


/***********************************************************************************************
 * HouseClass::Update_Stuck_Tracking -- refresh per-unit stuck counters.                         *
 *    Runs every ~1s. If a unit's Coord matches what we saw last tick AND it has a NavCom or     *
 *    TarCom (i.e. actively trying to do something), bump StuckSinceFrame forward. If the Coord  *
 *    changed, reset the counter. Stuck if Frame - StuckSinceFrame > 900 (~30s).                 *
 *=============================================================================================*/
void HouseClass::Update_Stuck_Tracking(void)
{
	if (IsHuman) return;

	for (int ui = 0; ui < Units.Count(); ui++) {
		UnitClass * u = Units.Ptr(ui);
		if (u == NULL || u->IsInLimbo) continue;
		if ((HouseClass *)u->House != this) continue;
		if (u->Strength <= 0) continue;
		if (u->Coord != u->LastSeenCoord) {
			u->LastSeenCoord    = u->Coord;
			u->StuckSinceFrame  = Frame;
			continue;
		}
		// Coord unchanged. If the unit is idle (no nav, no target), it's not
		// stuck — just guarding. Only count as stuck when it has somewhere
		// to go or someone to hit.
		if (u->NavCom == TARGET_NONE && u->TarCom == TARGET_NONE) {
			u->StuckSinceFrame = Frame;
		}
	}

	for (int ii = 0; ii < Infantry.Count(); ii++) {
		InfantryClass * inf = Infantry.Ptr(ii);
		if (inf == NULL || inf->IsInLimbo) continue;
		if ((HouseClass *)inf->House != this) continue;
		if (inf->Strength <= 0) continue;
		if (inf->Coord != inf->LastSeenCoord) {
			inf->LastSeenCoord   = inf->Coord;
			inf->StuckSinceFrame = Frame;
			continue;
		}
		if (inf->NavCom == TARGET_NONE && inf->TarCom == TARGET_NONE) {
			inf->StuckSinceFrame = Frame;
		}
	}
}

/***********************************************************************************************
 * HouseClass::Collect_Stuck_Units -- fill caller's array with cells of stuck units.             *
 *    A unit counts as stuck when its StuckSinceFrame is at least 900 frames (~30s) in the past. *
 *    Returns the number of entries filled. Used by the LLM snapshot builder to publish a short  *
 *    list the advisor can intervene on.                                                         *
 *=============================================================================================*/
int HouseClass::Collect_Stuck_Units(CELL * out_cells, int * out_types, int max) const
{
	int count = 0;
	unsigned long const threshold = 900;   // 30 seconds

	for (int ui = 0; ui < Units.Count() && count < max; ui++) {
		UnitClass * u = Units.Ptr(ui);
		if (u == NULL || u->IsInLimbo) continue;
		if ((HouseClass *)u->House != this) continue;
		if (u->Strength <= 0) continue;
		if (u->StuckSinceFrame == 0) continue;
		if ((unsigned long)Frame - u->StuckSinceFrame < threshold) continue;
		out_cells[count] = Coord_Cell(u->Coord);
		out_types[count] = (int)(*u);
		count++;
	}
	for (int ii = 0; ii < Infantry.Count() && count < max; ii++) {
		InfantryClass * inf = Infantry.Ptr(ii);
		if (inf == NULL || inf->IsInLimbo) continue;
		if ((HouseClass *)inf->House != this) continue;
		if (inf->Strength <= 0) continue;
		if (inf->StuckSinceFrame == 0) continue;
		if ((unsigned long)Frame - inf->StuckSinceFrame < threshold) continue;
		out_cells[count] = Coord_Cell(inf->Coord);
		// Encode infantry with a high bit so caller can distinguish from unit types.
		out_types[count] = 0x10000 | (int)(*inf);
		count++;
	}
	return count;
}

/***********************************************************************************************
 * HouseClass::Apply_Stuck_Actions -- consume LLM-assigned per-unit unstick orders.              *
 *    For each slot the advisor filled, locate the owned unit sitting on that cell and apply     *
 *    the chosen action. Matches by cell so the ref string "s<cell>" is all we need.             *
 *=============================================================================================*/
void HouseClass::Apply_Stuck_Actions(void)
{
	if (IsHuman) return;
	LLMAdvice adv = LLMAdvisor_Snapshot_Advice(ID);
	if (adv.StuckActionCount <= 0) return;

	for (int s = 0; s < adv.StuckActionCount; s++) {
		CELL target_cell = (CELL)adv.StuckActions[s].Cell;
		LLMAdvice::StuckActionType action = adv.StuckActions[s].Action;
		if (action == LLMAdvice::STUCK_ACTION_NONE) continue;

		// Find owned Foot at this cell.
		FootClass * foot = NULL;
		for (int ui = 0; ui < Units.Count(); ui++) {
			UnitClass * u = Units.Ptr(ui);
			if (u == NULL || u->IsInLimbo) continue;
			if ((HouseClass *)u->House != this) continue;
			if (Coord_Cell(u->Coord) == target_cell) { foot = u; break; }
		}
		if (foot == NULL) {
			for (int ii = 0; ii < Infantry.Count(); ii++) {
				InfantryClass * inf = Infantry.Ptr(ii);
				if (inf == NULL || inf->IsInLimbo) continue;
				if ((HouseClass *)inf->House != this) continue;
				if (Coord_Cell(inf->Coord) == target_cell) { foot = inf; break; }
			}
		}
		if (foot == NULL) continue;

		switch (action) {
			case LLMAdvice::STUCK_ACTION_SCATTER: {
				for (int tries = 0; tries < 12; tries++) {
					int ox = (IRandom(0, 12) - 6);
					int oy = (IRandom(0, 12) - 6);
					if (ox == 0 && oy == 0) continue;
					CELL dst = XY_Cell(Cell_X(target_cell) + ox, Cell_Y(target_cell) + oy);
					if (foot->Can_Enter_Cell(dst) <= MOVE_CLOAK) {
						foot->Assign_Target(TARGET_NONE);
						foot->Assign_Destination(::As_Target(dst));
						foot->Assign_Mission(MISSION_MOVE);
						break;
					}
				}
				break;
			}
			case LLMAdvice::STUCK_ACTION_RECALL: {
				if (Center != 0) {
					foot->Assign_Target(TARGET_NONE);
					foot->Assign_Destination(::As_Target(Coord_Cell(Center)));
					foot->Assign_Mission(MISSION_MOVE);
				}
				break;
			}
			case LLMAdvice::STUCK_ACTION_ABANDON: {
				// Safer than delete: kill via damage so the engine's
				// normal detach/cleanup path runs (TeamClass, Radio,
				// Target refs all cleared). delete foot skipped those
				// and left dangling pointers.
				int damage = foot->Strength + 1000;
				foot->Take_Damage(damage, 0, WARHEAD_HE, NULL, true);
				break;
			}
			case LLMAdvice::STUCK_ACTION_TELEPORT: {
				if (Center != 0) {
					CELL home = Coord_Cell(Center);
					for (int r = 1; r < 20; r++) {
						for (int dy = -r; dy <= r; dy++) {
							for (int dx = -r; dx <= r; dx++) {
								if (abs(dx) != r && abs(dy) != r) continue;
								CELL dst = XY_Cell(Cell_X(home)+dx, Cell_Y(home)+dy);
								if (foot->Can_Enter_Cell(dst) <= MOVE_CLOAK) {
									foot->Mark(MARK_UP);
									foot->Limbo();
									foot->Unlimbo(Cell_Coord(dst));
									goto teleport_done;
								}
							}
						}
					}
					teleport_done: ;
				}
				break;
			}
			default: break;
		}

		// Reset stuck counter so it doesn't re-trigger immediately.
		foot->LastSeenCoord   = foot->Coord;
		foot->StuckSinceFrame = Frame;
	}

	// Drain: clear the action count in our local snapshot so we don't re-apply.
	// (The advisor will overwrite on next cycle.)
	LLMAdvisor_Clear_Stuck_Actions(ID);
}


/***********************************************************************************************
 * HouseClass::Execute_Staging -- Gather combat units at rally for a coordinated push.           *
 *                                                                                               *
 *    When the LLM picks STAGE_ATTACK, we send every combat unit toward a rally cell (midpoint   *
 *    between our Center and the enemy's Center) and hold them with MISSION_GUARD_AREA. Once     *
 *    60%+ of dispatched units are within 5 cells of rally, auto-promote advice to              *
 *    PUSH_BUILDING so the main wave dispatcher takes over and commits the attack.               *
 *    Solves the "trickle attack" problem where fast units reach the enemy 2 min before slow     *
 *    ones and get killed piecemeal.                                                             *
 *=============================================================================================*/
void HouseClass::Execute_Staging(void)
{
	if (IsHuman) return;
	if (Center == 0) return;

	// Pick a rally midpoint between our Center and Enemy's Center.
	HouseClass * enemy = (Enemy != HOUSE_NONE) ? HouseClass::As_Pointer(Enemy) : NULL;
	if (enemy == NULL || enemy->Center == 0) return;

	int cx = Cell_X(Coord_Cell(Center));
	int cy = Cell_Y(Coord_Cell(Center));
	int ex = Cell_X(Coord_Cell(enemy->Center));
	int ey = Cell_Y(Coord_Cell(enemy->Center));
	int rx = (cx + ex) / 2;
	int ry = (cy + ey) / 2;

	CELL rally_cell = XY_Cell(rx, ry);
	if (rally_cell <= 0 || rally_cell >= MAP_CELL_TOTAL) return;
	// Snap to passable terrain so slow units can actually reach it.
	CELL safe = Map.Nearby_Location(rally_cell, SPEED_WHEEL, -1, MZONE_NORMAL, false);
	if (safe != 0) rally_cell = safe;

	TARGET rally_target = ::As_Target(rally_cell);

	// Send every combat unit to rally. Keep them GUARD_AREA on arrival
	// so they fight intruders but don't chase into the enemy base alone.
	int total = 0, arrived = 0;
	int const ARRIVAL_RADIUS_SQ = 25;  // 5 cells

	for (int ui = 0; ui < Units.Count(); ui++) {
		UnitClass * u = Units.Ptr(ui);
		if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
		if ((HouseClass *)u->House != this) continue;
		if (*u == UNIT_HARVESTER || *u == UNIT_MCV) continue;
		total++;

		CELL ucell = Coord_Cell(u->Coord);
		int dx = Cell_X(ucell) - Cell_X(rally_cell);
		int dy = Cell_Y(ucell) - Cell_Y(rally_cell);
		int dsq = dx*dx + dy*dy;
		if (dsq <= ARRIVAL_RADIUS_SQ) {
			// Already at rally — hold here.
			arrived++;
			if (u->Mission != MISSION_GUARD_AREA && u->Mission != MISSION_ATTACK) {
				u->Assign_Mission(MISSION_GUARD_AREA);
			}
		} else {
			// Move to rally.
			u->ArchiveTarget = rally_target;
			u->Assign_Destination(rally_target);
			u->Assign_Target(TARGET_NONE);
			u->Assign_Mission(MISSION_MOVE);
		}
	}

	// Auto-promote to PUSH_BUILDING when critical mass has arrived.
	// 60%+ of combat units at rally AND >=8 total dispatched means
	// the wave is ready to commit.
	if (total >= 8 && arrived * 5 >= total * 3) {  // 3/5 = 60%
		LLMAdvisor_Log("STAGE_READY h=%d arrived=%d/%d — promoting to PUSH_BUILDING",
			ID, arrived, total);
		LLMAdvisor_Force_Push(this->ID);
		Attack = 0;  // so Check_Attack fires URGENCY_CRITICAL next tick
	}
}


/***********************************************************************************************
 * HouseClass::Apply_Tactical_Orders -- Per-role LLM dispatch within a wave.                     *
 *                                                                                               *
 *    Takes the LLM's tactical_orders array ("nearest V2, attack nearest TURRET") and resolves   *
 *    each to a specific owned unit + enemy target. Assigns MISSION_HUNT with the enemy as       *
 *    Target + Destination + ArchiveTarget. One order per order-entry per cycle.                 *
 *    Lets the model differentiate roles (V2s on defenses, tanks on CY, helis on harvesters)    *
 *    without needing per-unit refs in the snapshot.                                             *
 *=============================================================================================*/
void HouseClass::Apply_Tactical_Orders(void)
{
	if (IsHuman) return;
	LLMAdvice adv = LLMAdvisor_Snapshot_Advice(this->ID);
	if (adv.TacticalOrderCount <= 0) return;
	if (Center == 0) return;

	for (int oi = 0; oi < adv.TacticalOrderCount; oi++) {
		LLMAdvice::TacticalOrder const & o = adv.TacticalOrders[oi];
		if (o.Action == LLMAdvice::TACTIC_NONE) continue;
		if (o.UnitRole == UNIT_NONE) continue;

		// Find nearest own-unit of UnitRole.
		UnitClass * executor = NULL;
		int exec_best = 0x7FFFFFFF;
		int cx = Cell_X(Coord_Cell(Center));
		int cy = Cell_Y(Coord_Cell(Center));
		for (int ui = 0; ui < Units.Count(); ui++) {
			UnitClass * u = Units.Ptr(ui);
			if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
			if ((HouseClass *)u->House != this) continue;
			if (*u != o.UnitRole) continue;
			int dx = Cell_X(Coord_Cell(u->Coord)) - cx;
			int dy = Cell_Y(Coord_Cell(u->Coord)) - cy;
			int d  = dx*dx + dy*dy;
			if (d < exec_best) { exec_best = d; executor = u; }
		}
		if (executor == NULL) continue;  // no unit of that type available

		// Find nearest enemy target.
		TARGET enemy_target = TARGET_NONE;
		int exec_x = Cell_X(Coord_Cell(executor->Coord));
		int exec_y = Cell_Y(Coord_Cell(executor->Coord));
		int best_d = 0x7FFFFFFF;

		if (o.Action == LLMAdvice::TACTIC_ATTACK_BUILDING) {
			for (int bi = 0; bi < Buildings.Count(); bi++) {
				BuildingClass * b = Buildings.Ptr(bi);
				if (b == NULL || b->IsInLimbo || b->Strength <= 0) continue;
				if ((HouseClass *)b->House == this) continue;
				if ((HouseClass *)b->House != NULL && Is_Ally(b->House)) continue;
				if (*b->Class != o.TargetStruct) continue;
				int dx = Cell_X(Coord_Cell(b->Coord)) - exec_x;
				int dy = Cell_Y(Coord_Cell(b->Coord)) - exec_y;
				int d  = dx*dx + dy*dy;
				if (d < best_d) { best_d = d; enemy_target = b->As_Target(); }
			}
		} else if (o.Action == LLMAdvice::TACTIC_ATTACK_UNIT) {
			for (int ui = 0; ui < Units.Count(); ui++) {
				UnitClass * u = Units.Ptr(ui);
				if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
				if ((HouseClass *)u->House == this) continue;
				if ((HouseClass *)u->House != NULL && Is_Ally(u->House)) continue;
				if (*u != o.TargetUnit) continue;
				int dx = Cell_X(Coord_Cell(u->Coord)) - exec_x;
				int dy = Cell_Y(Coord_Cell(u->Coord)) - exec_y;
				int d  = dx*dx + dy*dy;
				if (d < best_d) { best_d = d; enemy_target = u->As_Target(); }
			}
		}
		if (!Target_Legal(enemy_target)) continue;

		executor->Assign_Target(enemy_target);
		executor->ArchiveTarget = enemy_target;
		executor->Assign_Destination(enemy_target);
		executor->Assign_Mission(MISSION_HUNT);
	}
}


/***********************************************************************************************
 * HouseClass::Enforce_Pursuit_Leash -- LLM-driven chase limiter.                                *
 *                                                                                               *
 *    Reads the per-house pursuit posture from the LLM advisor and clamps how far AI units can   *
 *    chase enemies from the house's base center:                                                *
 *      HOLD  -> any unit chasing anything is pulled back to guard.                              *
 *      LOCAL -> units with a target farther than ~8 cells from Center drop target + guard.      *
 *      FULL  -> no-op, original engine pursuit behavior.                                        *
 *    Default for houses the LLM hasn't advised yet is LOCAL (safe). Fires every ~1s per house.  *
 *=============================================================================================*/
void HouseClass::Enforce_Pursuit_Leash(void)
{
	if (IsHuman) return;
	if (Center == 0) return;

	// If the LLM authorized an attack, pursuit is forced FULL at the
	// parse level. But also bail here as a safety net — an attacking
	// house should NEVER have its units leashed.
	{
		LLMAdvice adv = LLMAdvisor_Snapshot_Advice(ID);
		if (adv.AttackNow && adv.ReceivedTickMs != 0 &&
		    (GetTickCount() - adv.ReceivedTickMs) < 45000) {
			return;
		}
	}

	AIPursuit posture = LLMAdvisor_Get_Pursuit(ID);
	if (posture == AIPURSUIT_FULL) return;   // no leash

	CELL base_cell = Coord_Cell(Center);

	// HOLD = 0 cell radius (any target pulled). LOCAL = 8 cells from base.
	int const leash_cells = (posture == AIPURSUIT_HOLD) ? 0 : 8;
	int const leash_sq    = leash_cells * leash_cells;

	for (int ui = 0; ui < Units.Count(); ui++) {
		UnitClass * u = Units.Ptr(ui);
		if (u == NULL || u->IsInLimbo) continue;
		if ((HouseClass *)u->House != this) continue;
		if (u->Strength <= 0) continue;
		if (*u == UNIT_HARVESTER || *u == UNIT_MCV) continue;
		if (u->TarCom == TARGET_NONE) continue;
		if (u->Mission != MISSION_HUNT && u->Mission != MISSION_ATTACK) continue;

		// Distance from *target* to base center — if the enemy has run
		// beyond the leash, abandon the chase and guard.
		COORDINATE tcoord = As_Coord(u->TarCom);
		if (tcoord == 0) continue;
		CELL tcell = Coord_Cell(tcoord);
		int dx = Cell_X(tcell) - Cell_X(base_cell);
		int dy = Cell_Y(tcell) - Cell_Y(base_cell);
		if (dx*dx + dy*dy <= leash_sq) continue;   // within leash, let it fight

		u->Assign_Target(TARGET_NONE);
		u->Assign_Mission(MISSION_GUARD_AREA);
	}

	for (int ii = 0; ii < Infantry.Count(); ii++) {
		InfantryClass * inf = Infantry.Ptr(ii);
		if (inf == NULL || inf->IsInLimbo) continue;
		if ((HouseClass *)inf->House != this) continue;
		if (inf->Strength <= 0) continue;
		// Skip specialists — they have their own protocols.
		if (*inf == INFANTRY_TANYA || *inf == INFANTRY_RENOVATOR ||
		    *inf == INFANTRY_SPY   || *inf == INFANTRY_THIEF ||
		    *inf == INFANTRY_MEDIC) continue;
#ifdef FIXIT_CSII
		if (*inf == INFANTRY_MECHANIC) continue;
#endif
		if (inf->TarCom == TARGET_NONE) continue;
		if (inf->Mission != MISSION_HUNT && inf->Mission != MISSION_ATTACK) continue;

		COORDINATE tcoord = As_Coord(inf->TarCom);
		if (tcoord == 0) continue;
		CELL tcell = Coord_Cell(tcoord);
		int dx = Cell_X(tcell) - Cell_X(base_cell);
		int dy = Cell_Y(tcell) - Cell_Y(base_cell);
		if (dx*dx + dy*dy <= leash_sq) continue;

		inf->Assign_Target(TARGET_NONE);
		inf->Assign_Mission(MISSION_GUARD_AREA);
	}
}


/***********************************************************************************************
 * HouseClass::Mechanic_Heal_Patrol -- Actively point idle mechanics at damaged vehicles.      *
 *                                                                                             *
 *    The engine's mechanic auto-heal only fires in MISSION_GUARD_AREA, but player-placed      *
 *    mechanics default to MISSION_GUARD (stand still, only target if something walks in       *
 *    range). This loop scans every mechanic owned by this house; if the mechanic is idle      *
 *    and a damaged friendly vehicle exists within 15 cells, assigns the vehicle as target +   *
 *    MISSION_ATTACK (which the heal logic treats as "heal"). Runs for BOTH human and AI       *
 *    houses — mechanic behaves like a medic for vehicles either way.                          *
 *=============================================================================================*/
#ifdef FIXIT_CSII
void HouseClass::Mechanic_Heal_Patrol(void)
{
	int const SCAN_RADIUS_CELLS = 15;
	int const SCAN_RADIUS_SQ    = SCAN_RADIUS_CELLS * SCAN_RADIUS_CELLS;

	for (int i = 0; i < Infantry.Count(); i++) {
		InfantryClass * mech = Infantry.Ptr(i);
		if (mech == NULL || mech->IsInLimbo) continue;
		if ((HouseClass *)mech->House != this) continue;
		if (*mech != INFANTRY_MECHANIC) continue;
		if (mech->Strength <= 0) continue;

		// Already doing something useful? Leave it alone.
		MissionType mm = mech->Mission;
		if (mm == MISSION_ATTACK || mm == MISSION_MOVE ||
		    mm == MISSION_ENTER  || mm == MISSION_UNLOAD) continue;

		// Find closest damaged friendly vehicle within scan radius.
		UnitClass * best = NULL;
		int best_dist_sq = SCAN_RADIUS_SQ + 1;
		for (int ui = 0; ui < Units.Count(); ui++) {
			UnitClass * u = Units.Ptr(ui);
			if (u == NULL || u->IsInLimbo) continue;
			if ((HouseClass *)u->House != this) continue;
			if (u->Strength <= 0) continue;
			// Skip harvesters / MCVs — not combat units worth heal cycles.
			if (*u == UNIT_HARVESTER || *u == UNIT_MCV) continue;
			// Only heal damaged (< full health).
			if (u->Health_Ratio() >= Rule.ConditionGreen) continue;
			int dx = Cell_X(Coord_Cell(u->Coord)) - Cell_X(Coord_Cell(mech->Coord));
			int dy = Cell_Y(Coord_Cell(u->Coord)) - Cell_Y(Coord_Cell(mech->Coord));
			int d2 = dx*dx + dy*dy;
			if (d2 > SCAN_RADIUS_SQ) continue;
			if (d2 < best_dist_sq) { best_dist_sq = d2; best = u; }
		}

		if (best != NULL) {
			mech->Assign_Target(best->As_Target());
			mech->Assign_Destination(best->As_Target());
			mech->Assign_Mission(MISSION_ATTACK);
		}
	}
}
#else
void HouseClass::Mechanic_Heal_Patrol(void) {}
#endif


/***********************************************************************************************
 * HouseClass::Try_Secret_Agent -- Covert Tanya + Phase Transport CY strike.                   *
 *                                                                                             *
 *    Allied-only protocol. Build a Tanya, build a Phase Transport, load Tanya into transport, *
 *    drive cloaked to enemy CY, unload, send Tanya at the CY. Runs as a slow state machine    *
 *    (per-house tick, ~5s cadence). Resets to NONE -> BUILDING -> LOADING -> TRANSITING ->    *
 *    UNLOADING -> ATTACKING -> COOLDOWN -> NONE.                                              *
 *=============================================================================================*/
void HouseClass::Try_Secret_Agent(void)
{
	if (IsHuman) return;

	// All factions: Tanya is unlocked for everyone in this mod. Delivery
	// is Phase Transport (Allied) or APC (Soviet fallback, no cloak but
	// carries infantry the same way). Required prereqs:
	//   - War Factory (transport)
	//   - Barracks or Tent (Tanya)
	// Tech center requirement dropped — was keeping the whole strategy
	// locked behind late-game builds that AIs rarely reach in this mod.
	if (BQuantity[STRUCT_WEAP] == 0) return;
	if (BQuantity[STRUCT_BARRACKS] == 0 && BQuantity[STRUCT_TENT] == 0) return;

	// Find our Tanya (any house-owned, alive). Returns NULL if none.
	auto find_tanya = [this]() -> InfantryClass * {
		for (int i = 0; i < Infantry.Count(); i++) {
			InfantryClass * inf = Infantry.Ptr(i);
			if (inf == NULL || inf->IsInLimbo) continue;
			if ((HouseClass *)inf->House != this) continue;
			if (*inf == INFANTRY_TANYA && inf->Strength > 0) return inf;
		}
		return NULL;
	};

	// Find a transport: Phase Transport (Allied cloaked) preferred.
	// Fall back to an empty APC for Soviet houses that can't build Phase.
	auto find_phase = [this]() -> UnitClass * {
#ifdef FIXIT_PHASETRANSPORT
		for (int i = 0; i < Units.Count(); i++) {
			UnitClass * u = Units.Ptr(i);
			if (u == NULL || u->IsInLimbo) continue;
			if ((HouseClass *)u->House != this) continue;
			if (*u == UNIT_PHASE && u->Strength > 0) return u;
		}
#endif
		// Fallback: empty APC can carry Tanya too (just not cloaked).
		for (int i = 0; i < Units.Count(); i++) {
			UnitClass * u = Units.Ptr(i);
			if (u == NULL || u->IsInLimbo) continue;
			if ((HouseClass *)u->House != this) continue;
			if (*u == UNIT_APC && u->Strength > 0 && !u->Is_Something_Attached()) return u;
		}
		return NULL;
	};

	// Find an enemy Construction Yard (highest-value strike target).
	auto find_enemy_cy = [this]() -> BuildingClass * {
		for (int i = 0; i < Buildings.Count(); i++) {
			BuildingClass * b = Buildings.Ptr(i);
			if (b == NULL || b->IsInLimbo || b->Strength <= 0) continue;
			if ((HouseClass *)b->House == this) continue;
			if ((HouseClass *)b->House != NULL && Is_Ally(b->House)) continue;
			if (*b->Class == STRUCT_CONST) return b;
		}
		return NULL;
	};

	InfantryClass * tanya = find_tanya();
	UnitClass     * phase = find_phase();

	switch (AISecretAgentPhase) {

		case SECRET_AGENT_NONE: {
			// PASSIVE BUILD-UP: keep Tanya + Phase Transport on the
			// roster regardless. Both queue when their build slot is
			// free and we have cash. They sit idle until a real combat
			// trigger fires the strike.
			// Only queue specialist units if they're actually BUILDABLE
			// (prereqs met). Was setting BuildInfantry/BuildUnit without
			// Can_Build checks, which wedged the slot forever when tech
			// wasn't there — AI_Unit's early-return saw a non-NONE
			// BuildUnit and never picked anything else. Bug hunted down
			// via WASHUMAN_DIAG showing BuildUnit=21 (Phase) stuck.
			if (tanya == NULL && BuildInfantry == INFANTRY_NONE) {
				InfantryTypeClass const * tt = &InfantryTypeClass::As_Reference(INFANTRY_TANYA);
				if (Can_Build(tt, ActLike) && Available_Money() >= 1500) {
					BuildInfantry = INFANTRY_TANYA;
				}
			}
			if (phase == NULL && BuildUnit == UNIT_NONE) {
#ifdef FIXIT_PHASETRANSPORT
				UnitTypeClass const * pt = &UnitTypeClass::As_Reference(UNIT_PHASE);
				if (Can_Build(pt, ActLike) && Available_Money() >= 1500) {
					BuildUnit = UNIT_PHASE;
				} else
#endif
				{
					// Soviet or any house without Phase tech: build an APC.
					UnitTypeClass const * apct = &UnitTypeClass::As_Reference(UNIT_APC);
					if (Can_Build(apct, ActLike) && Available_Money() >= 800) {
						BuildUnit = UNIT_APC;
					}
				}
			}
			// LAUNCH GATE: Fire the strike whenever we have the pieces
			// AND any enemy CY exists. Removed the STATE/Attack gating
			// that kept the strategy dormant for entire games — if we
			// built Tanya and a transport, the whole point is to use
			// them, not wait for our base to be attacked.
			if (tanya != NULL && phase != NULL && find_enemy_cy() != NULL) {
				AISecretAgentPhase = SECRET_AGENT_LOADING;
				AISecretAgentLastFrame = Frame;
			}
			break;
		}

		case SECRET_AGENT_LOADING: {
			if (tanya == NULL || phase == NULL) {
				// Lost one before loading completed. Restart.
				AISecretAgentPhase = SECRET_AGENT_NONE;
				return;
			}
			// Tanya already inside? (Phase has at least 1 passenger.)
			if (phase->Pip_Count() > 0) {
				AISecretAgentPhase = SECRET_AGENT_TRANSITING;
				AISecretAgentLastFrame = Frame;
				return;
			}
			// Order Tanya to enter the transport.
			tanya->Assign_Destination(phase->As_Target());
			tanya->Assign_Mission(MISSION_ENTER);
			// Stall guard: 30s without progress -> restart.
			if (Frame - AISecretAgentLastFrame > TICKS_PER_MINUTE / 2) {
				AISecretAgentPhase = SECRET_AGENT_NONE;
			}
			break;
		}

		case SECRET_AGENT_TRANSITING: {
			BuildingClass * cy = find_enemy_cy();
			if (cy == NULL || phase == NULL) {
				AISecretAgentPhase = SECRET_AGENT_COOLDOWN;
				AISecretAgentLastFrame = Frame;
				return;
			}
			// Drive cloaked to a cell next to the CY.
			COORDINATE ccoord = cy->Center_Coord();
			CELL ccell = Coord_Cell(ccoord);
			int dx = Cell_X(Coord_Cell(phase->Coord)) - Cell_X(ccell);
			int dy = Cell_Y(Coord_Cell(phase->Coord)) - Cell_Y(ccell);
			int dist_sq = dx*dx + dy*dy;
			if (dist_sq <= 9) {  // within 3 cells
				AISecretAgentPhase = SECRET_AGENT_UNLOADING;
				AISecretAgentLastFrame = Frame;
				return;
			}
			phase->Assign_Destination(cy->As_Target());
			phase->Assign_Mission(MISSION_MOVE);
			// Stall guard.
			if (Frame - AISecretAgentLastFrame > TICKS_PER_MINUTE * 3) {
				AISecretAgentPhase = SECRET_AGENT_COOLDOWN;
				AISecretAgentLastFrame = Frame;
			}
			break;
		}

		case SECRET_AGENT_UNLOADING: {
			if (phase == NULL) {
				AISecretAgentPhase = SECRET_AGENT_COOLDOWN;
				AISecretAgentLastFrame = Frame;
				return;
			}
			phase->Assign_Mission(MISSION_UNLOAD);
			if (phase->Pip_Count() == 0) {
				AISecretAgentPhase = SECRET_AGENT_ATTACKING;
				AISecretAgentLastFrame = Frame;
			}
			if (Frame - AISecretAgentLastFrame > TICKS_PER_MINUTE) {
				AISecretAgentPhase = SECRET_AGENT_ATTACKING;
				AISecretAgentLastFrame = Frame;
			}
			break;
		}

		case SECRET_AGENT_ATTACKING: {
			BuildingClass * cy = find_enemy_cy();
			InfantryClass * t = find_tanya();   // re-find post-unload
			if (t == NULL || cy == NULL) {
				AISecretAgentPhase = SECRET_AGENT_COOLDOWN;
				AISecretAgentLastFrame = Frame;
				return;
			}
			t->Assign_Target(cy->As_Target());
			t->Assign_Destination(cy->As_Target());
			t->Assign_Mission(MISSION_HUNT);
			// Mission ends when CY dies, Tanya dies, or 2 minutes pass.
			if (Frame - AISecretAgentLastFrame > TICKS_PER_MINUTE * 2) {
				AISecretAgentPhase = SECRET_AGENT_COOLDOWN;
				AISecretAgentLastFrame = Frame;
			}
			break;
		}

		case SECRET_AGENT_COOLDOWN: {
			// 5 minute cooldown before another secret-agent strike.
			if (Frame - AISecretAgentLastFrame > TICKS_PER_MINUTE * 5) {
				AISecretAgentPhase = SECRET_AGENT_NONE;
			}
			break;
		}
	}
}


/***********************************************************************************************
 * HouseClass::AI_Reactive_Defense -- Recall idle units when a friendly building is attacked.  *
 *                                                                                             *
 *    Scans for enemy units within 8 cells of any owned building. For each attacker found,     *
 *    pulls up to 4 idle armed friendly units/infantry within 20 cells and orders them to      *
 *    engage the attacker (TarCom + MISSION_HUNT). This makes the AI's base feel alive --      *
 *    when you raid them, defenders converge on the threat instead of standing idle on the     *
 *    perimeter.                                                                               *
 *=============================================================================================*/
void HouseClass::AI_Reactive_Defense(void)
{
	assert(Houses.ID(this) == ID);
	if (IsHuman) return;

	int const ATTACK_RADIUS  = CELL_LEPTON_W * 8;
	int const RECALL_RADIUS  = CELL_LEPTON_W * 20;
	int const MAX_DEFENDERS  = 4;

	for (int bi = 0; bi < Buildings.Count(); bi++) {
		BuildingClass const * b = Buildings.Ptr(bi);
		if (b == NULL || b->IsInLimbo || (HouseClass *)b->House != this || b->Strength <= 0) continue;

		COORDINATE bcoord = b->Center_Coord();

		// CY gets a much larger defender quota -- losing it ends the AI.
		int max_defenders_here = (*b == STRUCT_CONST) ? 10 : MAX_DEFENDERS;

		// Find an enemy attacker close to this building.
		TechnoClass * threat = NULL;

		for (int ui = 0; ui < Units.Count() && threat == NULL; ui++) {
			UnitClass * eu = Units.Ptr(ui);
			if (eu == NULL || eu->IsInLimbo || eu->Strength <= 0) continue;
			if (Is_Ally(eu)) continue;
			if (eu->Is_Cloaked(this)) continue;
			if (::Distance(bcoord, eu->Center_Coord()) <= ATTACK_RADIUS) threat = eu;
		}
		for (int ii = 0; ii < Infantry.Count() && threat == NULL; ii++) {
			InfantryClass * ei = Infantry.Ptr(ii);
			if (ei == NULL || ei->IsInLimbo || ei->Strength <= 0) continue;
			if (Is_Ally(ei)) continue;
			if (ei->Is_Cloaked(this)) continue;
			if (::Distance(bcoord, ei->Center_Coord()) <= ATTACK_RADIUS) threat = ei;
		}
		if (threat == NULL) continue;

		// Record attack pressure in the zone the threat is in.
		ZoneType tz = Which_Zone(threat->Center_Coord());
		if (tz != ZONE_NONE) {
			ZoneAttackPressure[tz] += 25;
			if (ZoneAttackPressure[tz] > 500) ZoneAttackPressure[tz] = 500;
		}

		TARGET threat_target = threat->As_Target();
		int defenders_assigned = 0;

		// Pull idle armed units within RECALL_RADIUS.
		for (int ui = 0; ui < Units.Count() && defenders_assigned < max_defenders_here; ui++) {
			UnitClass * du = Units.Ptr(ui);
			if (du == NULL || du->IsInLimbo || (HouseClass *)du->House != this || du->Strength <= 0) continue;
			if (*du == UNIT_HARVESTER || *du == UNIT_MCV) continue;
			if (!du->Is_Weapon_Equipped()) continue;
			if (du->Mission == MISSION_ATTACK || du->Mission == MISSION_HUNT) continue;
			if (Target_Legal(du->TarCom)) continue;
			if (::Distance(du->Center_Coord(), bcoord) > RECALL_RADIUS) continue;

			du->Assign_Target(threat_target);
			du->Assign_Mission(MISSION_HUNT);
			defenders_assigned++;
		}

		for (int ii = 0; ii < Infantry.Count() && defenders_assigned < max_defenders_here; ii++) {
			InfantryClass * di = Infantry.Ptr(ii);
			if (di == NULL || di->IsInLimbo || (HouseClass *)di->House != this || di->Strength <= 0) continue;
			if (!di->Is_Weapon_Equipped()) continue;
			if (di->Mission == MISSION_ATTACK || di->Mission == MISSION_HUNT) continue;
			if (Target_Legal(di->TarCom)) continue;
			if (::Distance(di->Center_Coord(), bcoord) > RECALL_RADIUS) continue;

			di->Assign_Target(threat_target);
			di->Assign_Mission(MISSION_HUNT);
			defenders_assigned++;
		}
	}
}


/***********************************************************************************************
 * HouseClass::AI_Air_Strike -- Send ready aircraft on attack runs proactively.                *
 *                                                                                             *
 *    Aircraft (helicopters/jets) sit idle on their pads until the attack timer fires. This    *
 *    pass keeps them productive: any owned, weapon-equipped aircraft that is alive and not    *
 *    already attacking gets sent against the current strategic target.                        *
 *=============================================================================================*/
void HouseClass::AI_Air_Strike(void)
{
	assert(Houses.ID(this) == ID);
	if (IsHuman) return;
	if (Aircraft.Count() == 0) return;

	TARGET strategic = TARGET_NONE;
	bool computed = false;

	for (int ai = 0; ai < Aircraft.Count(); ai++) {
		AircraftClass * a = Aircraft.Ptr(ai);
		if (a == NULL || a->IsInLimbo || (HouseClass *)a->House != this || a->Strength <= 0) continue;
		if (!a->Is_Weapon_Equipped()) continue;
		if (a->Ammo == 0) continue;        // out of ammo, must rearm
		if (a->Mission == MISSION_ATTACK || a->Mission == MISSION_HUNT) continue;
		if (Target_Legal(a->TarCom)) continue;

		if (!computed) {
			strategic = Choose_Strategic_Target();
			computed = true;
		}
		if (!Target_Legal(strategic)) return;

		a->Assign_Target(strategic);
		a->Assign_Mission(MISSION_ATTACK);
	}
}


void HouseClass::AI_Attack_Prep(void)
{
	assert(Houses.ID(this) == ID);
	// PROTOCOL DISABLED -- the 115% force-ratio + tech gating wasn't
	// behaving as intended; AI now uses its native attack timer only.
	return;

	if (IsHuman) return;
	if (Enemy == HOUSE_NONE) return;

	HouseClass const * enemy = HouseClass::As_Pointer(Enemy);
	if (enemy == NULL) return;

	int my_force    = (int)CurUnits + (int)CurInfantry;
	int enemy_force = (int)enemy->CurUnits + (int)enemy->CurInfantry;
	if (enemy_force < 3) return;  // enemy has almost nothing; regular timer is fine

	int threshold_attack = (enemy_force * 115) / 100;  // 1.15x
	int threshold_stuck  = (enemy_force *  80) / 100;  // 0.80x

	bool ready  = (my_force >= threshold_attack);
	bool stuck  = (my_force <  threshold_stuck);

	// Tech gate: do not launch the first attack wave until we have at
	// least a radar + tech center unless 15 minutes have elapsed (hard
	// cap so a crippled AI still does something).
	bool have_tech = (BQuantity[STRUCT_RADAR] > 0) &&
	                 (BQuantity[STRUCT_ADVANCED_TECH] > 0 || BQuantity[STRUCT_SOVIET_TECH] > 0);
	bool time_exempt = (Frame > (15 * TICKS_PER_MINUTE));
	if (!have_tech && !time_exempt) {
		ready = false;
	}

	if (stuck) {
		if (PrepStuckFrame == 0) {
			PrepStuckFrame = Frame;
		} else if ((Frame - PrepStuckFrame) > (5 * TICKS_PER_MINUTE)) {
			ready = true;   // 5 minutes behind -- launch anyway
		}
	} else {
		PrepStuckFrame = 0;
	}

	if (ready) {
		Attack = 0;         // AI_Attack will fire on the next tick
		PrepStuckFrame = 0;
	}
}


void HouseClass::AI(void)
{
	assert(Houses.ID(this) == ID);

	// Set PlayerPtr to be this house. ST - 8/7/2019 10:12AM
	Logic_Switch_Player_Context(this);

	/*
	**	If base building has been turned on by a trigger, then force the house to begin
	**	production and team creation as well. This is also true if the IQ is high enough to
	**	being base building.
	*/
	if (!IsHuman && (IsBaseBuilding || IQ >= Rule.IQProduction)) {
		IsBaseBuilding = true;
		IsStarted = true;
		IsAlerted = true;
	}

	// One-shot AI starting-credits bonus: +10000 on top of whatever the lobby
	// set (so a 10000-credit skirmish gives AI players 20000). Gated by a
	// flag so it only fires once per house.
	if (!IsHuman && !IsAIBoostedCredits) {
		IsAIBoostedCredits = true;
		Credits += 10000;
		Control.InitialCredits += 10000;
		VisibleCredits.Current = Credits;
		// First drip gift fires 5 game-minutes after match start.
		AINextCreditGiftFrame = (unsigned long)Frame + (5 * TICKS_PER_MINUTE);

	}

	// AI-ONLY MODE MCV DEPLOY — runs every tick (cheap — no-op if
	// already deployed) until the MCV is in flight or a CY exists.
	if (WasHuman && BQuantity[STRUCT_CONST] == 0 && UQuantity[UNIT_MCV] > 0) {
		for (int ui = 0; ui < Units.Count(); ui++) {
			UnitClass * u = Units.Ptr(ui);
			if (u == NULL || u->IsInLimbo) continue;
			if ((HouseClass *)u->House != this) continue;
			if (*u != UNIT_MCV) continue;
			if (u->Mission == MISSION_UNLOAD) continue;  // already deploying
			u->Assign_Mission(MISSION_GUARD);
			u->Assign_Target(TARGET_NONE);
			u->Assign_Destination(TARGET_NONE);
			u->Assign_Mission(MISSION_UNLOAD);
			u->Commence();
		}
	}

	// AI-ONLY DIAGNOSTIC — every ~10 game-seconds, dump what
	// AI_Building is seeing for hijacked houses so we can diagnose
	// why nothing is getting built. Shows whether Center is set,
	// what's queued, and cash state.
	if (WasHuman && (Frame % 150) == (unsigned)((ID + 50) % 150)) {
		LLMAdvisor_Log(
			"WASHUMAN_DIAG h=%d Frame=%lu Center=%s CurBldg=%d CurUnits=%d "
			"IsBaseBuilding=%d IsStarted=%d IsAlerted=%d "
			"BuildStructure=%d BuildUnit=%d credits=%ld MaxBld=%u MaxUnit=%u",
			(int)this->ID, (unsigned long)Frame,
			Center == 0 ? "UNSET" : "SET",
			(int)CurBuildings, (int)CurUnits,
			IsBaseBuilding ? 1 : 0, IsStarted ? 1 : 0, IsAlerted ? 1 : 0,
			(int)BuildStructure, (int)BuildUnit,
			(long)Credits,
			Control.MaxBuilding, Control.MaxUnit);
	}

	// Periodic credit drip: +5000 every 5 game minutes per AI house.
	// Keeps AI economies viable in long matches where harvesters are
	// getting harassed and refineries die. Per-house frame tracking so
	// no double-gifts.
	if (!IsHuman && AINextCreditGiftFrame > 0 && (unsigned long)Frame >= AINextCreditGiftFrame) {
		// Gift eligibility: must have at least 1 CY and 1 refinery still
		// standing. A house that lost both is already collapsing — a
		// gift just prolongs the zombie state. Reschedule the timer
		// either way so a house that rebuilds eligibility still gets
		// a future gift on the normal cadence.
		bool eligible = (BQuantity[STRUCT_CONST] > 0 && BQuantity[STRUCT_REFINERY] > 0);
		if (eligible) {
			Credits += 10000;
			VisibleCredits.Current = Credits;
		}
		AINextCreditGiftFrame = (unsigned long)Frame + (5 * TICKS_PER_MINUTE);
	}

	// AI-only: every ~20 seconds, sweep units idle near our production
	// buildings so stuck units don't jam factory/refinery exits. Staggered
	// by house ID so not every AI house runs on the same frame.
	if (!IsHuman && (Frame % 300) == (unsigned)(ID % 300)) {
		Super_Unstick();
	}

	// LLM strategic advisor — non-blocking, self-throttled to one publish
	// per ~90s real time across all AI houses. Cheap no-op otherwise.
	LLMAdvisor_Tick(this);

	// SECRET_AGENT protocol — Allied AIs run a covert Tanya + Phase
	// Transport CY strike on a slow state machine. Tick every ~5s
	// staggered by house ID.
	if (!IsHuman && (Frame % 75) == (unsigned)((ID + 30) % 75)) {
		Try_Secret_Agent();
	}

	// WHITE TOWEL — raise the surrender latch when position is hopeless.
	// Triggers: (1) LLM advice says SURRENDER explicitly, OR
	// (2) auto-detect: no CY AND (CurBuildings<=2 OR no WF AND no refinery).
	// Once latched, every ~5s Fire_Sale any remaining structures and
	// send every unit on MISSION_HUNT for a final charge.
	// 20 game-minute minimum before ANY surrender is allowed. Prevents
	// early-game fire-sale cascades where losing starting units triggers
	// the "no CY" auto-detect before the MCV even deploys.
	if (!IsHuman && !IsSurrendered && (unsigned long)Frame >= 18000 &&
	    (Frame % 75) == (unsigned)((ID + 50) % 75)) {
		bool auto_done = false;
		int armor_now = (int)CurUnits - (int)UQuantity[UNIT_HARVESTER] - (int)UQuantity[UNIT_MCV];
		if (BQuantity[STRUCT_CONST] == 0) {
			bool no_production = (BQuantity[STRUCT_WEAP] == 0 && BQuantity[STRUCT_TENT] == 0
			                       && BQuantity[STRUCT_BARRACKS] == 0);
			bool no_economy    = (BQuantity[STRUCT_REFINERY] == 0 && UQuantity[UNIT_HARVESTER] == 0);
			if (CurBuildings <= 2 || no_production || no_economy) {
				auto_done = true;
			}
		}
		bool llm_done = false;
		{
			LLMAdvice adv = LLMAdvisor_Snapshot_Advice(this->ID);
			if (adv.Strategy == AISTRAT_SURRENDER && adv.ReceivedTickMs != 0 &&
			    (GetTickCount() - adv.ReceivedTickMs) < 45000) {
				llm_done = true;
			}
		}
		if (auto_done || llm_done) {
			LLMAdvisor_Log("WHITE_TOWEL h=%d reason=%s bldgs=%d armor=%d CY=%d",
				ID, llm_done ? "LLM_SURRENDER" : "AUTO_HOPELESS",
				(int)CurBuildings, armor_now, (int)BQuantity[STRUCT_CONST]);
			IsSurrendered = true;
		}
	}

	// Execute surrender every tick while latched. Fire_Sale removes one
	// building per call; Do_All_To_Hunt sends every unit out to die.
	if (!IsHuman && IsSurrendered && (Frame % 75) == (unsigned)((ID + 10) % 75)) {
		if (CurBuildings > 0) Fire_Sale();
		Do_All_To_Hunt();
	}

	// MECHANIC HEAL PATROL — applies to BOTH human and AI houses.
	// Tick every ~3 seconds staggered by house ID so mechanics actively
	// seek damaged vehicles without the player needing to manually
	// guard-area them.
	if ((Frame % 45) == (unsigned)((ID + 15) % 45)) {
		Mechanic_Heal_Patrol();
	}

	// DON'T-CHASE PROTOCOL — when AI is low on combat units, recall
	// everyone to base. Stops the AI from feeding survivors into
	// pointless skirmishes when the army needs to rebuild. Tick every
	// ~4 seconds, staggered by house ID.
	if (!IsHuman && (Frame % 60) == (unsigned)((ID + 20) % 60)) {
		Recall_Scarce_Units();
	}

	// LLM-DRIVEN PURSUIT LEASH — clamp chase range to whatever posture
	// the advisor picked (HOLD / LOCAL / FULL). Runs every ~1s per house,
	// staggered by ID so not all houses hit the lists on the same frame.
	if (!IsHuman && (Frame % 15) == (unsigned)((ID + 7) % 15)) {
		Enforce_Pursuit_Leash();
	}

	// SLEDGEHAMMER AGGRESSION — if this AI house is hoarding massive
	// armor (>=30) and hasn't attacked in the last 60 game-seconds,
	// override the LLM's passive advice entirely: set PUSH_BUILDING +
	// AttackNow + FULL pursuit + reset the Attack timer so the wave
	// fires THIS tick. Last-resort breaker for when model defaults
	// lock a house into hoarding forever.
	if (!IsHuman && (Frame % 120) == (unsigned)((ID + 55) % 120)) {
		int armor_sh = (int)CurUnits
		             - (int)UQuantity[UNIT_HARVESTER]
		             - (int)UQuantity[UNIT_MCV];
		static unsigned long s_last_wave_frame[HOUSE_COUNT] = {0};
		// Treat any time Attack timer is ~60s+ past expiry as "not attacking".
		if (armor_sh >= 30) {
			unsigned long since = (unsigned long)Frame - s_last_wave_frame[ID];
			if (since > TICKS_PER_MINUTE) {
				LLMAdvice adv = LLMAdvisor_Snapshot_Advice(this->ID);
				bool passive = (adv.Strategy == AISTRAT_ARMY_BUILD ||
				                adv.Strategy == AISTRAT_GROW ||
				                adv.Strategy == AISTRAT_SIEGE_PREP ||
				                adv.Strategy == AISTRAT_DEFEND ||
				                adv.Strategy == AISTRAT_ABB ||
				                adv.Strategy == AISTRAT_NONE);
				if (passive) {
					LLMAdvisor_Log("SLEDGEHAMMER h=%d armor=%d — forcing PUSH_BUILDING wave",
						ID, armor_sh);
					LLMAdvisor_Force_Push(this->ID);
					Attack = 0;  // so Check_Attack returns URGENCY_CRITICAL immediately
					s_last_wave_frame[ID] = (unsigned long)Frame;
				}
			}
		}
	}

	// UNIT MISSION LOG — timestamped per-house dump of what the engine is
	// actually telling units to do. Fires every ~8s (120 frames) per house.
	// Writes to UNIT_MISSIONS.log next to the binary so we can correlate
	// LLM advice with actual unit commands and find conflicts.
	if (!IsHuman && (Frame % 120) == (unsigned)((ID + 40) % 120)) {
		static FILE * mission_fp = NULL;
		if (mission_fp == NULL) {
			mission_fp = fopen("UNIT_MISSIONS.log", "a");
		}
		if (mission_fp != NULL) {
			int armor = (int)CurUnits - (int)UQuantity[UNIT_HARVESTER] - (int)UQuantity[UNIT_MCV];
			LLMAdvice adv = LLMAdvisor_Snapshot_Advice(this->ID);
			AIPursuit pursuit = LLMAdvisor_Get_Pursuit(this->ID);
			char const * pname = "?";
			switch (pursuit) {
				case AIPURSUIT_HOLD: pname = "HOLD"; break;
				case AIPURSUIT_LOCAL: pname = "LOCAL"; break;
				case AIPURSUIT_FULL: pname = "FULL"; break;
				default: pname = "DEFAULT"; break;
			}

			fprintf(mission_fp, "[F%lu] h%d armor=%d pursuit=%s wave=%d\n",
				(unsigned long)Frame, ID, armor, pname, (int)AIWaveCountInCycle);

			int logged = 0;
			for (int ui = 0; ui < Units.Count() && logged < 20; ui++) {
				UnitClass * u = Units.Ptr(ui);
				if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
				if ((HouseClass *)u->House != this) continue;
				if (*u == UNIT_HARVESTER || *u == UNIT_MCV) continue;

				char const * mname = "?";
				switch (u->Mission) {
					case MISSION_GUARD:      mname = "GUARD"; break;
					case MISSION_GUARD_AREA: mname = "GUARD_AREA"; break;
					case MISSION_HUNT:       mname = "HUNT"; break;
					case MISSION_ATTACK:     mname = "ATTACK"; break;
					case MISSION_MOVE:       mname = "MOVE"; break;
					case MISSION_RETREAT:    mname = "RETREAT"; break;
					case MISSION_ENTER:      mname = "ENTER"; break;
					case MISSION_NONE:       mname = "NONE"; break;
					default:                 mname = "OTHER"; break;
				}
				CELL ucell = Coord_Cell(u->Coord);
				bool has_tar = (u->TarCom != TARGET_NONE);
				bool has_nav = (u->NavCom != TARGET_NONE);
				fprintf(mission_fp, "  u%d %s cell=%d mis=%s tar=%d nav=%d\n",
					ui, "UNIT", (int)ucell, mname, has_tar ? 1 : 0, has_nav ? 1 : 0);
				logged++;
			}
			fflush(mission_fp);
		}
	}

	// WEB STATS — write game_stats.json for the live dashboard. Only
	// one house triggers this (ID==13 is arbitrary — just ensures single
	// writer). Every ~4s real time.
	if (ID == 13 && (Frame % 60) == 0) {
		LLMAdvisor_Write_Web_Stats();
	}

	// HVT SNAP — units that killed their target and are sitting inside
	// enemy territory with nothing in their ring-scan range auto-retarget
	// to the nearest living enemy building. Stops the "attack, return,
	// try again" dance between waves. Fires every ~2s, staggered by ID.
	if (!IsHuman && (Frame % 30) == (unsigned)((ID + 17) % 30)) {
		Snap_To_Nearby_HVT();
	}

	// STUCK-UNIT DETECTOR — bookkeep Coord-vs-last-seen + idle filter so
	// the snapshot builder can publish a list of genuinely wedged units
	// to the LLM. Cheap per-unit; runs every ~1s.
	if (!IsHuman && (Frame % 15) == (unsigned)((ID + 11) % 15)) {
		Update_Stuck_Tracking();
	}
	// Apply whatever per-unit unstick actions the last LLM cycle returned.
	// Runs ~1s after the detector so the advisor has a chance to fill in.
	if (!IsHuman && (Frame % 60) == (unsigned)((ID + 30) % 60)) {
		Apply_Stuck_Actions();
	}

	// TACTICAL ORDERS — per-role unit dispatch from the LLM. Fires every
	// ~3s, staggered by ID. Quick enough that the LLM's intent reaches
	// real units within one cycle of its advice landing.
	if (!IsHuman && (Frame % 45) == (unsigned)((ID + 22) % 45)) {
		Apply_Tactical_Orders();
	}

	// STAGE_ATTACK — when LLM said "gather army at midpoint", this
	// runs every ~3s to (a) move combat units toward the rally and
	// (b) auto-promote to PUSH_BUILDING once critical mass has arrived.
	if (!IsHuman && (Frame % 45) == (unsigned)((ID + 33) % 45)) {
		LLMAdvice adv = LLMAdvisor_Snapshot_Advice(this->ID);
		if (adv.ReceivedTickMs != 0 &&
		    (GetTickCount() - adv.ReceivedTickMs) < 45000 &&
		    adv.Strategy == AISTRAT_STAGE_ATTACK) {
			Execute_Staging();
		}
	}

	// PER-HOUSE STATE SNAPSHOT — dumps unit/building counts to the log
	// every ~30 game-seconds so the human reviewer can correlate LLM
	// advice with actual game state. Staggered by ID.
	if (!IsHuman && (Frame % 450) == (unsigned)((ID + 100) % 450)) {
		int armor = (int)CurUnits - (int)UQuantity[UNIT_HARVESTER] - (int)UQuantity[UNIT_MCV];
		int defenses = (int)BQuantity[STRUCT_PILLBOX] + (int)BQuantity[STRUCT_CAMOPILLBOX]
		             + (int)BQuantity[STRUCT_TURRET]  + (int)BQuantity[STRUCT_FLAME_TURRET]
		             + (int)BQuantity[STRUCT_TESLA]
		             + (int)BQuantity[STRUCT_SAM]    + (int)BQuantity[STRUCT_AAGUN];
		LLMAdvice adv = LLMAdvisor_Snapshot_Advice(this->ID);
		char const * strat = "NONE";
		switch (adv.Strategy) {
			case AISTRAT_GROW:          strat = "GROW"; break;
			case AISTRAT_ARMY_BUILD:    strat = "ARMY_BUILD"; break;
			case AISTRAT_SIEGE_PREP:    strat = "SIEGE_PREP"; break;
			case AISTRAT_PUSH_BUILDING: strat = "PUSH_BUILDING"; break;
			case AISTRAT_PUSH_UNIT:     strat = "PUSH_UNIT"; break;
			case AISTRAT_DEFEND:        strat = "DEFEND"; break;
			case AISTRAT_ABB:           strat = "ABB"; break;
			default: break;
		}
		LLMAdvisor_Log(
			"STATE h=%d credits=%ld power=%d/%d armor=%d harv=%d inf=%d "
			"ref=%d wf=%d brx=%d tent=%d radar=%d tech=%d sovtech=%d "
			"mslo=%d iron=%d chrono=%d def=%d[pill=%d,camo=%d,turr=%d,flame=%d,tesla=%d,sam=%d,aa=%d] "
			"strat=%s wave=%d",
			(int)this->ID, (long)Credits, (int)Power, (int)Drain,
			armor,
			(int)UQuantity[UNIT_HARVESTER],
			(int)CurInfantry,
			(int)BQuantity[STRUCT_REFINERY],
			(int)BQuantity[STRUCT_WEAP],
			(int)BQuantity[STRUCT_BARRACKS],
			(int)BQuantity[STRUCT_TENT],
			(int)BQuantity[STRUCT_RADAR],
			(int)BQuantity[STRUCT_ADVANCED_TECH],
			(int)BQuantity[STRUCT_SOVIET_TECH],
			(int)BQuantity[STRUCT_MSLO],
			(int)BQuantity[STRUCT_IRON_CURTAIN],
			(int)BQuantity[STRUCT_CHRONOSPHERE],
			defenses,
			(int)BQuantity[STRUCT_PILLBOX],
			(int)BQuantity[STRUCT_CAMOPILLBOX],
			(int)BQuantity[STRUCT_TURRET],
			(int)BQuantity[STRUCT_FLAME_TURRET],
			(int)BQuantity[STRUCT_TESLA],
			(int)BQuantity[STRUCT_SAM],
			(int)BQuantity[STRUCT_AAGUN],
			strat, (int)AIWaveCountInCycle);
	}

	// On-screen notification when fresh advice arrives. Drain returns one
	// pending house at a time — loop until empty so a multi-AI cycle
	// surfaces every house's banner in the same tick.
	{
		char msg[160];
		while (LLMAdvisor_Drain_Notification(msg, sizeof(msg))) {
			Session.Messages.Add_Message(NULL, 0, msg, Session.ColorIdx,
				TPF_6PT_GRAD|TPF_USE_GRAD_PAL|TPF_FULLSHADOW,
				Rule.MessageDelay * TICKS_PER_MINUTE);
		}
	}

	// Harvester watchdog runs for ALL houses (human + AI). Same freeze
	// patterns affect both. Staggered by ID.
	if ((Frame % 300) == (unsigned)((ID + 100) % 300)) {
		Harvester_Watchdog();
	}

	// MCV waste cleanup (AI only, every ~30s): if AI has both a CY and
	// a spare MCV, blow up the MCV. The AI can't reliably find a deploy
	// spot near a crowded base, so it just twitches around. Killing it
	// frees the unit slot and stops the twitching.
	if (!IsHuman && (Frame % 450) == (unsigned)((ID + 200) % 450)) {
		if (BQuantity[STRUCT_CONST] > 0) {
			for (int ui = 0; ui < Units.Count(); ui++) {
				UnitClass * mcv = Units.Ptr(ui);
				if (mcv == NULL || mcv->IsInLimbo || (HouseClass *)mcv->House != this || mcv->Strength <= 0) continue;
				if (*mcv != UNIT_MCV) continue;
				int dmg = mcv->Strength;
				mcv->Take_Damage(dmg, 0, WARHEAD_HE, NULL, true);
			}
		}
	}

	// Radar anti-stealth runs for ALL houses (human + AI). Force enemy
	// cloaked units within 10 cells of one of our radars to uncloak.
	// Frequent (every ~2 sec) so a fast-moving Phase Transport gets caught.
	if ((Frame % 30) == (unsigned)((ID + 5) % 30)) {
		Radar_Reveal_Cloaks();
	}

	// TEST BUILD: reveal shroud for the human player at scenario start.
	// Frame resets to 0 each scenario so this self-triggers per game.
	if (this == PlayerPtr && Frame == 30) {
		for (CELL c = 0; c < MAP_CELL_TOTAL; c++) {
			if (Map.In_Radar(c)) {
				Map.Map_Cell(c, PlayerPtr);
			}
		}

		// Unlock Medic, Mechanic, and Phase Transport for all factions in
		// skirmish so the AI (and the player) can build them from any
		// barracks / war factory.
		long all_mask = HOUSEF_ALLIES | HOUSEF_SOVIET | HOUSEF_OTHERS;

		InfantryTypeClass * medic = (InfantryTypeClass *)&InfantryTypeClass::As_Reference(INFANTRY_MEDIC);
		medic->Ownable = all_mask;
		if ((int)medic->Level < 0) medic->Level = 1;

		// ION CANNON: rebuild the SPC_GPS SuperClass instance with a
		// recharge time = 1.5x the nuke recharge.
		int ion_recharge_ticks = (int)(TICKS_PER_MINUTE * Rule.NukeTime * 3 / 2);
		for (HousesType h = HOUSE_FIRST; h < HOUSE_COUNT; h++) {
			HouseClass * hp = HouseClass::As_Pointer(h);
			if (hp == NULL || !hp->IsActive) continue;
			new (&hp->SuperWeapon[SPC_GPS]) SuperClass(
				ion_recharge_ticks, false,
				VOX_NONE, VOX_NONE, VOX_NOT_READY, VOX_INSUFFICIENT_POWER);
		}

		// Boost sight range on defensive buildings so they can detect
		// cloaked units (Phase Transport) from further away.
		static StructType const _defenses[] = {
			STRUCT_PILLBOX, STRUCT_CAMOPILLBOX, STRUCT_TURRET,
			STRUCT_FLAME_TURRET, STRUCT_SAM, STRUCT_AAGUN, STRUCT_TESLA
		};
		for (int di = 0; di < (int)(sizeof(_defenses)/sizeof(_defenses[0])); di++) {
			BuildingTypeClass * dt = (BuildingTypeClass *)&BuildingTypeClass::As_Reference(_defenses[di]);
			if (dt->SightRange < 8) dt->SightRange = 8;
		}

		// Power Line outpost: repurpose Forward Command Post as a cheap
		// build-radius extender. $100, requires tech center, has wide
		// adjacency so the AI / player can chain bases outward.
		BuildingTypeClass * fcom = (BuildingTypeClass *)&BuildingTypeClass::As_Reference(STRUCT_FORWARD_COM);
		fcom->Ownable      = all_mask;
		fcom->Cost         = 100;
		fcom->Adjacent     = 6;                                          // wide build radius
		fcom->Prerequisite = STRUCTF_ADVANCED_TECH | STRUCTF_SOVIET_TECH;
		fcom->Level        = 5;

		// Tanya: keep her pistol (Colt45) as PRIMARY for anti-infantry,
		// but add the Dragon rocket launcher as SECONDARY for anti-armor /
		// anti-air. The engine's What_Weapon_Should_I_Use picks the right
		// weapon based on target type via Allowed_Threats. Also bump
		// Dragon's base damage to 1.5x (one-shot, idempotent across
		// scenario reloads via static guard); this also buffs E3 rocket
		// soldiers, which is fine.
		WeaponTypeClass * dragon = WeaponTypeClass::As_Pointer(WEAPON_DRAGON);
		WeaponTypeClass * pistol = WeaponTypeClass::As_Pointer(WEAPON_COLT45);
		if (dragon != NULL) {
			static bool dragon_buffed = false;
			if (!dragon_buffed) {
				dragon->Attack = (dragon->Attack * 3) / 2;
				dragon_buffed = true;
			}
			InfantryTypeClass * tanya = (InfantryTypeClass *)&InfantryTypeClass::As_Reference(INFANTRY_TANYA);
			if (pistol != NULL) tanya->PrimaryWeapon = pistol;
			tanya->SecondaryWeapon = dragon;
			tanya->Cost = 1500;
		}

#ifdef FIXIT_CSII
		InfantryTypeClass * mech = (InfantryTypeClass *)&InfantryTypeClass::As_Reference(INFANTRY_MECHANIC);
		mech->Ownable = all_mask;
		if ((int)mech->Level < 0) mech->Level = 1;
		// Mechanic scan range: was ~2 cells (tiny weapon range doubled).
		// Boost to 20 cells so mechanics actively seek out damaged
		// vehicles anywhere in the base instead of only repairing what
		// walks past them. Stored in leptons (256 per cell).
		mech->ThreatRange = CELL_LEPTON_W * 20;
		// Heal weapon range 1 cell -> 2 cells so mechanic doesn't have
		// to be LITERALLY touching the tank. GoodWrench weapon w/
		// Mechanical warhead is the mechanic's primary.
		WeaponTypeClass * wrench = WeaponTypeClass::As_Pointer(WEAPON_GOODWRENCH);
		if (wrench != NULL) {
			wrench->Range = CELL_LEPTON_W * 2;
		}

		// Allied tank rebalance — vanilla RA favors Soviet armor heavily
		// (Mammoth + Tesla + V2). Buff Allied options so AI Allied
		// houses can compete:
		//  - Medium Tank: HP 300 -> 400 (still less than Heavy/Mammoth)
		//  - Chrono Tank: cost 2400 -> 1800 (more often affordable)
		//  - Light Tank:  HP 300 -> 350 (slight resilience boost)
		{
			UnitTypeClass * mt2 = (UnitTypeClass *)&UnitTypeClass::As_Reference(UNIT_MTANK2);
			if (mt2->MaxStrength < 400) mt2->MaxStrength = 400;
			UnitTypeClass * lt  = (UnitTypeClass *)&UnitTypeClass::As_Reference(UNIT_LTANK);
			if (lt->MaxStrength < 350) lt->MaxStrength = 350;
#ifdef FIXIT_CSII
			UnitTypeClass * ct  = (UnitTypeClass *)&UnitTypeClass::As_Reference(UNIT_CHRONOTANK);
			if (ct->Cost > 1800) ct->Cost = 1800;
#endif
		}

#ifdef FIXIT_PHASETRANSPORT
		UnitTypeClass * phase = (UnitTypeClass *)&UnitTypeClass::As_Reference(UNIT_PHASE);
		phase->Ownable = all_mask;
		phase->Level = 5;            // tech requirement (war factory level)
		phase->Prerequisite = 0;     // no special building required

		// FACTION CROSSOVER — superweapons were asymmetric: only Soviets
		// could build Iron Curtain (which also gates the Ion Cannon in
		// this mod), giving them two superweapons vs Allies' one. Open
		// both Iron Curtain and Chronosphere to all factions, with
		// prereq = either tech center. Allies now get Iron Curtain +
		// Ion Cannon; Soviets get Chronosphere.
		{
			BuildingTypeClass * iron = (BuildingTypeClass *)&BuildingTypeClass::As_Reference(STRUCT_IRON_CURTAIN);
			iron->Ownable      = all_mask;
			iron->Prerequisite = STRUCTF_ADVANCED_TECH | STRUCTF_SOVIET_TECH;

			BuildingTypeClass * chrn = (BuildingTypeClass *)&BuildingTypeClass::As_Reference(STRUCT_CHRONOSPHERE);
			chrn->Ownable      = all_mask;
			chrn->Prerequisite = STRUCTF_ADVANCED_TECH | STRUCTF_SOVIET_TECH;
		}
		// Arm the Phase Transport with the Dragon rocket launcher --
		// gives it real combat punch (+1.5x rocket damage we already
		// applied), and ensures the top-3 armed-unit picker accepts it.
		phase->PrimaryWeapon = WeaponTypeClass::As_Pointer(WEAPON_DRAGON);
		phase->Cost = 1500;
#endif
#endif
	}

	// AI-only: every ~80 seconds, consider layered-defense and economic
	// rebalancing. Staggered by house ID.
	if (!IsHuman && (Frame % 1200) == (unsigned)(ID % 1200)) {
		AI_Rebalance();
	}

	// ATTACK_PREP_PROTOCOL: every ~20 seconds, evaluate force ratio vs
	// designated enemy and decide whether to launch or keep stockpiling.
	if (!IsHuman && (Frame % 300) == (unsigned)((ID + 150) % 300)) {
		AI_Attack_Prep();
	}

	// SQUAD_PROTOCOL disabled -- conflicting with geofence/jam breaker in
	// practice. Function AI_Squad_Up() is retained but unused for now.

	// DEMO_TRUCK_PROTOCOL: every ~8 seconds, send any owned demo trucks on
	// a suicide run at the enemy's highest-value building.
	if (!IsHuman && (Frame % 120) == (unsigned)((ID + 30) % 120)) {
		AI_Demo_Trucks();
	}

	// RECOVERY_PROTOCOL: if we lost all refineries and can't afford a new
	// one, liquidate buildings aggressively to fund a rebuild. Runs every
	// ~10 sec for fast economic recovery.
	if (!IsHuman && (Frame % 150) == (unsigned)((ID + 30) % 150)) {
		AI_Recovery();
	}

	// Decay zone attack pressure -- once per ~30 seconds, drop each
	// zone's pressure by 10% so old attacks fade.
	if ((Frame % 450) == (unsigned)((ID + 90) % 450)) {
		for (int z = 0; z < ZONE_COUNT; z++) {
			ZoneAttackPressure[z] = (ZoneAttackPressure[z] * 9) / 10;
		}
	}

	// REACTIVE_DEFENSE: every ~5 seconds, scan for enemies near our
	// buildings and recall idle defenders to engage.
	if (!IsHuman && (Frame % 75) == (unsigned)((ID + 15) % 75)) {
		AI_Reactive_Defense();
	}

	// AIR_STRIKE: every ~10 seconds, send any ready aircraft at the
	// current strategic target instead of letting them idle on the pad.
	if (!IsHuman && (Frame % 150) == (unsigned)((ID + 50) % 150)) {
		AI_Air_Strike();
	}

	// WHITE_FLAG / COLLAPSE_TRIGGER: forfeit by fire-sale when the house
	// is genuinely unrecoverable. Conditions (ALL must hold):
	//   - no money to rebuild anything ($400 floor)
	//   - no harvesters (no income coming)
	//   - no construction yard (can't build new structures)
	//   - no combat units (CurUnits minus harvesters/MCV — already 0 here
	//     since harvesters are 0 and MCV requires CY anyway, so we just
	//     check CurUnits == 0 and CurInfantry == 0)
	// Sells everything and sends any survivors hunting for a kill before
	// dying. The WF check was previously required but a house with WF and
	// nothing else is just as dead — removing it lets the AI concede
	// faster instead of dragging out a lost game.
	int combat_units = (int)CurUnits + (int)CurInfantry;
	if (!IsHuman && IsStarted && CurBuildings > 0 &&
	    UQuantity[UNIT_HARVESTER] == 0 &&
	    BQuantity[STRUCT_CONST] == 0 &&
	    combat_units == 0 &&
	    Available_Money() < 400) {
		Fire_Sale();
		Do_All_To_Hunt();
	}

	// TECH_RETIRE: once faction superweapons are built, the tech center
	// has served its prerequisite role and can be sold. Allies get MSLO +
	// Chronosphere; Soviets get MSLO + Iron Curtain. Only one of Chrono /
	// Iron exists per side, so accept either alongside the silo.
	if (!IsHuman && (Frame % 900) == (unsigned)(ID % 900)) {
		bool has_msl  = (BQuantity[STRUCT_MSLO] > 0);
		bool has_side = (BQuantity[STRUCT_CHRONOSPHERE] > 0 || BQuantity[STRUCT_IRON_CURTAIN] > 0);
		if (has_msl && has_side) {
			BuildingClass * t = Find_Building(STRUCT_ADVANCED_TECH);
			if (t == NULL) t = Find_Building(STRUCT_SOVIET_TECH);
			if (t != NULL) {
				t->IsSurvivorless = true;
				t->Sell_Back(1);
			}
		}
	}

	/*
	**	Check to see if the house wins.
	*/
	if (Session.Type == GAME_NORMAL && IsToWin && BorrowedTime == 0 && Blockage <= 0) {
		IsToWin = false;
		if (this == PlayerPtr) {
			PlayerWins = true;
		} else {
			PlayerLoses = true;
		}
	}

	/*
	**	Check to see if the house loses.
	*/
	if (Session.Type == GAME_NORMAL && IsToLose && BorrowedTime == 0) {
		IsToLose = false;
		if (this == PlayerPtr) {
			PlayerLoses = true;
		} else {
			PlayerWins = true;
		}
	}

	/*
	**	Check to see if all objects of this house should be blown up.
	*/
	if (IsToDie && BorrowedTime == 0) {
		IsToDie = false;
		Blowup_All();
		if (Session.Type == GAME_GLYPHX_MULTIPLAYER) {
			MPlayer_Defeated();
		}
	}

	/*
	**	Double check power values to correct illegal conditions. It is possible to
	**	get a power output of negative (one usually) as a result of damage sustained
	**	and the fixed point fractional math involved with power adjustments. If the
	**	power rating drops below zero, then make it zero.
	*/
	Power = max(Power, 0);
	Drain = max(Drain, 0);

	/*
	**	If the base has been alerted to the enemy and should be attacking, then
	**	see if the attack timer has expired. If it has, then create the attack
	**	teams.
	*/
	if (IsAlerted && AlertTime == 0) {

		/*
		**	Adjusted to reduce maximum number of teams created.
		*/
		int maxteams = Random_Pick(2, (int)(((Control.TechLevel-1)/3)+1));
		for (int index = 0; index < maxteams; index++) {
			TeamTypeClass const * ttype = Suggested_New_Team(true);
			if (ttype != NULL) {
				ScenarioInit++;
				ttype->Create_One_Of();
				ScenarioInit--;
			}
		}
		AlertTime = Rule.AutocreateTime * Random_Pick(TICKS_PER_MINUTE/2, TICKS_PER_MINUTE*2);
//		int mintime = Rule.AutocreateTime * (TICKS_PER_MINUTE/2);
//		int maxtime = Rule.AutocreateTime * (TICKS_PER_MINUTE*2);
//		AlertTime = Random_Pick(mintime, maxtime);
	}

	/*
	**	If this house's flag waypoint is a valid cell, see if there's
	**	someone sitting on it.  If so, make the scatter.
	*/
	if (FlagHome != 0 && (Frame % TICKS_PER_SECOND) == 0) {

		TechnoClass * techno = Map[FlagHome].Cell_Techno();
		if (techno != NULL) {
			bool moving = false;
			if (techno->Is_Foot()) {
				if (Target_Legal(((FootClass *)techno)->NavCom)) {
					moving = true;
				}
			}

			if (!moving) {
				techno->Scatter(0, true, true);
			}
		}
	}

	/*
	**	Create teams for this house if necessary.
	** (Use the same timer for some extra capture-the-flag logic.)
	*/
	if (!IsAlerted && !TeamTime) {

		TeamTypeClass const * ttype = Suggested_New_Team(false);
		if (ttype) {
			ttype->Create_One_Of();
		}

		TeamTime = Rule.TeamDelay * TICKS_PER_MINUTE;
	}

	/*
	**	If there is insufficient power, then all buildings that are above
	**	half strength take a little bit of damage.
	*/
	if (DamageTime == 0) {

		/*
		**	When the power is below required, then the buildings will take damage over
		**	time.
		*/
		if (Power_Fraction() < 1) {
			for (int index = 0; index < Buildings.Count(); index++) {
				BuildingClass & b = *Buildings.Ptr(index);

				if (b.House == this && b.Health_Ratio() > Rule.ConditionYellow) {
					// BG: Only damage buildings that require power, to keep the
					//     land mines from blowing up under low-power conditions
					if (b.Class->Drain) {
						int damage = 1;
						b.Take_Damage(damage, 0, WARHEAD_AP, 0);
					}
				}
			}
		}
		DamageTime = TICKS_PER_MINUTE * Rule.DamageDelay;
	}

	/*
	**	If there are no more buildings to sell, then automatically cancel the
	**	sell mode.
	*/
	if (PlayerPtr == this && !ActiveBScan && Map.IsSellMode) {
		Map.Sell_Mode_Control(0);
	}

	/*
	**	Various base conditions may be announced to the player. Typically, this would be
	**	low tiberium capacity or low power.
	*/
	if (PlayerPtr == this) {

		if (SpeakMaxedDelay == 0 && Available_Money() < 100 && UnitFactories+BuildingFactories+InfantryFactories > 0) {
			Speak(VOX_NEED_MO_MONEY);
			Map.Flash_Money();
			SpeakMaxedDelay = Options.Normalize_Delay(TICKS_PER_MINUTE * Rule.SpeakDelay);

			int text_id = TXT_INSUFFICIENT_FUNDS;
			char const * text = Text_String(TXT_INSUFFICIENT_FUNDS);
			if (text != NULL) {
				Session.Messages.Add_Message(NULL, text_id, text, PCOLOR_GREEN, TPF_6PT_GRAD | TPF_USE_GRAD_PAL | TPF_FULLSHADOW, Rule.MessageDelay * TICKS_PER_MINUTE);
			}
		}

		if (SpeakMaxedDelay == 0 && IsMaxedOut) {
			IsMaxedOut = false;
			if ((Capacity - Tiberium) < 300 && Capacity > 500 && (ActiveBScan & (STRUCTF_REFINERY | STRUCTF_CONST))) {
 				Speak(VOX_NEED_MO_CAPACITY);
				SpeakMaxedDelay = Options.Normalize_Delay(TICKS_PER_MINUTE * Rule.SpeakDelay);
			}
		}
		if (SpeakPowerDelay == 0 && Power_Fraction() < 1) {
			if (ActiveBScan & STRUCTF_CONST) {
				Speak(VOX_LOW_POWER);
				SpeakPowerDelay = Options.Normalize_Delay(TICKS_PER_MINUTE * Rule.SpeakDelay);
				Map.Flash_Power();

				int text_id = -1;
				char const * text = NULL;
				if (BQuantity[STRUCT_AAGUN] > 0) {
					text = Text_String(TXT_POWER_AAGUN);
					text_id = TXT_POWER_AAGUN;
				}
				if (BQuantity[STRUCT_TESLA] > 0) {
					text = Text_String(TXT_POWER_TESLA);
					text_id = TXT_POWER_TESLA;
				}
				if (text == NULL) {
					text = Text_String(TXT_LOW_POWER);
					text_id = TXT_LOW_POWER;
				}
				if (text != NULL) {
					Session.Messages.Add_Message(NULL, text_id, text, PCOLOR_GREEN, TPF_6PT_GRAD|TPF_USE_GRAD_PAL|TPF_FULLSHADOW, Rule.MessageDelay * TICKS_PER_MINUTE);
				}
			}
		}
	}

	/*
	**	If there is a flag associated with this house, then mark it to be
	**	redrawn.
	*/
	if (Target_Legal(FlagLocation)) {
		UnitClass * unit = As_Unit(FlagLocation);
		if (unit) {
			unit->Mark(MARK_CHANGE);
		} else {
			CELL cell = As_Cell(FlagLocation);
			Map[cell].Flag_Update();
			Map[cell].Redraw_Objects();
		}
	}

	bool is_time = false;

	/*
	**	Triggers are only checked every so often. If the trigger timer has expired,
	**	then set the trigger processing flag.
	*/
	if (TriggerTime == 0 || IsBuiltSomething) {
		is_time = true;
		TriggerTime = TICKS_PER_MINUTE/10;
		IsBuiltSomething = false;
	}

	/*
	**	Process any super weapon logic required.
	*/

	if (Session.Type != GAME_GLYPHX_MULTIPLAYER || !MPSuperWeaponDisable) {
		Super_Weapon_Handler();
	}

#ifdef FIXIT_VERSION_3			//	For endgame auto-sonar pulse.
	if( (Session.Type != GAME_NORMAL || !IsHuman) && Scen.AutoSonarTimer == 0 )
	{
		//	If house has nothing but subs left, do an automatic sonar pulse to reveal them.
		if( VQuantity[ VESSEL_SS ] > 0 )		//	Includes count of VESSEL_MISSILESUBs. ajw
		{
			int iCount = 0;
			int i;
			for( i = 0; i != STRUCT_COUNT-3; ++i )
			{
				iCount += BQuantity[ i ];
			}
			if( !iCount )
			{
				for( i = 0; i != UNIT_RA_COUNT-3; ++i )
				{
					iCount += UQuantity[ i ];
				}
				if( !iCount )
				{
					//	ajw - Found bug - house's civilians are not removed from IQuantity when they die.
					//	Workaround...
					for( i = 0; i <= INFANTRY_DOG; ++i )
					{
						iCount += IQuantity[ i ];
					}
					if( !iCount )
					{
						for( i = 0; i != AIRCRAFT_COUNT; ++i )
						{
							iCount += AQuantity[ i ];
						}
						if( !iCount )
						{
							for( i = 0; i != VESSEL_RA_COUNT; ++i )
							{
								if( i != VESSEL_SS )
									iCount += VQuantity[ i ];
							}
							if( !iCount )
							{
								//	Do the ping.
								for (int index = 0; index < Vessels.Count(); index++) {
									VesselClass * sub = Vessels.Ptr(index);
									if (*sub == VESSEL_SS || *sub == VESSEL_MISSILESUB) {
										sub->PulseCountDown = 15 * TICKS_PER_SECOND;
										sub->Do_Uncloak();
									}
								}
								bAutoSonarPulse = true;
							}
						}
					}
				}
			}
		}
	}
#endif

	if (Session.Type != GAME_NORMAL) {
		Check_Pertinent_Structures();
	}

	/*
	** Special win/lose check for multiplayer games; by-passes the
	** trigger system.  We must wait for non-zero frame, because init
	** may not properly set IScan etc for each house; you have to go
	** through each object's AI before it will be properly set.
	*/
	if (Session.Type != GAME_NORMAL && !IsDefeated &&
		!ActiveBScan && !ActiveAScan && !UScan && !ActiveIScan && !ActiveVScan && Frame > 0) {
		MPlayer_Defeated();
	}

	/*
	**	Try to spring all events attached to this house. The triggers will check
	**	for themselves if they actually need to be sprung or not.
	*/
	for (int index = 0; index < HouseTriggers[Class->House].Count(); index++) {
		if (HouseTriggers[Class->House][index]->Spring() && index > 0) {
			index--;
			continue;
		}
	}

	/*
	**	If a radar facility is not present, but the radar is active, then turn the radar off.
	**	The radar also is turned off when the power gets below 100% capacity.
	*/
	if (PlayerPtr == this) {
		bool jammed = true;

		/*
		** Find if there are any radar facilities, and if they're jammed or not
		*/

		if (IsGPSActive) {
			jammed = false;
		} else {
			for (int index = 0; index < Buildings.Count(); index++) {
				BuildingClass * building = Buildings.Ptr(index);
#ifdef FIXIT_RADAR_JAMMED
				if (building != NULL && !building->IsInLimbo && building->House == PlayerPtr) {
#else
				if (building && building->House == PlayerPtr) {
#endif
					if (*building == STRUCT_RADAR /* || *building == STRUCT_EYE */) {
						if (!building->IsJammed) {
							jammed = false;
							break;
						}
					}
				}
			}
		}

		Map.Set_Jammed(this, jammed);
// Need to add in here where we activate it when only GPS is active.
		if (Map.Is_Radar_Active()) {
			if (ActiveBScan & STRUCTF_RADAR) {
				if (Power_Fraction() < 1 && !IsGPSActive) {
					Map.Radar_Activate(0);
				}
			} else {
				if (!IsGPSActive) {
					Map.Radar_Activate(0);
				}
			}

		} else {
			if (IsGPSActive || (ActiveBScan & STRUCTF_RADAR)) {
				if (Power_Fraction() >= 1 || IsGPSActive) {
					Map.Radar_Activate(1);
				}
			} else {
				if (Map.Is_Radar_Existing()) {
					Map.Radar_Activate(4);
				}
			}
		}
		if (!IsGPSActive && !(ActiveBScan & STRUCTF_RADAR)) {
			Radar = RADAR_NONE;
		} else {
			Radar = (Map.Is_Radar_Active() || Map.Is_Radar_Activating()) ? RADAR_ON : RADAR_OFF;
		}
	}

	VisibleCredits.AI(false, this, true);

	/*
	**	Perform any expert system AI processing.
	*/
	if (IsBaseBuilding && AITimer == 0) {
		AITimer = Expert_AI();
	}

	if (!IsBaseBuilding && State == STATE_ENDGAME) {
		Fire_Sale();
		Do_All_To_Hunt();
	}

	AI_Building();
	AI_Unit();
	AI_Vessel();
	AI_Infantry();
	AI_Aircraft();


	/*
	**	If the production possibilities need to be recalculated, then do so now. This must
	**	occur after the scan bits have been properly updated.
	*/
	if (PlayerPtr == this && IsRecalcNeeded) {
		IsRecalcNeeded = false;
		Map.Recalc();

		/*
		**	This placement might affect any prerequisite requirements for construction
		**	lists. Update the buildable options accordingly.
		*/
		for (int index = 0; index < Buildings.Count(); index++) {
			BuildingClass * building = Buildings.Ptr(index);
			if (building && building->Strength > 0 && building->Owner() == Class->House && building->Mission != MISSION_DECONSTRUCTION && building->MissionQueue != MISSION_DECONSTRUCTION) {

				if (PlayerPtr == building->House) {
					building->Update_Buildables();
				}
			}
		}

		Recalculate_Placement_Distances();
		Check_Pertinent_Structures();
	}

	/*
	** See if it's time to re-set the can-repair flag
	*/
	if (DidRepair && RepairTimer == 0) {
		DidRepair = false;
	}

	if (this == PlayerPtr && IsToLook) {
		IsToLook = false;
		Map.All_To_Look(PlayerPtr);
	}
}

/***********************************************************************************************
 * HouseClass::Super_Weapon_Handler -- Handles the super weapon charge and discharge logic.    *
 *                                                                                             *
 *    This handles any super weapons assigned to this house. It also performs any necessary    *
 *    maintenance that the super weapons require.                                              *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/17/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Super_Weapon_Handler(void)
{
	/*
	**	Perform all super weapon AI processing. This just checks to see if
	**	the graphic needs changing for the special weapon and updates the
	**	sidebar as necessary.
	*/
	for (SpecialWeaponType special = SPC_FIRST; special < SPC_COUNT; special++) {
		SuperClass * super = &SuperWeapon[special];

		if (super->Is_Present()) {

			/*
			**	Perform any charge-up logic for the super weapon. If the super
			**	weapon is owned by the player and a graphic change is detected, then
			**	flag the sidebar to be redrawn so the player will see the change.
			*/
			if (super->AI(this == PlayerPtr)) {
				if (this == PlayerPtr) Map.Column[1].Flag_To_Redraw();
			}

			/*
			**	Repeating super weapons that require power will be suspended if there
			**	is insufficient power available.
			*/
			if (!super->Is_Ready() && super->Is_Powered() && !super->Is_One_Time()) {
				super->Suspend(Power_Fraction() < 1);
			}
		}
	}

	/*
	** Check to see if they have launched the GPS, but subsequently lost their
	** tech center.  If so, remove the GPS, and shroud the map.
	*/
	if (IsGPSActive && !(ActiveBScan & STRUCTF_ADVANCED_TECH) ) {
		IsGPSActive = false;

		/*
		** Updated for client/server multiplayer. ST  - 8/12/2019 11:32AM
		*/
		if (Session.Type != GAME_GLYPHX_MULTIPLAYER) {
			if (IsPlayerControl) {
				Map.Shroud_The_Map(PlayerPtr);
			}
		
		} else {
			
			if (IsHuman) {
				Map.Shroud_The_Map(this);
			}
		}	
	}

	/*
	**	Check to see if the GPS Satellite should be removed from the sidebar
	**	because of outside circumstances. The advanced technology facility
	**	being destroyed is a good example of this.  Having fired the satellite
	** is another good example, because it's a one-shot item.
	*/
	/*
	** ION CANNON (repurposed GPS slot) -- requires Iron Curtain built.
	** Auto-fires for AI; click-target for the human player. If the
	** Iron Curtain is destroyed, remove the ability.
	*/
	if (BQuantity[STRUCT_IRON_CURTAIN] == 0 && SuperWeapon[SPC_GPS].Is_Present()) {
		SuperWeapon[SPC_GPS].Remove();
		if (this == PlayerPtr) Map.Column[1].Flag_To_Redraw();
		IsRecalcNeeded = true;
	}
	if (!IsDefeated && BQuantity[STRUCT_IRON_CURTAIN] > 0) {
		if (!SuperWeapon[SPC_GPS].Is_Present()) {
			SuperWeapon[SPC_GPS].Enable(false, this == PlayerPtr, false);
			if (Session.Type == GAME_GLYPHX_MULTIPLAYER) {
				if (IsHuman) Sidebar_Glyphx_Add(RTTI_SPECIAL, SPC_GPS, this);
			} else if (this == PlayerPtr) {
				Map.Add(RTTI_SPECIAL, SPC_GPS);
				Map.Column[1].Flag_To_Redraw();
			}
		}

		// Auto-fire ONLY for AI houses. Human player gets the click-
		// target sidebar icon (handled via SPC_GPS in Place_Special_Blast
		// + cursor + click hooks in DISPLAY.CPP).
		if (!IsHuman && SuperWeapon[SPC_GPS].Is_Ready()) {
			TARGET strike_target = Choose_Strategic_Target();
			if (Target_Legal(strike_target)) {
				LLMAdvisor_Log("ION_CANNON_FIRE h=%d firing at target", ID);
				COORDINATE strike_coord = ::As_Coord(strike_target);
				CELL strike_cell = Coord_Cell(strike_coord);

				// Procedural beam: spawn a vertical column of fire
				// animations descending toward the target, then a final
				// impact blast. Looks like a sustained energy strike.
				// ION CANNON beam: tesla electrocution effect at the
				// impact (vertical lightning bolt) plus an atom-blast
				// impact, plus stacked muzzle flashes around the cell.
				new AnimClass(ANIM_ELECT_DIE, strike_coord);
				new AnimClass(ANIM_ATOM_BLAST, strike_coord);
				for (int step = 0; step < 3; step++) {
					COORDINATE c = Coord_Scatter(strike_coord, CELL_LEPTON_W, true);
					new AnimClass(ANIM_MUZZLE_FLASH, c);
				}

				// Heavy single-cell HE damage.
				Explosion_Damage(strike_coord, 400, NULL, WARHEAD_HE);

				// Reveal the impact area.
				Map.Sight_From(strike_cell, 6, this, false);
				// Ion cannon sound: tesla zap (the beam) + a long muffled
				// kaboom (the impact).
				Sound_Effect(VOC_TESLA_ZAP, strike_coord);
				Sound_Effect(VOC_KABOOM1, strike_coord);

				SuperWeapon[SPC_GPS].Discharged(this == PlayerPtr);
				IsRecalcNeeded = true;
			}
		}
	}

	/*
	**	Check to see if the chronosphere should be removed from the sidebar
	**	because of outside circumstances. The chronosphere facility
	**	being destroyed is a good example of this.
	*/
	if (SuperWeapon[SPC_CHRONOSPHERE].Is_Present()) {
		if ( (!(ActiveBScan & STRUCTF_CHRONOSPHERE) && !SuperWeapon[SPC_CHRONOSPHERE].Is_One_Time()) || IsDefeated) {

			/*
			**	Remove the chronosphere when there is no chronosphere facility.
			**	Note that this will not remove the one time created chronosphere.
			*/
			if (SuperWeapon[SPC_CHRONOSPHERE].Remove()) {
				if (this == PlayerPtr) {
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
					if (Map.IsTargettingMode == SPC_CHRONOSPHERE || Map.IsTargettingMode == SPC_CHRONO2) {
						if (Map.IsTargettingMode == SPC_CHRONO2) {
							TechnoClass * tech = (TechnoClass *)::As_Object(UnitToTeleport);
							if (tech && tech->IsActive && tech->What_Am_I() == RTTI_UNIT && *(UnitClass *)tech == UNIT_CHRONOTANK) {
							} else {
								 Map.IsTargettingMode = SPC_NONE;
							}
						} else {
							Map.IsTargettingMode = SPC_NONE;
						}
					}
#else
					if (Map.IsTargettingMode == SPC_CHRONOSPHERE ||
						 Map.IsTargettingMode == SPC_CHRONO2) {
						 Map.IsTargettingMode = SPC_NONE;
					}
#endif
					Map.Column[1].Flag_To_Redraw();
				}
				IsRecalcNeeded = true;
			}
		} else {
			/*
			**	Allow the AI to fire the Chronosphere offensively (teleport
			**	a Cruiser or Missile Sub into firing range of an enemy
			**	coast). Ported from AI-Boost2.
			*/
			if (SuperWeapon[SPC_CHRONOSPHERE].Is_Ready() && !IsHuman) {
				Special_Weapon_AI(SPC_CHRONOSPHERE);
			}
		}
	} else {
		/*
		**	If there is no chronosphere present, but there is a chronosphere
		**	facility available, then make the chronosphere available as well.
		*/
		if ((ActiveBScan & STRUCTF_CHRONOSPHERE) &&
//			(ActLike == HOUSE_GOOD || Session.Type != GAME_NORMAL) &&
			(unsigned)Control.TechLevel >= BuildingTypeClass::As_Reference(STRUCT_CHRONOSPHERE).Level &&
//			Control.TechLevel >= Rule.ChronoTechLevel &&
			(IsHuman || IQ >= Rule.IQSuperWeapons)) {

			SuperWeapon[SPC_CHRONOSPHERE].Enable(false, this == PlayerPtr, IsHuman ? (Power_Fraction() < 1) : false);

			/*
			**	Flag the sidebar to be redrawn if necessary.
			*/
			// Add to Glyphx multiplayer sidebar. ST - 8/7/2019 10:13AM
			if (Session.Type == GAME_GLYPHX_MULTIPLAYER) {
				if (IsHuman) {
					Sidebar_Glyphx_Add(RTTI_SPECIAL, SPC_CHRONOSPHERE, this);
				}
			} else {
				if (this == PlayerPtr) {
					Map.Add(RTTI_SPECIAL, SPC_CHRONOSPHERE);
					Map.Column[1].Flag_To_Redraw();
				}
			}
		}
	}

	/*
	**	Check to see if the iron curtain should be removed from the sidebar
	**	because of outside circumstances. The iron curtain facility
	**	being destroyed is a good example of this.
	*/
	if (SuperWeapon[SPC_IRON_CURTAIN].Is_Present()) {
		if ( (!(ActiveBScan & STRUCTF_IRON_CURTAIN) && !SuperWeapon[SPC_IRON_CURTAIN].Is_One_Time())  || IsDefeated) {

			/*
			**	Remove the iron curtain when there is no iron curtain facility.
			**	Note that this will not remove the one time created iron curtain.
			*/
			if (SuperWeapon[SPC_IRON_CURTAIN].Remove()) {
				if (this == PlayerPtr) {
					if (Map.IsTargettingMode == SPC_IRON_CURTAIN) {
						 Map.IsTargettingMode = SPC_NONE;
					}
					Map.Column[1].Flag_To_Redraw();
				}
				IsRecalcNeeded = true;
			}
		} else {
			/*
			**	Allow the AI to fire the Iron Curtain defensively on its own
			**	MCV or a damaged key structure. Ported from AI-Boost2.
			*/
			if (SuperWeapon[SPC_IRON_CURTAIN].Is_Ready() && !IsHuman) {
				Special_Weapon_AI(SPC_IRON_CURTAIN);
			}
		}
	} else {
		/*
		**	If there is no iron curtain present, but there is an iron curtain
		**	facility available, then make the iron curtain available as well.
		*/
		if ((ActiveBScan & STRUCTF_IRON_CURTAIN) &&
			(ActLike == HOUSE_USSR || ActLike == HOUSE_UKRAINE || Session.Type != GAME_NORMAL) &&
			(IsHuman || IQ >= Rule.IQSuperWeapons)) {

			SuperWeapon[SPC_IRON_CURTAIN].Enable(false, this == PlayerPtr, IsHuman ? (Power_Fraction() < 1) : false);

			/*
			**	Flag the sidebar to be redrawn if necessary.
			*/
			// Add to Glyphx multiplayer sidebar. ST - 8/7/2019 10:13AM
			if (Session.Type == GAME_GLYPHX_MULTIPLAYER) {
				if (IsHuman) {
					Sidebar_Glyphx_Add(RTTI_SPECIAL, SPC_IRON_CURTAIN, this);
				}
			} else {
				if (this == PlayerPtr) {
					Map.Add(RTTI_SPECIAL, SPC_IRON_CURTAIN);
					Map.Column[1].Flag_To_Redraw();
				}
			}
		}
	}

	/*
	**	Check to see if the sonar pulse should be removed from the sidebar
	**	because of outside circumstances. The spied-upon enemy sub pen
	**	being destroyed is a good example of this.
	*/
	if (SuperWeapon[SPC_SONAR_PULSE].Is_Present()) {
		int usspy = 1 << (Class->House);
		bool present = false;
		bool powered = false;
		for (int q = 0; q < Buildings.Count() && !powered; q++) {
			BuildingClass * bldg = Buildings.Ptr(q);
			if ((*bldg == STRUCT_SUB_PEN) && (bldg->House->Class->House != Class->House) && (bldg->Spied_By() & usspy) ) {
				present = true;
				powered = !(bldg->House->Power_Fraction() < 1);
			}
		}
		if ( (!present && !SuperWeapon[SPC_SONAR_PULSE].Is_One_Time())  || IsDefeated) {

			/*
			**	Remove the sonar pulse when there is no spied-upon enemy sub pen.
			**	Note that this will not remove the one time created sonar pulse.
			*/
			if (SuperWeapon[SPC_SONAR_PULSE].Remove()) {
				if (this == PlayerPtr) Map.Column[1].Flag_To_Redraw();
				IsRecalcNeeded = true;
			}
		}
	}

	/*
	**	Check to see if the nuclear weapon should be removed from the sidebar
	**	because of outside circumstances. The missile silos
	**	being destroyed is a good example of this.
	*/
	if (SuperWeapon[SPC_NUCLEAR_BOMB].Is_Present()) {
		if ( (!(ActiveBScan & STRUCTF_MSLO) && !SuperWeapon[SPC_NUCLEAR_BOMB].Is_One_Time()) || IsDefeated) {

			/*
			**	Remove the nuke when there is no missile silo.
			**	Note that this will not remove the one time created nuke.
			*/
			if (SuperWeapon[SPC_NUCLEAR_BOMB].Remove()) {
				if (this == PlayerPtr) {
					if (Map.IsTargettingMode == SPC_NUCLEAR_BOMB) {
						 Map.IsTargettingMode = SPC_NONE;
					}
					Map.Column[1].Flag_To_Redraw();
				}
				IsRecalcNeeded = true;
			}
		} else {
			/*
			**	Allow the computer to fire the nuclear weapon when the weapon is
			**	ready and the owner is the computer.
			*/
			if (SuperWeapon[SPC_NUCLEAR_BOMB].Is_Ready() && !IsHuman) {
				LLMAdvisor_Log("NUKE_FIRE h=%d firing nuclear bomb", ID);
				Special_Weapon_AI(SPC_NUCLEAR_BOMB);
			}
		}

	} else {
		/*
		**	If there is no nuclear missile present, but there is a missile
		**	silo available, then make the missile available as well.
		*/
		if ((ActiveBScan & STRUCTF_MSLO) &&
			((ActLike != HOUSE_USSR && ActLike != HOUSE_UKRAINE) || Session.Type != GAME_NORMAL) &&
			(IsHuman || IQ >= Rule.IQSuperWeapons)) {

			// AI nukes: never suspend on low power. Brownouts are frequent
			// for AI bases and were freezing the 14-minute cooldown. Human
			// nukes still respect power (third arg only applies to IsHuman).
			bool suspend_nuke = IsHuman ? (Power_Fraction() < 1) : false;
			SuperWeapon[SPC_NUCLEAR_BOMB].Enable(false, this == PlayerPtr, suspend_nuke);

			/*
			**	Flag the sidebar to be redrawn if necessary.
			*/
			// Add to Glyphx multiplayer sidebar. ST - 8/7/2019 10:13AM
			if (Session.Type == GAME_GLYPHX_MULTIPLAYER) {
				if (IsHuman) {
					Sidebar_Glyphx_Add(RTTI_SPECIAL, SPC_NUCLEAR_BOMB, this);
				}
			} else {
				if (this == PlayerPtr) {
					Map.Add(RTTI_SPECIAL, SPC_NUCLEAR_BOMB);
					Map.Column[1].Flag_To_Redraw();
				}
			}
		}
	}


	if (SuperWeapon[SPC_SPY_MISSION].Is_Present()) {
		if ((ActiveBScan & STRUCTF_AIRSTRIP) == 0) {
			if (SuperWeapon[SPC_SPY_MISSION].Remove()) {
				if (this == PlayerPtr) Map.Column[1].Flag_To_Redraw();
				IsRecalcNeeded = true;
			}
		} else {
			if (this == PlayerPtr && !SuperWeapon[SPC_SPY_MISSION].Is_Ready()) {
				Map.Column[1].Flag_To_Redraw();
			}
			if (SuperWeapon[SPC_SPY_MISSION].Is_Ready() && !IsHuman) {
				Special_Weapon_AI(SPC_SPY_MISSION);
			}
		}
	} else {
		if ((ActiveBScan & STRUCTF_AIRSTRIP) != 0 && !Scen.IsNoSpyPlane && Control.TechLevel >= Rule.SpyPlaneTechLevel) {
			SuperWeapon[SPC_SPY_MISSION].Enable(false, this == PlayerPtr, false);
			// Add to Glyphx multiplayer sidebar. ST - 8/7/2019 10:13AM
			if (Session.Type == GAME_GLYPHX_MULTIPLAYER) {
				if (IsHuman) {
					Sidebar_Glyphx_Add(RTTI_SPECIAL, SPC_SPY_MISSION, this);
				}
			} else {
				if (this == PlayerPtr) {
					Map.Add(RTTI_SPECIAL, SPC_SPY_MISSION);
					Map.Column[1].Flag_To_Redraw();
				}
			}
		}
	}

	if (SuperWeapon[SPC_PARA_BOMB].Is_Present()) {
		if ((ActiveBScan & STRUCTF_AIRSTRIP) == 0) {
			if (SuperWeapon[SPC_PARA_BOMB].Remove()) {
				if (this == PlayerPtr) Map.Column[1].Flag_To_Redraw();
				IsRecalcNeeded = true;
			}
		} else {
			if (SuperWeapon[SPC_PARA_BOMB].Is_Ready() && !IsHuman) {
				Special_Weapon_AI(SPC_PARA_BOMB);
			}
		}
	} else {
		if ((ActiveBScan & STRUCTF_AIRSTRIP) != 0 && Control.TechLevel >= Rule.ParaBombTechLevel && Session.Type == GAME_NORMAL) {
			SuperWeapon[SPC_PARA_BOMB].Enable(false, this == PlayerPtr, false);
			// Add to Glyphx multiplayer sidebar. ST - 8/7/2019 10:13AM
			if (Session.Type == GAME_GLYPHX_MULTIPLAYER) {
				if (IsHuman) {
					Sidebar_Glyphx_Add(RTTI_SPECIAL, SPC_PARA_BOMB, this);
				}
			} else {
				if (this == PlayerPtr) {
					Map.Add(RTTI_SPECIAL, SPC_PARA_BOMB);
					Map.Column[1].Flag_To_Redraw();
				}
			}
		}
	}

	if (SuperWeapon[SPC_PARA_INFANTRY].Is_Present()) {
		if ((ActiveBScan & STRUCTF_AIRSTRIP) == 0) {
			if (SuperWeapon[SPC_PARA_INFANTRY].Remove()) {
				if (this == PlayerPtr) Map.Column[1].Flag_To_Redraw();
				IsRecalcNeeded = true;
			}
		} else {
			if (SuperWeapon[SPC_PARA_INFANTRY].Is_Ready() && !IsHuman) {
				Special_Weapon_AI(SPC_PARA_INFANTRY);
			}
		}
	} else {
		if ((ActiveBScan & STRUCTF_AIRSTRIP) != 0 && Control.TechLevel >= Rule.ParaInfantryTechLevel) {
			SuperWeapon[SPC_PARA_INFANTRY].Enable(false, this == PlayerPtr, false);
			// Add to Glyphx multiplayer sidebar. ST - 8/7/2019 10:13AM
			if (Session.Type == GAME_GLYPHX_MULTIPLAYER) {
				if (IsHuman) {
					Sidebar_Glyphx_Add(RTTI_SPECIAL, SPC_PARA_INFANTRY, this);
				}
			} else {
				if (this == PlayerPtr) {
					Map.Add(RTTI_SPECIAL, SPC_PARA_INFANTRY);
					Map.Column[1].Flag_To_Redraw();
				}
			}
		}
	}
}


/***********************************************************************************************
 * HouseClass::Attacked -- Lets player know if base is under attack.                           *
 *                                                                                             *
 *    Call this function whenever a building is attacked (with malice). This function will     *
 *    then announce to the player that his base is under attack. It checks to make sure that   *
 *    this is referring to the player's house rather than the enemy's.                         *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/27/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Attacked(BuildingClass* source)
{
	assert(Houses.ID(this) == ID);

#ifdef FIXIT_BASE_ANNOUNCE
	if (SpeakAttackDelay == 0 && ((Session.Type == GAME_NORMAL && IsPlayerControl) || PlayerPtr->Class->House == Class->House)) {
#else
	if (SpeakAttackDelay == 0 && PlayerPtr->Class->House == Class->House) {
#endif
		if (Session.Type == GAME_NORMAL) {
			Speak(VOX_BASE_UNDER_ATTACK, NULL, source ? source->Center_Coord() : 0);
		} else {
			Speak(VOX_BASE_UNDER_ATTACK, this);
		}

		// MBL 06.13.2020 - Timing change from 2 minute cooldown, per https://jaas.ea.com/browse/TDRA-6784
		// SpeakAttackDelay = Options.Normalize_Delay(TICKS_PER_MINUTE * Rule.SpeakDelay); // 2 minutes
		// SpeakAttackDelay = Options.Normalize_Delay(TICKS_PER_MINUTE/2); // 30 seconds as requested
		SpeakAttackDelay = Options.Normalize_Delay( (TICKS_PER_MINUTE/2)+(TICKS_PER_SECOND*5) ); // Tweaked for accuracy

		/*
		**	If there is a trigger event associated with being attacked, process it
		**	now.
		*/
		for (int index = 0; index < HouseTriggers[Class->House].Count(); index++) {
			HouseTriggers[Class->House][index]->Spring(TEVENT_ATTACKED);
		}
	}
}


/***********************************************************************************************
 * HouseClass::Harvested -- Adds Tiberium to the harvest storage.                              *
 *                                                                                             *
 *    Use this routine whenever Tiberium is harvested. The Tiberium is stored equally between  *
 *    all storage capable buildings for the house. Harvested Tiberium adds to the credit       *
 *    value of the house, but only up to the maximum storage capacity that the house can       *
 *    currently maintain.                                                                      *
 *                                                                                             *
 * INPUT:   tiberium -- The number of Tiberium credits to add to the House's total.            *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/25/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Harvested(unsigned tiberium)
{
	assert(Houses.ID(this) == ID);

	long oldtib = Tiberium;

	Tiberium += tiberium;
	if (Tiberium > Capacity) {
		Tiberium = Capacity;
		IsMaxedOut = true;
	}
	HarvestedCredits += tiberium;
	Silo_Redraw_Check(oldtib, Capacity);
}


/***********************************************************************************************
 * HouseClass::Stole -- Accounts for the value of a captured building.								  *
 *                                                                                             *
 *    Use this routine whenever a building is captured.  It keeps track of the cost of the     *
 *    building for use in the scoring routine, because you get an 'economy' boost for the      *
 *    value of the stolen building (but you don't get the credit value for it.)                *
 *                                                                                             *
 * INPUT:   worth -- The worth of the building we captured (stole).            					  *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/05/1996 BWG : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Stole(unsigned worth)
{
	assert(Houses.ID(this) == ID);

	StolenBuildingsCredits += worth;
}


/***********************************************************************************************
 * HouseClass::Available_Money -- Fetches the total credit worth of the house.                 *
 *                                                                                             *
 *    Use this routine to determine the total credit value of the house. This is the sum of    *
 *    the harvested Tiberium in storage and the initial unspent cash reserves.                 *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the total credit value of the house.                                  *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/25/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
long HouseClass::Available_Money(void) const
{
	assert(Houses.ID(this) == ID);

	return(Tiberium + Credits);
}


/***********************************************************************************************
 * HouseClass::Spend_Money -- Removes money from the house.                                    *
 *                                                                                             *
 *    Use this routine to extract money from the house. Typically, this is a result of         *
 *    production spending. The money is extracted from available cash reserves first. When     *
 *    cash reserves are exhausted, then Tiberium is consumed.                                  *
 *                                                                                             *
 * INPUT:   money -- The amount of money to spend.                                             *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/25/1995 JLB : Created.                                                                 *
 *   06/20/1995 JLB : Spends Tiberium before spending cash.                                    *
 *=============================================================================================*/
void HouseClass::Spend_Money(unsigned money)
{
	assert(Houses.ID(this) == ID);

	long oldtib = Tiberium;
	if (money > (unsigned)Tiberium) {
		money -= (unsigned)Tiberium;
		Tiberium = 0;
		Credits -= money;
	} else {
		Tiberium -= money;
	}
	Silo_Redraw_Check(oldtib, Capacity);
	CreditsSpent += money;
}


/***********************************************************************************************
 * HouseClass::Refund_Money -- Refunds money to back to the house.                             *
 *                                                                                             *
 *    Use this routine when money needs to be refunded back to the house. This can occur when  *
 *    construction is aborted. At this point, the exact breakdown of Tiberium or initial       *
 *    credits used for the orignal purchase is lost. Presume as much of the money is in the    *
 *    form of Tiberium as storage capacity will allow.                                         *
 *                                                                                             *
 * INPUT:   money -- The number of credits to refund back to the house.                        *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/25/1995 JLB : Created.                                                                 *
 *   06/01/1995 JLB : Refunded money is never lost                                             *
 *=============================================================================================*/
void HouseClass::Refund_Money(unsigned money)
{
	assert(Houses.ID(this) == ID);

	Credits += money;
}


/***********************************************************************************************
 * HouseClass::Adjust_Capacity -- Adjusts the house Tiberium storage capacity.                 *
 *                                                                                             *
 *    Use this routine to adjust the maximum storage capacity for the house. This storage      *
 *    capacity will limit the number of Tiberium credits that can be stored at any one time.   *
 *                                                                                             *
 * INPUT:   adjust   -- The adjustment to the Tiberium storage capacity.                       *
 *                                                                                             *
 *          inanger  -- Is this a forced adjustment to capacity due to some hostile event?     *
 *                                                                                             *
 * OUTPUT:  Returns with the number of Tiberium credits lost.                                  *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/25/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int HouseClass::Adjust_Capacity(int adjust, bool inanger)
{
	assert(Houses.ID(this) == ID);

	long oldcap = Capacity;
	int retval = 0;

	Capacity += adjust;
	Capacity = max(Capacity, 0L);
	if (Tiberium > Capacity) {
		retval = Tiberium - Capacity;
		Tiberium = Capacity;
		if (!inanger) {
			Refund_Money(retval);
			retval = 0;
		} else {
			IsMaxedOut = true;
		}
	}
	Silo_Redraw_Check(Tiberium, oldcap);
	return(retval);
}


/***********************************************************************************************
 * HouseClass::Silo_Redraw_Check -- Flags silos to be redrawn if necessary.                    *
 *                                                                                             *
 *    Call this routine when either the capacity or tiberium levels change for a house. This   *
 *    routine will determine if the aggregate tiberium storage level will result in the        *
 *    silos changing their imagery. If this is detected, then all the silos for this house     *
 *    are flagged to be redrawn.                                                               *
 *                                                                                             *
 * INPUT:   oldtib   -- Pre-change tiberium level.                                             *
 *                                                                                             *
 *          oldcap   -- Pre-change tiberium storage capacity.                                  *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   02/02/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Silo_Redraw_Check(long oldtib, long oldcap)
{
	assert(Houses.ID(this) == ID);

	int oldratio = 0;
	if (oldcap) oldratio = (oldtib * 5) / oldcap;
	int newratio = 0;
	if (Capacity) newratio = (Tiberium * 5) / Capacity;

	if (oldratio != newratio) {
		for (int index = 0; index < Buildings.Count(); index++) {
			BuildingClass * b = Buildings.Ptr(index);
			if (b && !b->IsInLimbo && b->House == this && *b == STRUCT_STORAGE) {
				b->Mark(MARK_CHANGE);
			}
		}
	}
}


/***********************************************************************************************
 * HouseClass::Is_Ally -- Determines if the specified house is an ally.                        *
 *                                                                                             *
 *    This routine will determine if the house number specified is a ally to this house.       *
 *                                                                                             *
 * INPUT:   house -- The house number to check to see if it is an ally.                        *
 *                                                                                             *
 * OUTPUT:  Is the house an ally?                                                              *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::Is_Ally(HousesType house) const
{
	assert(Houses.ID(this) == ID);

	if (house != HOUSE_NONE) {
		return(((1<<house) & Allies) != 0);
	}
	return(false);
}


/***********************************************************************************************
 * HouseClass::Is_Ally -- Determines if the specified house is an ally.                        *
 *                                                                                             *
 *    This routine will examine the specified house and determine if it is an ally.            *
 *                                                                                             *
 * INPUT:   house -- Pointer to the house object to check for ally relationship.               *
 *                                                                                             *
 * OUTPUT:  Is the specified house an ally?                                                    *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::Is_Ally(HouseClass const * house) const
{
	assert(Houses.ID(this) == ID);

	if (house) {
		return(Is_Ally(house->Class->House));
	}
	return(false);
}


/***********************************************************************************************
 * HouseClass::Is_Ally -- Checks to see if the object is an ally.                              *
 *                                                                                             *
 *    This routine will examine the specified object and return whether it is an ally or not.  *
 *                                                                                             *
 * INPUT:   object   -- The object to examine to see if it is an ally.                         *
 *                                                                                             *
 * OUTPUT:  Is the specified object an ally?                                                   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::Is_Ally(ObjectClass const * object) const
{
	assert(Houses.ID(this) == ID);

	if (object) {
		return(Is_Ally(object->Owner()));
	}
	return(false);
}


/***********************************************************************************************
 * HouseClass::Make_Ally -- Make the specified house an ally.                                  *
 *                                                                                             *
 *    This routine will make the specified house an ally to this house. An allied house will   *
 *    not be considered a threat or potential target.                                          *
 *                                                                                             *
 * INPUT:   house -- The house to make an ally of this house.                                  *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *   08/08/1995 JLB : Breaks off combat when ally commences.                                   *
 *   10/17/1995 JLB : Added reveal base when allied.                                           *
 *=============================================================================================*/
void HouseClass::Make_Ally(HousesType house)
{
	assert(Houses.ID(this) == ID);

	if (Is_Allowed_To_Ally(house)) {

		Allies |= (1L << house);

		/*
		**	Don't consider the newfound ally to be an enemy -- of course.
		*/
		if (Enemy == house) {
			Enemy = HOUSE_NONE;
		}

		if (ScenarioInit) {
			Control.Allies |= (1L << house);
		}

		if (Session.Type != GAME_NORMAL && !ScenarioInit) {
			HouseClass * hptr = HouseClass::As_Pointer(house);

			/*
			**	An alliance with another human player will cause the computer
			**	players (if present) to become paranoid.
			*/
			if (hptr != NULL && IsHuman && Rule.IsComputerParanoid) {
//			if (hptr != NULL && hptr->IsHuman) {
//				if (!hptr->IsHuman) {
//					hptr->Make_Ally(Class->House);
//				}
				Computer_Paranoid();
			}

			char buffer[80];

			/*
			**	Sweep through all techno objects and perform a cheeseball tarcom clear to ensure
			**	that fighting will most likely stop when the cease fire begins.
			*/
			for (int index = 0; index < Logic.Count(); index++) {
				ObjectClass * object = Logic[index];

				if (object != NULL && object->Is_Techno() && !object->IsInLimbo && object->Owner() == Class->House) {
					TARGET target = ((TechnoClass *)object)->TarCom;
					if (Target_Legal(target) && As_Techno(target) != NULL) {
						if (Is_Ally(As_Techno(target))) {
							((TechnoClass *)object)->Assign_Target(TARGET_NONE);
						}
					}
				}
			}

			/*
			**	Cause all structures to be revealed to the house that has been
			**	allied with.
			*/
			if (Rule.IsAllyReveal && house == PlayerPtr->Class->House) {
				for (int index = 0; index < Buildings.Count(); index++) {
					BuildingClass const * b = Buildings.Ptr(index);

					if (b && !b->IsInLimbo && (HouseClass *)b->House == this) {
						Map.Sight_From(Coord_Cell(b->Center_Coord()), b->Class->SightRange, PlayerPtr, false);
					}
				}
			}

			if (IsHuman) {
				sprintf(buffer, Text_String(TXT_HAS_ALLIED), IniName, HouseClass::As_Pointer(house)->IniName);
//				sprintf(buffer, Text_String(TXT_HAS_ALLIED), Session.Players[Class->House - HOUSE_MULTI1]->Name, Session.Players[((HouseClass::As_Pointer(house))->Class->House) - HOUSE_MULTI1]->Name);
				Session.Messages.Add_Message(NULL, 0, buffer, RemapColor, TPF_6PT_GRAD|TPF_USE_GRAD_PAL|TPF_FULLSHADOW, TICKS_PER_MINUTE * Rule.MessageDelay);
			}

#if(TEN)
			//
			// Notify the TEN server of the new alliance
			//
			if (this == PlayerPtr && hptr != NULL && Session.Type == GAME_TEN) {
				Send_TEN_Alliance(hptr->IniName, 1);
			}
#endif	// TEN

#if(MPATH)
			//
			// Notify the MPATH server of the new alliance
			//
			//if (this == PlayerPtr && hptr != NULL && Session.Type == GAME_MPATH) {
				//Send_MPATH_Alliance(hptr->IniName, 1);
			//}
#endif	// MPATH

			Map.Flag_To_Redraw(false);
		}
	}
}


/***********************************************************************************************
 * HouseClass::Make_Enemy -- Make an enemy of the house specified.                             *
 *                                                                                             *
 *    This routine will flag the house specified so that it will be an enemy to this house.    *
 *    Enemy houses are legal targets for attack.                                               *
 *                                                                                             *
 * INPUT:   house -- The house to make an enemy of this house.                                 *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *   07/27/1995 JLB : Making war is a bilateral action.                                        *
 *=============================================================================================*/
void HouseClass::Make_Enemy(HousesType house)
{
	assert(Houses.ID(this) == ID);

	if (house != HOUSE_NONE && Is_Ally(house)) {
		HouseClass * enemy = HouseClass::As_Pointer(house);
		Allies &= ~(1L << house);

		if (ScenarioInit) {
			Control.Allies &= !(1L << house);
		}

		/*
		**	Breaking an alliance is a bilateral event.
		*/
		if (enemy != NULL && enemy->Is_Ally(this)) {
			enemy->Allies &= ~(1L << Class->House);

			if (ScenarioInit) {
				Control.Allies &= ~(1L << Class->House);
			}
		}

		if ((Debug_Flag || Session.Type != GAME_NORMAL) && !ScenarioInit && IsHuman) {
			char buffer[80];

			sprintf(buffer, Text_String(TXT_AT_WAR), IniName, HouseClass::As_Pointer(house)->IniName);
//			sprintf(buffer, Text_String(TXT_AT_WAR), Session.Players[Class->House - HOUSE_MULTI1]->Name, Session.Players[enemy->Class->House - HOUSE_MULTI1]->Name);
			Session.Messages.Add_Message(NULL, 0, buffer, RemapColor, TPF_6PT_GRAD|TPF_USE_GRAD_PAL|TPF_FULLSHADOW, TICKS_PER_MINUTE * Rule.MessageDelay);
			Map.Flag_To_Redraw(false);

#if(TEN)
			//
			// Notify the TEN server of the broken alliance
			//
			if (this == PlayerPtr && enemy != NULL && Session.Type == GAME_TEN) {
				Send_TEN_Alliance(enemy->IniName, 0);
			}
#endif	// TEN

#if(MPATH)
			//
			// Notify the MPATH server of the broken alliance
			//
			//if (this == PlayerPtr && enemy != NULL && Session.Type == GAME_MPATH) {
				//Send_MPATH_Alliance(enemy->IniName, 0);
			//}
#endif	// MPATH

		}
	}
}


/***********************************************************************************************
 * HouseClass::Remap_Table -- Fetches the remap table for this house object.                   *
 *                                                                                             *
 *    This routine will return with the remap table to use when displaying an object owned     *
 *    by this house. If the object is blushing (flashing), then the lightening remap table is  *
 *    always used. The "unit" parameter allows proper remap selection for those houses that    *
 *    have a different remap table for buildings or units.                                     *
 *                                                                                             *
 * INPUT:   blushing -- Is the object blushing (flashing)?                                     *
 *                                                                                             *
 *          remap    -- The remap control value to use.                                        *
 *                      REMAP_NONE     No remap pointer returned at all.                       *
 *                      REMAP_NORMAL   Return the remap pointer for this house.                *
 *                      REMAP_ALTERNATE   (Nod solo play only -- forces red remap).            *
 *                                        Multiplay returns same as REMAP_NORMAL               *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the remap table to use when drawing this object.         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *   10/25/1995 JLB : Uses remap control value.                                                *
 *=============================================================================================*/
unsigned char const * HouseClass::Remap_Table(bool blushing, RemapType remap) const
{
	assert(Houses.ID(this) == ID);

	if (blushing) return(&Map.FadingLight[0]);

	if (remap == REMAP_NONE) return(0);

	return(ColorRemaps[RemapColor].RemapTable);
}


/***********************************************************************************************
 * HouseClass::Suggested_New_Team -- Determine what team should be created.                    *
 *                                                                                             *
 *    This routine examines the house condition and returns with the team that it thinks       *
 *    should be created. The units that are not currently a member of a team are examined      *
 *    to determine the team needed.                                                            *
 *                                                                                             *
 * INPUT:   alertcheck  -- Select from the auto-create team list.                              *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the team type that should be created. If no team should  *
 *          be created, then NULL is returned.                                                 *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
TeamTypeClass const * HouseClass::Suggested_New_Team(bool alertcheck)
{
	assert(Houses.ID(this) == ID);

	return(TeamTypeClass::Suggested_New_Team(this, AScan, UScan, IScan, VScan, alertcheck));
}


/***********************************************************************************************
 * HouseClass::Adjust_Threat -- Adjust threat for the region specified.                        *
 *                                                                                             *
 *    This routine is called when the threat rating for a region needs to change. The region   *
 *    and threat adjustment are provided.                                                      *
 *                                                                                             *
 * INPUT:   region   -- The region that adjustment is to occur on.                             *
 *                                                                                             *
 *          threat   -- The threat adjustment to perform.                                      *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Adjust_Threat(int region, int threat)
{
	assert(Houses.ID(this) == ID);

	static int _val[] = {
		-MAP_REGION_WIDTH - 1,	-MAP_REGION_WIDTH, -MAP_REGION_WIDTH + 1,
		-1,							0,						 1,
		MAP_REGION_WIDTH -1,		MAP_REGION_WIDTH,	 MAP_REGION_WIDTH +1
	};
	static int _thr[] = {
		2, 1, 2,
		1, 0, 1,
		2, 1,	2
	};
	int neg;
	int * val = &_val[0];
	int * thr = &_thr[0];

	if (threat < 0) {
		threat = -threat;
		neg = true;
	} else {
		neg = false;
	}

	for (int lp = 0; lp < 9; lp ++) {
		Regions[region + *val].Adjust_Threat(threat >> *thr, neg);
		val++;
		thr++;
	}
}


/***********************************************************************************************
 * HouseClass::Begin_Production -- Starts production of the specified object type.             *
 *                                                                                             *
 *    This routine is called from the event system. It will start production for the object    *
 *    type specified. This will be reflected in the sidebar as well as the house factory       *
 *    tracking variables.                                                                      *
 *                                                                                             *
 * INPUT:   type  -- The type of object to begin production on.                                *
 *                                                                                             *
 *          id    -- The subtype of object.                                                    *
 *                                                                                             *
 * OUTPUT:  Returns with the reason why, or why not, production was started.                   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *   10/21/1996 JLB : Handles max object case.                                                 *
 *=============================================================================================*/
ProdFailType HouseClass::Begin_Production(RTTIType type, int id)
{
	assert(Houses.ID(this) == ID);
	int result = true;
	bool initial_start = false;
	FactoryClass * fptr;
	TechnoTypeClass const * tech = Fetch_Techno_Type(type, id);

	/*
	** Hard caps for special units. Block at the production-start gate
	** (Can_Build is only consulted at sidebar refresh and doesn't stop
	** rapid icon clicks from queuing extras).
	*/
	if (type == RTTI_INFANTRYTYPE && (InfantryType)id == INFANTRY_TANYA) {
		int n = 0;
		for (int i = 0; i < Infantry.Count(); i++) {
			InfantryClass const * inf = Infantry.Ptr(i);
			if (inf != NULL && !inf->IsInLimbo && inf->Strength > 0 &&
			    (HouseClass const *)inf->House == this &&
			    *inf == INFANTRY_TANYA) n++;
		}
		if (n >= 2) return(PROD_CANT);
	}
#ifdef FIXIT_PHASETRANSPORT
	if (type == RTTI_UNITTYPE && (UnitType)id == UNIT_PHASE) {
		int n = 0;
		for (int i = 0; i < Units.Count(); i++) {
			UnitClass const * u = Units.Ptr(i);
			if (u != NULL && !u->IsInLimbo && u->Strength > 0 &&
			    (HouseClass const *)u->House == this &&
			    *u == UNIT_PHASE) n++;
		}
		if (n >= 2) return(PROD_CANT);
	}
#endif

	fptr = Fetch_Factory(type);

	/*
	**	If the house is already busy producing the requested object, then
	**	return with this failure code, unless we are restarting production.
	*/
	if (fptr != NULL) {
		if (fptr->Is_Building()) {
			return(PROD_CANT);
		}
	} else {
		fptr = new FactoryClass();
		if (!fptr) return(PROD_CANT);
		Set_Factory(type, fptr);
		result = fptr->Set(*tech, *this);
		initial_start = true;

		/*
		** If set failed, we probably reached the production cap. Don't let the factory linger, preventing further production attempts.
		** ST - 3/17/2020 2:03PM
		*/
		if (!result) {
			Set_Factory(type, NULL);
			delete fptr;
			fptr = NULL;
		}
	}

	if (result) {
		fptr->Start();

		/*
		**	Link this factory to the sidebar so that proper graphic feedback
		**	can take place.
		*/
		// Handle Glyphx multiplayer sidebar. ST - 8/14/2019 1:26PM
		if (Session.Type == GAME_GLYPHX_MULTIPLAYER) {
			if (IsHuman) {
				Sidebar_Glyphx_Factory_Link(fptr->ID, type, id, this);
			}
		} else {		 
			if (PlayerPtr == this) {
				Map.Factory_Link(fptr->ID, type, id);
			}
		}

		return(PROD_OK);
	}

	delete fptr;
	return(PROD_CANT);
}


/***********************************************************************************************
 * HouseClass::Suspend_Production -- Temporarily puts production on hold.                      *
 *                                                                                             *
 *    This routine is called from the event system whenever the production of the specified    *
 *    type needs to be suspended. The suspended production will be reflected in the sidebar    *
 *    as well as in the house control structure.                                               *
 *                                                                                             *
 * INPUT:   type  -- The type of object that production is being suspended for.                *
 *                                                                                             *
 * OUTPUT:  Returns why, or why not, production was suspended.                                 *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
ProdFailType HouseClass::Suspend_Production(RTTIType type)
{
	assert(Houses.ID(this) == ID);

	FactoryClass * fptr = Fetch_Factory(type);

	/*
	**	If the house is already busy producing the requested object, then
	**	return with this failure code.
	*/
	if (fptr == NULL) return(PROD_CANT);

	/*
	**	Actually suspend the production.
	*/
	fptr->Suspend();

	/*
	**	Tell the sidebar that it needs to be redrawn because of this.
	*/
	if (PlayerPtr == this) {
		Map.SidebarClass::IsToRedraw = true;
		if (!RunningAsDLL) {		// Don't force a redraw when running under GlyphX. PlayerPtr==this will always be true in this case, and we don't want to force a redraw even for AI players
			Map.Flag_To_Redraw(false);
		}
	}

	return(PROD_OK);
}


/***********************************************************************************************
 * HouseClass::Abandon_Production -- Abandons production of item type specified.               *
 *                                                                                             *
 *    This routine is called from the event system whenever production must be abandoned for   *
 *    the type specified. This will remove the factory and pending object from the sidebar as  *
 *    well as from the house factory record.                                                   *
 *                                                                                             *
 * INPUT:   type  -- The object type that production is being suspended for.                   *
 *                                                                                             *
 * OUTPUT:  Returns the reason why or why not, production was suspended.                       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
ProdFailType HouseClass::Abandon_Production(RTTIType type)
{
	assert(Houses.ID(this) == ID);

	FactoryClass * fptr = Fetch_Factory(type);

	/*
	**	If there is no factory to abandon, then return with a failure code.
	*/
	if (fptr == NULL) return(PROD_CANT);

	/*
	**	Tell the sidebar that it needs to be redrawn because of this.
	*/
	// Handle Glyphx multiplayer sidebar. ST - 8/7/2019 10:18AM
	if (Session.Type == GAME_GLYPHX_MULTIPLAYER) {
		if (IsHuman) {
			Sidebar_Glyphx_Abandon_Production(type, fptr->ID, this);
			
			// Need to clear pending object here if legacy renderer enabled

			if (type == RTTI_BUILDINGTYPE || type == RTTI_BUILDING && Map.PendingObjectPtr) {
				Map.PendingObjectPtr = 0;
				Map.PendingObject = 0;
				Map.PendingHouse = HOUSE_NONE;
				Map.Set_Cursor_Shape(0);
			}
		}
	} else {
		if (PlayerPtr == this) {
			Map.Abandon_Production(type, fptr->ID);

			if (type == RTTI_BUILDINGTYPE || type == RTTI_BUILDING) {
				Map.PendingObjectPtr = 0;
				Map.PendingObject = 0;
				Map.PendingHouse = HOUSE_NONE;
				Map.Set_Cursor_Shape(0);
			}
		}
	}

	/*
	**	Abandon production of the object.
	*/
	fptr->Abandon();
	Set_Factory(type, NULL);
	delete fptr;

	return(PROD_OK);
}


/***********************************************************************************************
 * HouseClass::Special_Weapon_AI -- Fires special weapon.                                      *
 *                                                                                             *
 *    This routine will pick a good target to fire the special weapon specified.               *
 *                                                                                             *
 * INPUT:   id -- The special weapon id to fire.                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/24/1995 PWG : Created.                                                                 *
 *=============================================================================================*/
/***********************************************************************************************
 * HouseClass::AI_Calc_Dynamics -- Ported from AI-Boost2 AI_CalcDynamics.                      *
 *                                                                                             *
 *   Refreshes per-tick AI decision state:                                                     *
 *     - Counts allied / enemy houses, detects FFA mode.                                       *
 *     - Computes a dynamic IQ boost scaled by the enemy / friendly ratio (outnumbered AIs     *
 *       play sharper), clamped to AIDynamicBoostIQ[Min|Max].                                  *
 *     - Scans for human naval production (naval-war mode) and human ground presence.          *
 *     - Picks a strategy mode once on first invocation (random unless forced via INI).        *
 *=============================================================================================*/
void HouseClass::AI_Calc_Dynamics(void)
{
	assert(Houses.ID(this) == ID);
	if (IsHuman) return;

	CountFriendlyHouses = 0;
	CountEnemyHouses = 0;
	for (HousesType h = HOUSE_FIRST; h < HOUSE_COUNT; h++) {
		HouseClass const * hptr = HouseClass::As_Pointer(h);
		if (hptr == NULL || hptr->IsDefeated) continue;
		if (hptr->CurBuildings == 0) continue;
		if (hptr == this) continue;
		if (Is_Ally(h)) {
			CountFriendlyHouses++;
		} else {
			CountEnemyHouses++;
		}
	}
	FFAgame = (CountFriendlyHouses == 0 && CountEnemyHouses > 1);

	int delta = CountEnemyHouses - (CountFriendlyHouses + 1);
	DynamicIQBoost = 0;
	if (delta > 2) DynamicIQBoost = 2;
	else if (delta > 0) DynamicIQBoost = 1;
	else if (delta < -2) DynamicIQBoost = -2;
	else if (delta < 0) DynamicIQBoost = -1;

	TotalIQBoost = AIBoost.AIBoostIQLevel;
	if (AIBoost.AIDynamicBoostEnabled && !FFAgame) {
		TotalIQBoost += DynamicIQBoost;
	}
	if (TotalIQBoost > AIBoost.AIDynamicBoostIQMax) TotalIQBoost = AIBoost.AIDynamicBoostIQMax;
	if (TotalIQBoost < AIBoost.AIDynamicBoostIQMin) TotalIQBoost = AIBoost.AIDynamicBoostIQMin;

	AIDetectedNavalWar = false;
	AIDetectedHumanGroundWar = false;
	for (HousesType h = HOUSE_FIRST; h < HOUSE_COUNT; h++) {
		HouseClass const * hptr = HouseClass::As_Pointer(h);
		if (hptr == NULL || hptr->IsDefeated || hptr == this) continue;
		if (hptr->BQuantity[STRUCT_SUB_PEN] > 0 || hptr->BQuantity[STRUCT_SHIP_YARD] > 0) {
			AIDetectedNavalWar = true;
		}
		if (hptr->IsHuman) {
			int ground_units = (int)hptr->CurUnits - (int)hptr->UQuantity[UNIT_HARVESTER];
			if (hptr->BQuantity[STRUCT_WEAP] > 2 || hptr->BQuantity[STRUCT_TENT] > 2 ||
			    hptr->BQuantity[STRUCT_BARRACKS] > 2 ||
			    ground_units > AIBoost.AIHumanGroundWarTankTrigger) {
				AIDetectedHumanGroundWar = true;
			}
		}
	}

	if (AIBoostStrategyMode == AI_STRATEGY_NAVAL_RUSH ||
	    AIBoostStrategyMode == AI_STRATEGY_NAVAL_MIX) {
		AIDetectedNavalWar = true;
	}
	if (!AIDetectedNavalWar) AIDetectedHumanGroundWar = true;

	if (!AIBoostStrategyChosen) {
		AIBoostStrategyChosen = true;
		if (AIBoost.AIForcedStrategyMode >= 0 &&
		    AIBoost.AIForcedStrategyMode < AI_STRATEGY_COUNT) {
			AIBoostStrategyMode = AIBoost.AIForcedStrategyMode;
		} else {
			AIBoostStrategyMode = Random_Pick(0, AI_STRATEGY_COUNT - 1);
		}
	}
}


void HouseClass::Special_Weapon_AI(SpecialWeaponType id)
{
	assert(Houses.ID(this) == ID);

	/*
	**	Chronosphere is offensive: teleport a Cruiser or Missile Sub onto a
	**	water cell within firing range of an enemy coastal building. Ported
	**	from AI-Boost2 (MCV-to-second-base branch omitted — this mod keeps
	**	AI to a single Construction Yard).
	*/
	if (id == SPC_CHRONOSPHERE) {
		if (!Percent_Chance(AIBoost.AISuperWeaponFirePercent)) return;
		if (VQuantity[VESSEL_CA] == 0 && VQuantity[VESSEL_MISSILESUB] == 0) return;

		VesselClass * shipToJump = NULL;
		int desiredRangeCells = 0;
		for (int vi = 0; vi < Vessels.Count(); vi++) {
			VesselClass * v = Vessels.Ptr(vi);
			if (v == NULL || v->IsInLimbo || (HouseClass *)v->House != this || v->Strength <= 0) continue;
			if (*v == VESSEL_CA) {
				shipToJump = v;
				desiredRangeCells = 18;
				break;
			}
			if (*v == VESSEL_MISSILESUB && shipToJump == NULL) {
				shipToJump = v;
				desiredRangeCells = 10;
			}
		}
		if (shipToJump == NULL) return;

		CELL best_water_cell = -1;
		int best_dist = 0x7FFFFFFF;
		for (int bi = 0; bi < Buildings.Count(); bi++) {
			BuildingClass * building = Buildings.Ptr(bi);
			if (building == NULL || building->IsInLimbo || building->Strength <= 0) continue;
			if (building->House->Is_Ally(this)) continue;

			COORDINATE bcoord = building->Center_Coord();
			CELL bcell = Coord_Cell(bcoord);
			for (int dy = -desiredRangeCells; dy <= desiredRangeCells; dy++) {
				for (int dx = -desiredRangeCells; dx <= desiredRangeCells; dx++) {
					int cx = Cell_X(bcell) + dx;
					int cy = Cell_Y(bcell) + dy;
					if (cx < 0 || cy < 0 || cx >= MAP_CELL_W || cy >= MAP_CELL_H) continue;
					CELL cell = XY_Cell(cx, cy);
					if (Map[cell].Land_Type() != LAND_WATER) continue;
					int d = ::Distance(bcoord, Cell_Coord(cell)) / CELL_LEPTON_W;
					if (d > desiredRangeCells) continue;
					if (d < best_dist) {
						CELL landing = Map.Nearby_Location(cell, SPEED_FLOAT, -1, MZONE_WATER, false);
						if (landing != 0) {
							best_dist = d;
							best_water_cell = landing;
						}
					}
				}
			}
			if (best_water_cell != -1) break;
		}

		if (best_water_cell != -1) {
			Place_Special_Blast(SPC_CHRONOSPHERE, Coord_Cell(shipToJump->Center_Coord()));
			Place_Special_Blast(SPC_CHRONO2, best_water_cell);
			shipToJump->Teleport_To(best_water_cell);
		}
		return;
	}

	/*
	**	Iron Curtain is defensive: protect own MCV if damaged, else the most
	**	valuable damaged friendly structure. Ported from AI-Boost2.
	*/
	if (id == SPC_IRON_CURTAIN) {
		if (!Percent_Chance(AIBoost.AISuperWeaponFirePercent)) return;

		UnitClass * unittoprotect = NULL;

		if (UQuantity[UNIT_MCV] > 0) {
			for (int UnitIndex = 0; UnitIndex < Units.Count(); UnitIndex++) {
				UnitClass * u = Units.Ptr(UnitIndex);
				if (u != NULL && !u->IsInLimbo && u->Strength > 0 && u->House == this) {
					if (*u == UNIT_MCV && u->Health_Ratio() <= Rule.ConditionYellow && u->IsTickedOff) {
						unittoprotect = u;
						break;
					}
				}
			}
		}

		if (unittoprotect) {
			CELL cell = Coord_Cell(unittoprotect->Center_Coord());
			Place_Special_Blast(SPC_IRON_CURTAIN, cell);
			return;
		}

		BuildingClass * buildingtoprotect = NULL;
		static StructType const _protect_order[] = {
			STRUCT_CONST,
			STRUCT_CHRONOSPHERE, STRUCT_IRON_CURTAIN, STRUCT_MSLO,
			STRUCT_WEAP,
			STRUCT_REFINERY, STRUCT_ADVANCED_POWER,
		};
		for (int tier = 0; tier < (int)ARRAY_SIZE(_protect_order) && !buildingtoprotect; tier++) {
			StructType want = _protect_order[tier];
			for (int BuildingIndex = 0; BuildingIndex < Buildings.Count(); BuildingIndex++) {
				BuildingClass * b = Buildings.Ptr(BuildingIndex);
				if (b != NULL && !b->IsInLimbo && b->Strength > 0 && b->House == this) {
					if (*b == want && b->Health_Ratio() <= Rule.ConditionYellow && b->IsTickedOff) {
						buildingtoprotect = b;
						break;
					}
				}
			}
		}

		if (buildingtoprotect) {
			CELL cell = Coord_Cell(buildingtoprotect->Center_Coord());
			Place_Special_Blast(SPC_IRON_CURTAIN, cell);
		}
		return;
	}

	/*
	** Loop through all of the building objects on the map
	** and see which ones are available.
 	*/
	BuildingClass * bestptr = NULL;
	int best = -1;

	for (int index = 0; index < Buildings.Count(); index++) {
		BuildingClass * b = Buildings.Ptr(index);

		/*
		** If the building is valid, not in limbo, not in the process of
		** being destroyed and not our ally, then we can consider it.
		*/
		if (b != NULL && !b->IsInLimbo && b->Strength && !Is_Ally(b)) {
			if (Percent_Chance(90) && (b->Value() > best || best == -1)) {
				best = b->Value();
				bestptr = b;
			}
		}
	}

	if (bestptr) {
		CELL cell = Coord_Cell(bestptr->Center_Coord());
		Place_Special_Blast(id, cell);
	}
}


/***********************************************************************************************
 * HouseClass::Place_Special_Blast -- Place a special blast effect at location specified.      *
 *                                                                                             *
 *    This routine will create a blast effect at the cell specified. This is the result of     *
 *    the special weapons.                                                                     *
 *                                                                                             *
 * INPUT:   id    -- The special weapon id number.                                             *
 *                                                                                             *
 *          cell  -- The location where the special weapon attack is to occur.                 *
 *                                                                                             *
 * OUTPUT:  Was the special weapon successfully fired at the location specified?               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/18/1995 JLB : commented.                                                               *
 *   07/25/1995 JLB : Added scatter effect for nuclear bomb.                                   *
 *   07/28/1995 JLB : Revamped to use super weapon class controller.                           *
 *=============================================================================================*/
extern void Logic_Switch_Player_Context(ObjectClass *object);
extern void Logic_Switch_Player_Context(HouseClass *object);
extern void On_Special_Weapon_Targetting(const HouseClass* player_ptr, SpecialWeaponType weapon_type);

bool HouseClass::Place_Special_Blast(SpecialWeaponType id, CELL cell)
{
	assert(Houses.ID(this) == ID);

	// Added. ST - 12/2/2019 11:26AM
	bool fired = false;
	const char *what = NULL;

	BuildingClass * launchsite = 0;
	AnimClass * anim = 0;
	switch (id) {
		case SPC_GPS:
			// ION CANNON click-target strike at the player-selected cell.
			if (SuperWeapon[SPC_GPS].Is_Ready()) {
				COORDINATE strike_coord = Cell_Coord(cell);

				int const BEAM_HEIGHT = 6;
				for (int step = 0; step < BEAM_HEIGHT; step++) {
					COORDINATE c = strike_coord;
					int dy_lep = -CELL_LEPTON_H * (BEAM_HEIGHT - step);
					c = XY_Coord(Coord_X(c), Coord_Y(c) + dy_lep);
					new AnimClass(ANIM_FIRE_MED, c);
				}
				new AnimClass(ANIM_ATOM_BLAST, strike_coord);

				Explosion_Damage(strike_coord, 400, NULL, WARHEAD_HE);
				Map.Sight_From(cell, 6, this, false);
				// Ion cannon sound: tesla zap (the beam) + a long muffled
				// kaboom (the impact).
				Sound_Effect(VOC_TESLA_ZAP, strike_coord);
				Sound_Effect(VOC_KABOOM1, strike_coord);

				if (this == PlayerPtr) {
					Map.IsTargettingMode = SPC_NONE;
				}
				SuperWeapon[SPC_GPS].Discharged(this == PlayerPtr);
				IsRecalcNeeded = true;
				fired = true;
				what = "ION";
			}
			break;

		case SPC_SONAR_PULSE:
			// Automatically discharge the sonar pulse and uncloak all subs.
			if (SuperWeapon[SPC_SONAR_PULSE].Is_Ready()) {
				SuperWeapon[SPC_SONAR_PULSE].Discharged(this == PlayerPtr);
				if (this == PlayerPtr) {
					Map.Column[1].Flag_To_Redraw();
					Map.Activate_Pulse();
				}
				Sound_Effect(VOC_SONAR);
				IsRecalcNeeded = true;
				fired = true;
				what = "SONAR";
				for (int index = 0; index < Vessels.Count(); index++) {
					VesselClass * sub = Vessels.Ptr(index);
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
					if (*sub == VESSEL_SS || *sub == VESSEL_MISSILESUB) {
#else
					if (*sub == VESSEL_SS) {
#endif
						sub->PulseCountDown = 15 * TICKS_PER_SECOND;
						sub->Do_Uncloak();
					}
				}
			}
			break;

		case SPC_NUCLEAR_BOMB:
			if (SuperWeapon[SPC_NUCLEAR_BOMB].Is_Ready()) {
				if (SuperWeapon[SPC_NUCLEAR_BOMB].Is_One_Time()) {
					BulletClass * bullet = new BulletClass(BULLET_NUKE_DOWN, ::As_Target(cell), 0, 200, WARHEAD_NUKE, MPH_VERY_FAST);
					if (bullet) {
						int celly = Cell_Y(cell);
						celly -= 15;
						if (celly < 1) celly = 1;
						COORDINATE start = Cell_Coord(XY_Cell(Cell_X(cell), celly));
						if (!bullet->Unlimbo(start, DIR_S)) {
							delete bullet;
						}
						SuperWeapon[SPC_NUCLEAR_BOMB].Discharged(this == PlayerPtr);
						IsRecalcNeeded = true;
						fired = true;
						what = "NUKE";
						if (this == PlayerPtr) {
							Map.Column[1].Flag_To_Redraw();
							Map.IsTargettingMode = SPC_NONE;
						}
					}
				} else {

					/*
					**	Search for a suitable launch site for this missile.
					*/
					launchsite = Find_Building(STRUCT_MSLO);

					/*
					**	If a launch site was found, then proceed with the normal launch
					**	sequence.
					*/
					if (launchsite) {
						launchsite->Assign_Mission(MISSION_MISSILE);
						launchsite->Commence();
						NukeDest = cell;
					}
					if (this == PlayerPtr) {
						Map.IsTargettingMode = SPC_NONE;
					}
					SuperWeapon[SPC_NUCLEAR_BOMB].Discharged(this == PlayerPtr);
					IsRecalcNeeded = true;
					fired = true;
					what = "NUKE";
				}
			}
			break;

		case SPC_PARA_INFANTRY:
			if (SuperWeapon[SPC_PARA_INFANTRY].Is_Ready()) {

				TeamTypeClass * ttype = TeamTypeClass::As_Pointer("@PINF");
				if (ttype == NULL) {
					ttype = new TeamTypeClass;
					if (ttype != NULL) {
						strcpy(ttype->IniName, "@PINF");
						ttype->IsTransient = true;
						ttype->IsPrebuilt = false;
						ttype->IsReinforcable = false;
						ttype->Origin = WAYPT_SPECIAL;
						ttype->MissionCount = 1;
						ttype->MissionList[0].Mission = TMISSION_ATT_WAYPT;
						ttype->MissionList[0].Data.Value = WAYPT_SPECIAL;
						ttype->ClassCount = 2;
						ttype->Members[0].Quantity = AircraftTypeClass::As_Reference(AIRCRAFT_BADGER).Max_Passengers();
						ttype->Members[0].Class = &InfantryTypeClass::As_Reference(INFANTRY_E1);
						ttype->Members[1].Quantity = 1;
						ttype->Members[1].Class = &AircraftTypeClass::As_Reference(AIRCRAFT_BADGER);
					}
				}

				if (ttype != NULL) {
					ttype->House = Class->House;
					Scen.Waypoint[WAYPT_SPECIAL] = Map.Nearby_Location(cell, SPEED_FOOT);
					Do_Reinforcements(ttype);
				}

//				Create_Air_Reinforcement(this, AIRCRAFT_BADGER, 1, MISSION_HUNT, ::As_Target(cell), TARGET_NONE, INFANTRY_E1);
				if (this == PlayerPtr) {
					Map.IsTargettingMode = SPC_NONE;
				}
				SuperWeapon[SPC_PARA_INFANTRY].Discharged(this == PlayerPtr);
				IsRecalcNeeded = true;
				fired = true;
				what = "PARA";
			}
			break;

		case SPC_SPY_MISSION:
			if (SuperWeapon[SPC_SPY_MISSION].Is_Ready()) {
				Create_Air_Reinforcement(this, AIRCRAFT_U2, 1, MISSION_HUNT, ::As_Target(cell), ::As_Target(cell));
				if (this == PlayerPtr) {
					Map.IsTargettingMode = SPC_NONE;
				}
				SuperWeapon[SPC_SPY_MISSION].Discharged(this == PlayerPtr);
				IsRecalcNeeded = true;
				fired = true;
				what = "SPY";
			}
			break;

		case SPC_PARA_BOMB:
			if (SuperWeapon[SPC_PARA_BOMB].Is_Ready()) {
				Create_Air_Reinforcement(this, AIRCRAFT_BADGER, Rule.BadgerBombCount, MISSION_HUNT, ::As_Target(cell), TARGET_NONE);
				if (this == PlayerPtr) {
					Map.IsTargettingMode = SPC_NONE;
				}
				SuperWeapon[SPC_PARA_BOMB].Discharged(this == PlayerPtr);
				IsRecalcNeeded = true;
				fired = true;
				what = "PARABOMB";
			}
			break;

		case SPC_IRON_CURTAIN:
			if (SuperWeapon[SPC_IRON_CURTAIN].Is_Ready()) {
				int x = Keyboard->MouseQX - Map.TacPixelX;
				int y = Keyboard->MouseQY - Map.TacPixelY;
				TechnoClass * tech = Map[cell].Cell_Techno(x, y);
				if (tech) {
					switch (tech->What_Am_I()) {
						case RTTI_UNIT:
						case RTTI_BUILDING:
						case RTTI_VESSEL:
						case RTTI_AIRCRAFT:
							tech->IronCurtainCountDown = Rule.IronCurtainDuration * TICKS_PER_MINUTE;
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
							if (tech->What_Am_I() == RTTI_UNIT && *(UnitClass *)tech == UNIT_DEMOTRUCK) {
								tech->IronCurtainCountDown = Rule.IronCurtainDuration * TICKS_PER_SECOND;
							}
#endif
							tech->Mark(MARK_CHANGE);
							Sound_Effect(VOC_IRON1, tech->Center_Coord());
							if (this == PlayerPtr) {
								Map.IsTargettingMode = SPC_NONE;
							}
							SuperWeapon[SPC_IRON_CURTAIN].Discharged(this == PlayerPtr);
							break;
						default:
							break;
					}
				}

				IsRecalcNeeded = true;
				fired = true;
				what = "IRON";
			}
			break;

		case SPC_CHRONOSPHERE:
			if (SuperWeapon[SPC_CHRONOSPHERE].Is_Ready()) {
				int x = Keyboard->MouseQX - Map.TacPixelX;
				int y = Keyboard->MouseQY - Map.TacPixelY;
				TechnoClass * tech = Map[cell].Cell_Techno(x, y);
				if (tech && Is_Ally(tech)) {
					if (tech->What_Am_I() == RTTI_UNIT ||
						tech->What_Am_I() == RTTI_INFANTRY ||
#ifdef FIXIT_CARRIER	//	checked - ajw 9/28/98
						(tech->What_Am_I() == RTTI_VESSEL && (*((VesselClass *)tech) != VESSEL_TRANSPORT && *((VesselClass *)tech) != VESSEL_CARRIER) )) {
#else
						(tech->What_Am_I() == RTTI_VESSEL && *((VesselClass *)tech) != VESSEL_TRANSPORT)) {
#endif

						if (tech->What_Am_I() != RTTI_UNIT || !((UnitClass *)tech)->IsDeploying) {
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
	bool porthim = true;
	if(tech->What_Am_I() == RTTI_UNIT && ((UnitClass *)tech)->Class->Type == UNIT_CHRONOTANK) {
		porthim = false;
	}
	if (porthim) {
#endif
							HouseClass* old_player_ptr = PlayerPtr;
							Logic_Switch_Player_Context(this);
							Map.IsTargettingMode = SPC_CHRONO2;
							On_Special_Weapon_Targetting(PlayerPtr, Map.IsTargettingMode);
							Logic_Switch_Player_Context(old_player_ptr);
							UnitToTeleport = tech->As_Target();
							fired = true;
							what = "CHRONO";
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
	}
#endif
						}
					}
				}
			}
			break;

		case SPC_CHRONO2:
			{
				TechnoClass * tech = (TechnoClass *)::As_Object(UnitToTeleport);
				CELL oldcell = cell;
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
				if (tech != NULL && tech->IsActive && tech->Is_Foot() && tech->What_Am_I() != RTTI_AIRCRAFT) {
#else
				if (tech != NULL && tech->Is_Foot() && tech->What_Am_I() != RTTI_AIRCRAFT) {
#endif
					/*
					** Destroy any infantryman that gets teleported
					*/
					if (tech->What_Am_I() == RTTI_INFANTRY) {
						InfantryClass * inf = (InfantryClass *)tech;
						inf->Mark(MARK_UP);
						inf->Coord = Cell_Coord(cell);
						inf->Mark(MARK_DOWN);
						int damage = inf->Strength;
						inf->Take_Damage(damage, 0, WARHEAD_FIRE, 0, true);
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
					} else if(tech->What_Am_I() == RTTI_UNIT && *(UnitClass *)tech == UNIT_DEMOTRUCK) {
						tech->Assign_Target(tech->As_Target());
#endif
					} else {
						/*
						**	Warp the unit to the new location.
						*/
						DriveClass * drive = (DriveClass *)tech;
						drive->MoebiusCell = Coord_Cell(drive->Coord);
						oldcell = drive->MoebiusCell;
						drive->Teleport_To(cell);
						drive->IsMoebius = true;
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
	if(tech->What_Am_I() == RTTI_UNIT && *(UnitClass *)tech == UNIT_CHRONOTANK) {
		drive->IsMoebius = false;
	}
	drive->MoebiusCountDown = Rule.ChronoDuration * TICKS_PER_MINUTE;
	if (tech->What_Am_I() == RTTI_UNIT && *(UnitClass *)tech == UNIT_CHRONOTANK) {
		drive->MoebiusCountDown = ChronoTankDuration * TICKS_PER_MINUTE;
	}
#else
						drive->MoebiusCountDown = Rule.ChronoDuration * TICKS_PER_MINUTE;
#endif
						Scen.Do_BW_Fade();
						Sound_Effect(VOC_CHRONO, drive->Coord);

						/*
						**	Set active animation on Chronospheres.
						*/
						for (int index = 0; index < Buildings.Count(); ++index) {
							BuildingClass* building = Buildings.Ptr(index);
							if (building != nullptr && building->IsActive && building->Owner() == Class->House && *building == STRUCT_CHRONOSPHERE) {
								building->Begin_Mode(BSTATE_ACTIVE);
							}
						}
					}
				}
				UnitToTeleport = TARGET_NONE;
				if (this == PlayerPtr) {
					Map.IsTargettingMode = SPC_NONE;
				}
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
	if(tech && tech->IsActive && (tech->What_Am_I() != RTTI_UNIT || *(UnitClass *)tech != UNIT_CHRONOTANK)) {
#endif
				SuperWeapon[SPC_CHRONOSPHERE].Discharged(this == PlayerPtr);
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
	}
#endif
				IsRecalcNeeded = true;
				fired = true;
				what = "CHRONO2";

				/*
				** Now set a percentage chance that a time quake will occur.
				*/
				if (!TimeQuake) {
					TimeQuake = Percent_Chance(Rule.QuakeChance * 100);
				}

				/*
				** Now set a percentage chance that a chronal vortex will appear. It
				**	might appear where the object teleported to or it might appear
				**	where it teleported from -- random chance.
				*/
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
// Don't allow a vortex if the teleportation was due to a chrono tank.
	if(tech && tech->IsActive && (tech->What_Am_I() != RTTI_UNIT || *(UnitClass *)tech != UNIT_CHRONOTANK))
#endif
				if (!ChronalVortex.Is_Active() && Percent_Chance(Rule.VortexChance * 100)) {
					int x = Random_Pick(0, Map.MapCellWidth-1);
					int y = Random_Pick(0, Map.MapCellHeight-1);
					ChronalVortex.Appear(Cell_Coord(XY_Cell(Map.MapCellX + x, Map.MapCellY + y)));

//					if (Percent_Chance(50)) {
//						ChronalVortex.Appear(Cell_Coord(oldcell));
//					} else {
//						ChronalVortex.Appear(Cell_Coord(cell));
//					}
				}

				break;
			}
	}

	/*
	** Maybe trigger an achivement. ST - 12/2/2019 11:25AM
	*/
	if (IsHuman && fired && what) {
		On_Achievement_Event(this, "SUPERWEAPON_FIRED", what);
	}

	return(true);
}


/***********************************************************************************************
 * HouseClass::Place_Object -- Places the object (building) at location specified.             *
 *                                                                                             *
 *    This routine is called when a building has been produced and now must be placed on       *
 *    the map. When the player clicks on the map, this routine is ultimately called when the   *
 *    event passes through the event queue system.                                             *
 *                                                                                             *
 * INPUT:   type  -- The object type to place. The actual object is lifted from the sidebar.   *
 *                                                                                             *
 *                                                                                             *
 *          cell  -- The location to place the object on the map.                              *
 *                                                                                             *
 * OUTPUT:  Was the placement successful?                                                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/18/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
extern void On_Ping(const HouseClass* player_ptr, COORDINATE coord);

bool HouseClass::Place_Object(RTTIType type, CELL cell)
{
	assert(Houses.ID(this) == ID);

	TechnoClass * tech = 0;
	FactoryClass * factory = Fetch_Factory(type);

	/*
	**	Only if there is a factory active for this type, can it be "placed".
	**	In the case of a missing factory, then this request is completely bogus --
	**	ignore it. This might occur if, between two events to exit the same
	**	object, the mouse was clicked on the sidebar to start building again.
	**	The second placement event should NOT try to place the object that is
	**	just starting construction.
	*/
	if (factory && factory->Has_Completed()) {
		tech = factory->Get_Object();

		if (cell == -1) {
			TechnoClass * pending = factory->Get_Object();
			if (pending != NULL) {

#ifdef FIXIT_HELI_LANDING
				/*
				**	Try to find a place for the object to appear from. For helicopters, it has the
				**	option of finding a nearby helipad if no helipads are free.
				*/
				TechnoClass * builder = pending->Who_Can_Build_Me(false, false);
				if (builder == NULL && pending->What_Am_I() == RTTI_AIRCRAFT && !((AircraftClass *)pending)->Class->IsFixedWing) {
					builder = pending->Who_Can_Build_Me(true, false);

				}
#else
				bool intheory = false;
				if (pending->What_Am_I() == RTTI_AIRCRAFT) {

					/*
					** BG hack - helicopters don't need a specific building to
					** emerge from, in fact, they'll land next to a building if
					** need be.
					*/
					if( !((AircraftClass *)pending)->Class->IsFixedWing) {
						intheory = true;
					}
				}
				TechnoClass * builder = pending->Who_Can_Build_Me(intheory, false);
#endif
				TechnoTypeClass const *object_type = pending->Techno_Type_Class();
				if (builder != NULL && builder->Exit_Object(pending)) {

					/*
					**	Since the object has left the factory under its own power, delete
					**	the production manager tied to this slot in the sidebar. Its job
					**	has been completed.
					*/
					factory->Set_Is_Blocked(false);
					factory->Completed();
					Abandon_Production(type);

					/*
					** Could be tied to an achievement. ST - 11/11/2019 11:56AM
					*/
					if (IsHuman) {
						if (object_type) {
							On_Achievement_Event(this, "UNIT_CONSTRUCTED", object_type->IniName);
						}
						if (pending->IsActive) {
							On_Ping(this, pending->Center_Coord());
						}
					}

					switch (pending->What_Am_I()) {
						case RTTI_UNIT:
							JustBuiltUnit = ((UnitClass*)pending)->Class->Type;
							IsBuiltSomething = true;
							break;

						case RTTI_VESSEL:
							JustBuiltVessel = ((VesselClass*)pending)->Class->Type;
							IsBuiltSomething = true;
							break;

						case RTTI_INFANTRY:
							JustBuiltInfantry = ((InfantryClass*)pending)->Class->Type;
							IsBuiltSomething = true;
							break;

						case RTTI_BUILDING:
							JustBuiltStructure = ((BuildingClass*)pending)->Class->Type;
							IsBuiltSomething = true;
							break;

						case RTTI_AIRCRAFT:
							JustBuiltAircraft = ((AircraftClass*)pending)->Class->Type;
							IsBuiltSomething = true;
							break;
					}
				} else {
					/*
					**	The object could not leave under it's own power. Just wait
					**	until the player tries to place the object again.
					*/
					
					/*
					** Flag that it's blocked so we can re-try the exit later.
					** This would have been a bad idea under the old peer-peer code since it would have pumped events into
					** the queue too often. ST - 2/25/2020 11:56AM
					*/
					factory->Set_Is_Blocked(true);
					return(false);
				}
			}

		} else {
			if (tech) {
				TechnoClass * builder = tech->Who_Can_Build_Me(false, false);
				if (builder) {

					builder->Transmit_Message(RADIO_HELLO, tech);
					if (tech->Unlimbo(Cell_Coord(cell))) {
						factory->Completed();
						Abandon_Production(type);

						if (PlayerPtr == this) {
							Sound_Effect(VOC_PLACE_BUILDING_DOWN);
							Map.Set_Cursor_Shape(0);
							Map.PendingObjectPtr = 0;
							Map.PendingObject = 0;
							Map.PendingHouse = HOUSE_NONE;
						}
						return(true);
					} else {
						if (this == PlayerPtr) {
							Speak(VOX_DEPLOY);
						}
					}
					builder->Transmit_Message(RADIO_OVER_OUT);
				}
				return(false);

			} else {

				// Play a bad sound here?
				return(false);
			}
		}
	}

	return(true);
}


/***********************************************************************************************
 * HouseClass::Manual_Place -- Inform display system of building placement mode.               *
 *                                                                                             *
 *    This routine will inform the display system that building placement mode has begun.      *
 *    The cursor will be created that matches the layout of the building shape.                *
 *                                                                                             *
 * INPUT:   builder  -- The factory that is building this object.                              *
 *                                                                                             *
 *          object   -- The building that is going to be placed down on the map.               *
 *                                                                                             *
 * OUTPUT:  Was the building placement mode successfully initiated?                            *
 *                                                                                             *
 * WARNINGS:   This merely adjusts the cursor shape. Nothing that affects networked games      *
 *             is affected.                                                                    *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/04/1995 JLB : Created.                                                                 *
 *   05/30/1995 JLB : Uses the Bib_And_Offset() function to determine bib size.                *
 *=============================================================================================*/
bool HouseClass::Manual_Place(BuildingClass * builder,  BuildingClass * object)
{
	assert(Houses.ID(this) == ID);

	if (this == PlayerPtr && !Map.PendingObject && builder && object) {
		/*
		**	Ensures that object selection doesn't remain when
		**	building placement takes place.
		*/
		Unselect_All();

		Map.Repair_Mode_Control(0);
		Map.Sell_Mode_Control(0);

		Map.PendingObject = object->Class;
		Map.PendingObjectPtr = object;
		Map.PendingHouse = Class->House;

		Map.Set_Cursor_Shape(object->Occupy_List(true));
		Map.Set_Cursor_Pos(Coord_Cell(builder->Coord));
		builder->Mark(MARK_CHANGE);
		return(true);
	}
	return(false);
}


/***************************************************************************
 * HouseClass::Clobber_All -- removes all objects for this house				*
 *                                                                         *
 * INPUT:                                                                  *
 *      none.                                                              *
 *                                                                         *
 * OUTPUT:                                                                 *
 *      none.                                                              *
 *                                                                         *
 * WARNINGS:                                                               *
 *      This routine removes the house itself, so the multiplayer code		*
 *		  must not rely on there being "empty" houses lying around.				*
 *                                                                         *
 * HISTORY:                                                                *
 *   05/16/1995 BRR : Created.                                             *
 *   06/09/1995 JLB : Handles aircraft.                                    *
 *=========================================================================*/
void HouseClass::Clobber_All(void)
{
	assert(Houses.ID(this) == ID);

	int i;

	for (i = 0; i < ::Aircraft.Count(); i++) {
		if (::Aircraft.Ptr(i)->House == this) {
			delete ::Aircraft.Ptr(i);
			i--;
		}
	}
	for (i = 0; i < ::Units.Count(); i++) {
		if (::Units.Ptr(i)->House == this) {
			delete ::Units.Ptr(i);
			i--;
		}
	}
	for (i = 0; i < ::Vessels.Count(); i++) {
		if (::Vessels.Ptr(i)->House == this) {
			delete ::Vessels.Ptr(i);
			i--;
		}
	}
	for (i = 0; i < Infantry.Count(); i++) {
		if (Infantry.Ptr(i)->House == this) {
			delete Infantry.Ptr(i);
			i--;
		}
	}
	for (i = 0; i < Buildings.Count(); i++) {
		if (Buildings.Ptr(i)->House == this) {
			delete Buildings.Ptr(i);
			i--;
		}
	}
	for (i = 0; i < TeamTypes.Count(); i++) {
		if (TeamTypes.Ptr(i)->House == Class->House) {
			delete TeamTypes.Ptr(i);
			i--;
		}
	}
	for (i = 0; i < Triggers.Count(); i++) {
		if (Triggers.Ptr(i)->Class->House == Class->House) {
			delete Triggers.Ptr(i);
			i--;
		}
	}
	for (i = 0; i < TriggerTypes.Count(); i++) {
		if (TriggerTypes.Ptr(i)->House == Class->House) {
			delete TriggerTypes.Ptr(i);
			i--;
		}
	}

	delete this;
}


/***********************************************************************************************
 * HouseClass::Detach -- Removes specified object from house tracking systems.                 *
 *                                                                                             *
 *    This routine is called when an object is to be removed from the game system. If the      *
 *    specified object is part of the house tracking system, then it will be removed.          *
 *                                                                                             *
 * INPUT:   target   -- The target value of the object that is to be removed from the game.    *
 *                                                                                             *
 *          all      -- Is the target going away for good as opposed to just cloaking/hiding?  *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/18/1995 JLB : commented                                                                *
 *=============================================================================================*/
void HouseClass::Detach(TARGET target, bool )
{
	assert(Houses.ID(this) == ID);

	if (ToCapture == target) {
		ToCapture = TARGET_NONE;
	}

	if (Is_Target_Trigger(target)) {
		HouseTriggers[ID].Delete(As_Trigger(target));
	}
}


/***********************************************************************************************
 * HouseClass::Does_Enemy_Building_Exist -- Checks for enemy building of specified type.       *
 *                                                                                             *
 *    This routine will examine the enemy houses and if there is a building owned by one       *
 *    of those house, true will be returned.                                                   *
 *                                                                                             *
 * INPUT:   btype -- The building type to check for.                                           *
 *                                                                                             *
 * OUTPUT:  Does a building of the specified type exist for one of the enemy houses?           *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/23/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::Does_Enemy_Building_Exist(StructType btype) const
{
	assert(Houses.ID(this) == ID);

	int bflag = 1L << btype;
	for (HousesType index = HOUSE_FIRST; index < HOUSE_COUNT; index++) {
		HouseClass * house = HouseClass::As_Pointer(index);

		if (house && !Is_Ally(house) && (house->ActiveBScan & bflag) != 0) {
			return(true);
		}
	}
	return(false);
}


/***********************************************************************************************
 * HouseClass::Suggest_New_Object -- Determine what would the next buildable object be.        *
 *                                                                                             *
 *    This routine will examine the house status and return with a techno type pointer to      *
 *    the object type that it thinks should be created. The type is restricted to match the    *
 *    type specified. Typical use of this routine is by computer controlled factories.         *
 *                                                                                             *
 * INPUT:   objecttype  -- The type of object to restrict the scan for.                        *
 *                                                                                             *
 *          kennel      -- Is this from a kennel? There are special hacks to ensure that only  *
 *                         dogs can be produced from a kennel.                                 *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to a techno type for the object type that should be         *
 *          created. If no object should be created, then NULL is returned.                    *
 *                                                                                             *
 * WARNINGS:   This is a time consuming routine. Only call when necessary.                     *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/23/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
TechnoTypeClass const * HouseClass::Suggest_New_Object(RTTIType objecttype, bool kennel) const
{
	assert(Houses.ID(this) == ID);

	TechnoTypeClass const * techno = NULL;

	switch (objecttype) {
		case RTTI_AIRCRAFT:
		case RTTI_AIRCRAFTTYPE:
			if (BuildAircraft != AIRCRAFT_NONE) {
				return(&AircraftTypeClass::As_Reference(BuildAircraft));
			}
			return(NULL);

		case RTTI_VESSEL:
		case RTTI_VESSELTYPE:
			if (BuildVessel != VESSEL_NONE) {
				return(&VesselTypeClass::As_Reference(BuildVessel));
			}
			return(NULL);

		/*
		**	Unit construction is based on the rule that up to twice the number required
		**	to fill all teams will be created.
		*/
		case RTTI_UNIT:
		case RTTI_UNITTYPE:
			if (BuildUnit != UNIT_NONE) {
				return(&UnitTypeClass::As_Reference(BuildUnit));
			}
			return(NULL);

		/*
		**	Infantry construction is based on the rule that up to twice the number required
		**	to fill all teams will be created.
		*/
		case RTTI_INFANTRY:
		case RTTI_INFANTRYTYPE:
			if (BuildInfantry != INFANTRY_NONE) {
				if (kennel && BuildInfantry != INFANTRY_DOG) return(NULL);
				if (!kennel && BuildInfantry == INFANTRY_DOG) return(NULL);
				return(&InfantryTypeClass::As_Reference(BuildInfantry));
			}
			return(NULL);

		/*
		**	Building construction is based upon the preconstruction list.
		*/
		case RTTI_BUILDING:
		case RTTI_BUILDINGTYPE:
			if (BuildStructure != STRUCT_NONE) {
				return(&BuildingTypeClass::As_Reference(BuildStructure));
			}
			return(NULL);
	}
	return(techno);
}


/***********************************************************************************************
 * HouseClass::Flag_Remove -- Removes the flag from the specified target.                      *
 *                                                                                             *
 *    This routine will remove the flag attached to the specified target object or cell.       *
 *    Call this routine before placing the object down. This is called inherently by the       *
 *    the Flag_Attach() functions.                                                             *
 *                                                                                             *
 * INPUT:   target   -- The target that the flag was attached to but will be removed from.     *
 *                                                                                             *
 *          set_home -- if true, clears the flag's waypoint designation                        *
 *                                                                                             *
 * OUTPUT:  Was the flag successfully removed from the specified target?                       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/23/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::Flag_Remove(TARGET target, bool set_home)
{
	assert(Houses.ID(this) == ID);

	bool rc = false;

	if (Target_Legal(target)) {

		/*
		**	Remove the flag from a unit
		*/
		UnitClass * object = As_Unit(target);
		if (object) {
			rc = object->Flag_Remove();
			if (rc && FlagLocation == target) {
				FlagLocation = TARGET_NONE;
			}

		} else {

			/*
			**	Remove the flag from a cell
			*/
			CELL cell = As_Cell(target);
			if (Map.In_Radar(cell)) {
				rc = Map[cell].Flag_Remove();
				if (rc && FlagLocation == target) {
					FlagLocation = TARGET_NONE;
				}
			}
		}

		/*
		**	Handle the flag home cell:
		**	If 'set_home' is set, clear the home value & the cell's overlay
		*/
		if (set_home) {
			if (FlagHome != 0) {
				Map[FlagHome].Overlay = OVERLAY_NONE;
				Map.Flag_Cell(FlagHome);
				FlagHome = 0;
			}
		}
	}
	return(rc);
}


/***********************************************************************************************
 * HouseClass::Flag_Attach -- Attach flag to specified cell (or thereabouts).                  *
 *                                                                                             *
 *    This routine will attach the house flag to the location specified. If the location       *
 *    cannot contain the flag, then a suitable nearby location will be selected.               *
 *                                                                                             *
 * INPUT:   cell  -- The desired cell location to place the flag.                              *
 *                                                                                             *
 *          set_home -- if true, resets the flag's waypoint designation                        *
 *                                                                                             *
 * OUTPUT:  Was the flag successfully placed?                                                  *
 *                                                                                             *
 * WARNINGS:   The cell picked for the flag might very likely not be the cell requested.       *
 *             Check the FlagLocation value to determine the final cell resting spot.          *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/23/1995 JLB : Created.                                                                 *
 *   10/08/1996 JLB : Uses map nearby cell scanning handler.                                   *
 *=============================================================================================*/
bool HouseClass::Flag_Attach(CELL cell, bool set_home)
{
	assert(Houses.ID(this) == ID);

	bool rc;
	bool clockwise;

	/*
	**	Randomly decide if we're going to search cells clockwise or counter-
	**	clockwise
	*/
	clockwise = Percent_Chance(50);

	/*
	**	Only continue if this cell is a legal placement cell.
	*/
	if (Map.In_Radar(cell)) {

		/*
		**	If the flag already exists, then it must be removed from the object
		**	it is attached to.
		*/
		Flag_Remove(FlagLocation, set_home);

		/*
		**	Attach the flag to the cell specified. If it can't be placed, then pick
		**	a nearby cell where it can be placed.
		*/
		CELL newcell = cell;
		rc = Map[newcell].Flag_Place(Class->House);
		if (!rc) {
			newcell = Map.Nearby_Location(cell, SPEED_TRACK, -1, MZONE_NORMAL, true);
			if (newcell != 0) {
				rc = Map[newcell].Flag_Place(Class->House);
			}

#ifdef OBSOLETE
			/*
			**	Loop for increasing distance from the desired cell.
			**	For each distance, randomly pick a starting direction.  Between
			**	this and the clockwise/counterclockwise random value, the flag
			**	should appear to be placed fairly randomly.
			*/
			for (int dist = 1; dist < 32; dist++) {
				FacingType fcounter;
				FacingType rot;

				/*
				**	Clockwise search.
				*/
				if (clockwise) {
					rot = Random_Pick(FACING_N, FACING_NW);
					for (fcounter = FACING_N; fcounter <= FACING_NW; fcounter++) {
						newcell = Coord_Cell(Coord_Move(Cell_Coord(cell), Facing_Dir(rot), dist*256));
						if (Map.In_Radar(newcell) && Map[newcell].Flag_Place(Class->House)) {
							dist = 32;
							rc = true;
							break;
						}
						rot++;
						if (rot > FACING_NW) rot = FACING_N;
					}
				} else {

					/*
					**	Counter-clockwise search
					*/
					rot = Random_Pick(FACING_N, FACING_NW);
					for (fcounter = FACING_NW; fcounter >= FACING_N; fcounter--) {
						newcell = Coord_Cell(Coord_Move(Cell_Coord(cell), Facing_Dir(rot), dist*256));
						if (Map.In_Radar(newcell) && Map[newcell].Flag_Place(Class->House)) {
							dist = 32;
							rc = true;
							break;
						}
						rot--;
						if (rot < FACING_N)
							rot = FACING_NW;
					}
				}
			}
#endif
		}

		/*
		**	If we've found a spot for the flag, place the flag at the new cell.
		**	if 'set_home' is set, OR this house has no current flag home cell,
		**	mark that cell as this house's flag home cell. Otherwise fall back
		**	on returning the flag to its home.
		*/
		if (rc) {
			FlagLocation = As_Target(newcell);

			if (set_home || FlagHome == 0) {
				Map[newcell].Overlay = OVERLAY_FLAG_SPOT;
				Map[newcell].OverlayData = 0;
				Map[newcell].Recalc_Attributes();
				FlagHome = newcell;
			}
		}
		else if (FlagHome != 0) {
			rc = Map[FlagHome].Flag_Place(Class->House);
		}

		return(rc);
	}
	return(false);
}


/***********************************************************************************************
 * HouseClass::Flag_Attach -- Attaches the house flag the specified unit.                      *
 *                                                                                             *
 *    This routine will attach the house flag to the specified unit. This routine is called    *
 *    when a unit drives over a cell containing a flag.                                        *
 *                                                                                             *
 * INPUT:   object   -- Pointer to the object that the house flag is to be attached to.        *
 *                                                                                             *
 *          set_home -- if true, clears the flag's waypoint designation                        *
 *                                                                                             *
 * OUTPUT:  Was the flag attached successfully?                                                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/23/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::Flag_Attach(UnitClass * object, bool set_home)
{
	assert(Houses.ID(this) == ID);

	if (object && !object->IsInLimbo) {
		Flag_Remove(FlagLocation, set_home);

		/*
		**	Attach the flag to the object.
		*/
		object->Flag_Attach(Class->House);
		FlagLocation = object->As_Target();
		return(true);
	}
	return(false);
}

extern void On_Defeated_Message(const char* message, float timeout_seconds);

/***************************************************************************
 * HouseClass::MPlayer_Defeated -- multiplayer; house is defeated          *
 *                                                                         *
 * INPUT:                                                                  *
 *      none.                                                              *
 *                                                                         *
 * OUTPUT:                                                                 *
 *      none.                                                              *
 *                                                                         *
 * WARNINGS:                                                               *
 *      none.                                                              *
 *                                                                         *
 * HISTORY:                                                                *
 *   05/25/1995 BRR : Created.                                             *
 *=========================================================================*/
void HouseClass::MPlayer_Defeated(void)
{
	assert(Houses.ID(this) == ID);

	char txt[80];
	int i,j;
	unsigned char id;
	HouseClass * hptr;
	HouseClass * hptr2;
	int num_alive;
	int num_humans;
	int all_allies;

	/*
	**	Set the defeat flag for this house
	*/
	IsDefeated = true;

	/*
	**	If this is a computer controlled house, then all computer controlled
	**	houses become paranoid.
	*/
	if (IQ == Rule.MaxIQ && !IsHuman && Rule.IsComputerParanoid) {
		Computer_Paranoid();
	}

	/*
	**	Remove this house's flag & flag home cell
	*/
	if (Special.IsCaptureTheFlag) {
		if (FlagLocation) {
			Flag_Remove(FlagLocation, true);
		} else {
			if (FlagHome != 0) {
				Flag_Remove(FlagHome, true);
			}
		}
	}

	/*
	**	Remove any one-time superweapons the player might have.
	*/
	for (i = SPC_FIRST; i < SPC_COUNT; i++) {
		SuperWeapon[i].Remove(true);
	}

	/*
	**	If this is me:
	**	- Set MPlayerObiWan, so I can only send messages to all players, and
	**	  not just one (so I can't be obnoxiously omnipotent)
	**	- Reveal the map
	**	- Add my defeat message
	*/
	if (PlayerPtr == this) {
		Session.ObiWan = 1;
		HidPage.Clear();
		Map.Flag_To_Redraw(true);

		/*
		**	Pop up a message showing that I was defeated
		*/
		sprintf(txt, Text_String(TXT_PLAYER_DEFEATED), IniName);
		if (Session.Type == GAME_NORMAL) {
			Session.Messages.Add_Message(NULL, 0, txt, Session.ColorIdx,
				TPF_6PT_GRAD|TPF_USE_GRAD_PAL|TPF_FULLSHADOW, Rule.MessageDelay * TICKS_PER_MINUTE);
		}
		Map.Flag_To_Redraw(false);
		if (Session.Type == GAME_GLYPHX_MULTIPLAYER) {
			int timeout = Rule.MessageDelay * TICKS_PER_MINUTE;
			On_Defeated_Message(txt, timeout * 60.0f / TICKS_PER_MINUTE);
			Sound_Effect(VOC_INCOMING_MESSAGE);
		}

	} else {

		/*
		**	If it wasn't me, find out who was defeated
		*/
		if (IsHuman) {
			sprintf (txt, Text_String(TXT_PLAYER_DEFEATED), IniName);

			//Session.Messages.Add_Message(NULL, 0, txt, RemapColor,
			//	TPF_6PT_GRAD | TPF_USE_GRAD_PAL | TPF_FULLSHADOW, Rule.MessageDelay * TICKS_PER_MINUTE);
			Map.Flag_To_Redraw(false);
			RedrawOptionsMenu = true;

			int timeout = Rule.MessageDelay * TICKS_PER_MINUTE;
			On_Defeated_Message(txt, timeout * 60.0f / TICKS_PER_MINUTE);
			Sound_Effect(VOC_INCOMING_MESSAGE);
		}
	}

	/*
	**	Find out how many players are left alive.
	*/
	num_alive = 0;
	num_humans = 0;
	for (i = 0; i < Session.MaxPlayers; i++) {
		hptr = HouseClass::As_Pointer((HousesType)(HOUSE_MULTI1 + i));
		if (hptr && !hptr->IsDefeated) {
			if (hptr->IsHuman) {
				num_humans++;
			}
			num_alive++;
		}
	}

	/*
	**	If all the houses left alive are allied with each other, then in reality
	**	there's only one player left:
	*/
	all_allies = 1;
	for (i = 0; i < Session.MaxPlayers; i++) {

		/*
		**	Get a pointer to this house
		*/
		hptr = HouseClass::As_Pointer((HousesType)(HOUSE_MULTI1 + i));
		if (!hptr || hptr->IsDefeated)
			continue;

		/*
		**	Loop through all houses; if there's one left alive that this house
		**	isn't allied with, then all_allies will be false
		*/
		for (j = 0; j < Session.MaxPlayers; j++) {
			hptr2 = HouseClass::As_Pointer((HousesType)(HOUSE_MULTI1 + j));
			if (!hptr2) {
				continue;
			}

			if (!hptr2->IsDefeated && !hptr->Is_Ally(hptr2)) {
				all_allies = 0;
				break;
			}
		}
		if (!all_allies) {
			break;
		}
	}

	/*
	**	If all houses left are allies, set 'num_alive' to 1; game over.
	*/
	if (all_allies) {
		num_alive = 1;
	}

	/*
	**	If there's only one human player left or no humans left, the game is over:
	**	- Determine whether this player wins or loses, based on the state of the
	**	  player's IsDefeated flag
	**	- Find all players' indices in the Session.Score array
	**	- Tally up scores for this game
	*/
	// AI-ONLY / SPECTATOR MODE: don't end the game when num_humans==0.
	// In AIOnlyMode the player's house is flipped to AI (IsHuman=false),
	// so that count is always zero — without this guard the game would
	// end immediately. Only terminate when a true "one faction left"
	// condition fires (num_alive==1). Lets the player spectate the AIs
	// fight to the end. Manual ESC quit still works.
	bool end_now = (num_alive == 1);
	if (!AIBoost.AIOnlyMode && num_humans == 0) end_now = true;

	if (end_now) {
		if (PlayerPtr->IsDefeated) {
			PlayerLoses = true;
		} else {
			PlayerWins = true;
		}

		/*
		** Add up the scores
		*/
		Tally_Score();

		/*
		**	Destroy all the IPX connections, since we have to go through the rest
		**	of the Main_Loop() before we detect that the game is over, and we'll
		**	end up waiting for frame sync packets from the other machines.
		*/
		if (Session.Type==GAME_IPX || Session.Type == GAME_INTERNET) {
			i = 0;
			while (Ipx.Num_Connections() && (i++ < 1000) ) {
				id = Ipx.Connection_ID(0);
				Ipx.Delete_Connection(id);
			}
			Session.NumPlayers = 0;
		}

#if(TEN)
		//
		// Tell the TEN server who won
		//
		if (Session.Type == GAME_TEN) {
			Send_TEN_Win_Packet();
		}
#endif	// TEN

#if(MPATH)
		//
		// Tell the MPATH server who won
		//
		if (Session.Type == GAME_MPATH) {
			FILE *fp;

			fp = fopen("winner.txt","wt");
			if (fp) {
				for (i = 0; i < Session.Players.Count(); i++) {
					hptr = HouseClass::As_Pointer(Session.Players[i]->Player.ID);
					if (!hptr->IsDefeated) {
						fprintf(fp,"%s\n",hptr->IniName);
					}
				}
				fclose(fp);
			}
		}
#endif	// MPATH

	}
}


/***************************************************************************
 * HouseClass::Tally_Score -- Fills in the score system for this round     *
 *                                                                         *
 * INPUT:                                                                  *
 *		none.																						*
 *                                                                         *
 * OUTPUT:                                                                 *
 *		none.																						*
 *                                                                         *
 * WARNINGS:                                                               *
 *		none.																						*
 *                                                                         *
 * HISTORY:                                                                *
 *   11/29/1995 BRR : Created.                                             *
 *=========================================================================*/
void HouseClass::Tally_Score(void)
{
	HousesType house;
	HousesType house2;
	HouseClass * hptr;
	int score_index;
	int i,j,k;
	int max_index;
	int max_count;
	int count;

	/*
	** Loop through all houses, tallying up each player's score
	*/
	for (house = HOUSE_FIRST; house < HOUSE_COUNT; house++) {
		hptr = HouseClass::As_Pointer(house);
		/*
		** Skip this house if it's not human.
		*/
		if (!hptr || !hptr->IsHuman) {
			continue;
		}
		/*
		** Now find out where this player is in the score array
		*/
		score_index = -1;
		for (i = 0; i < Session.NumScores; i++) {
			if (!stricmp(hptr->IniName, Session.Score[i].Name)) {
				score_index = i;
				break;
			}
		}

		/*
		**	If the index is still -1, the name wasn't found; add a new entry.
		*/
		if (score_index == -1) {
			/*
			** Just add this player to the end of the array, if there's room
			*/
			if (Session.NumScores < MAX_MULTI_NAMES) {
				score_index = Session.NumScores;
				Session.NumScores++;
			}
			/*
			** If there's not room, we have to remove somebody.
			**	For each player in the scores array, count the # of '-1' entries
			**	from this game backwards; the one with the most is the one that
			**	hasn't played the longest; replace him with this new guy.
			*/
			else {
				max_index = 0;
				max_count = 0;
				for (j = 0; j < Session.NumScores; j++) {
					count = 0;
					for (k = Session.NumScores - 1; k >= 0; k--) {
						if (Session.Score[j].Kills[k]==-1) {
							count++;
						}
						else {
							break;
						}
					}
					if (count > max_count) {
						max_count = count;
						max_index = j;
					}
				}
				score_index = max_index;
			}

			/*
			**	Initialize this new score entry
			*/
			Session.Score[score_index].Wins = 0;
			strcpy (Session.Score[score_index].Name, hptr->IniName);
			for (j = 0; j < MAX_MULTI_GAMES; j++)
				Session.Score[score_index].Kills[j] = -1;
		}

		/*
		**	Init this player's Kills to 0 (-1 means he didn't play this round;
		**	0 means he played but got no kills).
		*/
		Session.Score[score_index].Kills[Session.CurGame] = 0;

		/*
		**	Init this player's color to his last-used color index
		*/
		Session.Score[score_index].Color = hptr->RemapColor;

		/*
		**	If this house was undefeated, it must have been the winner.
		** (If no human houses are undefeated, the computer won.)
		*/
		if (!hptr->IsDefeated) {
			Session.Score[score_index].Wins++;
			Session.Winner = score_index;
		}

		/*
		**	Tally up all kills for this player
		*/
		for (house2 = HOUSE_FIRST; house2 < HOUSE_COUNT; house2++) {
			Session.Score[score_index].Kills[Session.CurGame] += hptr->UnitsKilled[house2];
			Session.Score[score_index].Kills[Session.CurGame] += hptr->BuildingsKilled[house2];
		}
	}
}


/***************************************************************************
 * HouseClass::Blowup_All -- blows up everything                           *
 *                                                                         *
 * INPUT:                                                                  *
 *      none.                                                              *
 *                                                                         *
 * OUTPUT:                                                                 *
 *      none.                                                              *
 *                                                                         *
 * WARNINGS:                                                               *
 *      none.                                                              *
 *                                                                         *
 * HISTORY:                                                                *
 *   05/16/1995 BRR : Created.                                             *
 *   06/09/1995 JLB : Handles aircraft.                                    *
 *   05/07/1996 JLB : Handles ships.                                       *
 *=========================================================================*/
void HouseClass::Blowup_All(void)
{
	assert(Houses.ID(this) == ID);

	int i;
	int damage;
	UnitClass * uptr;
	InfantryClass * iptr;
	BuildingClass * bptr;
	int count;
	WarheadType warhead;

	/*
	**	Find everything owned by this house & blast it with a huge amount of damage
	**	at zero range.  Do units before infantry, so the units' drivers are killed
	**	too.  Using Explosion_Damage is like dropping a big bomb right on the
	**	object; it will also damage anything around it.
	*/
	for (i = 0; i < ::Units.Count(); i++) {
		if (::Units.Ptr(i)->House == this && !::Units.Ptr(i)->IsInLimbo) {
			uptr = ::Units.Ptr(i);

			/*
			**	Some units can't be killed with one shot, so keep damaging them until
			**	they're gone.  The unit will destroy itself, and put an infantry in
			**	its place.  When the unit destroys itself, decrement 'i' since
			**	its pointer will be removed from the active pointer list.
			*/
			count = 0;
			while (::Units.Ptr(i)==uptr && uptr->Strength) {

				// MBL 06.22.2020 RA: Not all aircraft die in this case; See https://jaas.ea.com/browse/TDRA-6840
				// Likely due to damage biasing based on RA factions and/or difficulty settings
				// Applying this to units (vehicles), ships, buildings, and infantry, too
				//
				// damage = uptr->Strength; // Original
				damage = 0x7fff; // Copied from TD

				uptr->Take_Damage(damage, 0, WARHEAD_HE, NULL, true);
				count++;
				if (count > 5 && uptr->IsActive) {
					delete uptr;
					break;
				}
			}
			i--;
		}
	}

	/*
	**	Destroy all aircraft owned by this house.
	*/
	for (i = 0; i < ::Aircraft.Count(); i++) {
		if (::Aircraft.Ptr(i)->House == this && !::Aircraft.Ptr(i)->IsInLimbo) {
			AircraftClass * aptr = ::Aircraft.Ptr(i);

			// MBL 06.22.2020 RA: Not all aircraft die in this case; See https://jaas.ea.com/browse/TDRA-6840
			// Likely due to damage biasing based on RA factions and/or difficulty settings
			// Applying this to units (vehicles), ships, buildings, and infantry, too
			//
			// damage = aptr->Strength; // Original
			damage = 0x7fff; // Copied from TD

			aptr->Take_Damage(damage, 0, WARHEAD_HE, NULL, true);
			if (!aptr->IsActive) {
				i--;
			}
		}
	}

	/*
	**	Destroy all vessels owned by this house.
	*/
	for (i = 0; i < ::Vessels.Count(); i++) {
		if (::Vessels.Ptr(i)->House == this && !::Vessels.Ptr(i)->IsInLimbo) {
			VesselClass * vptr = ::Vessels.Ptr(i);

			// MBL 06.22.2020 RA: Not all aircraft die in this case; See https://jaas.ea.com/browse/TDRA-6840
			// Likely due to damage biasing based on RA factions and/or difficulty settings
			// Applying this to units (vehicles), ships, buildings, and infantry, too
			//
			// damage = vptr->Strength; // Original
			damage = 0x7fff; // Copied from TD 

			vptr->Take_Damage(damage, 0, WARHEAD_HE, NULL, true);
			if (!vptr->IsActive) {
				i--;
			}
		}
	}

	/*
	**	Buildings don't delete themselves when they die; they shake the screen
	**	and begin a countdown, so don't decrement 'i' when it's destroyed.
	*/
	for (i = 0; i < Buildings.Count(); i++) {
		if (Buildings.Ptr(i)->House == this && !Buildings.Ptr(i)->IsInLimbo) {
			bptr = Buildings.Ptr(i);

			count = 0;
			while (Buildings.Ptr(i)==bptr && bptr->Strength) {

				// MBL 06.22.2020 RA: Not all aircraft die in this case; See https://jaas.ea.com/browse/TDRA-6840
				// Likely due to damage biasing based on RA factions and/or difficulty settings
				// Applying this to units (vehicles), ships, buildings, and infantry, too
				//
				// damage = bptr->Strength; // Original
				damage = 0x7fff; // Copied from TD 

				bptr->Take_Damage(damage, 0, WARHEAD_HE, NULL, true);
				count++;
				if (count > 5) {
					delete bptr;
					break;
				}
			}
		}
	}

	/*
	**	Infantry don't delete themselves when they die; they go into a death-
	**	animation sequence, so there's no need to decrement 'i' when they die.
	**	Infantry should die by different types of warheads, so their death
	**	anims aren't all synchronized.
	*/
	for (i = 0; i < Infantry.Count(); i++) {
		if (Infantry.Ptr(i)->House == this && !Infantry.Ptr(i)->IsInLimbo) {
			iptr = Infantry.Ptr(i);

			count = 0;
			while (Infantry.Ptr(i)==iptr && iptr->Strength) {

				// MBL 06.22.2020 RA: Not all aircraft die in this case; See https://jaas.ea.com/browse/TDRA-6840
				// Likely due to damage biasing based on RA factions and/or difficulty settings
				// Applying this to units (vehicles), ships, buildings, and infantry, too
				//
				// damage = iptr->Strength; // Original
				damage = 0x7fff; // Copied from TD 

				warhead = Random_Pick(WARHEAD_SA, WARHEAD_FIRE);
				iptr->Take_Damage(damage, 0, warhead, NULL, true);

				count++;
				if (count > 5) {
					delete iptr;
					break;
				}
			}
		}
	}
}


/***********************************************************************************************
 * HouseClass::Flag_To_Die -- Flags the house to blow up soon.                                 *
 *                                                                                             *
 *    When this routine is called, the house will blow up after a period of time. Typically    *
 *    this is called when the flag is captured or the HQ destroyed.                            *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Was the house flagged to blow up?                                                  *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/20/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::Flag_To_Die(void)
{
	assert(Houses.ID(this) == ID);

	if (!IsToWin && !IsToDie && !IsToLose) {
		IsToDie = true;
		BorrowedTime = TICKS_PER_MINUTE * Rule.SavourDelay;
	}
	return(IsToDie);
}


/***********************************************************************************************
 * HouseClass::Flag_To_Win -- Flags the house to win soon.                                     *
 *                                                                                             *
 *    When this routine is called, the house will be declared the winner after a period of     *
 *    time.                                                                                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Was the house flagged to win?                                                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/20/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::Flag_To_Win(void)
{
	assert(Houses.ID(this) == ID);

	if (!IsToWin && !IsToDie && !IsToLose) {
		IsToWin = true;
		BorrowedTime = TICKS_PER_MINUTE * Rule.SavourDelay;
	}
	return(IsToWin);
}


/***********************************************************************************************
 * HouseClass::Flag_To_Lose -- Flags the house to die soon.                                    *
 *                                                                                             *
 *    When this routine is called, it will spell the doom of this house. In a short while      *
 *    all of the object owned by this house will explode. Typical use of this routine is when  *
 *    the flag has been captured or the command vehicle has been destroyed.                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Has the doom been initiated?                                                       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/12/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::Flag_To_Lose(void)
{
	assert(Houses.ID(this) == ID);

	IsToWin = false;
	if (!IsToDie && !IsToLose) {
		IsToLose = true;
		BorrowedTime = TICKS_PER_MINUTE * Rule.SavourDelay;
	}
	return(IsToLose);
}


/***********************************************************************************************
 * HouseClass::Init_Data -- Initializes the multiplayer color data.                            *
 *                                                                                             *
 *    This routine is called when initializing the color and remap data for this house. The    *
 *    primary user of this routine is the multiplayer version of the game, especially for		  *
 *    saving & loading multiplayer games.																		  *
 *                                                                                             *
 * INPUT:   color    -- The color of this house.                                               *
 *                                                                                             *
 *          house    -- The house that this should act like.                                   *
 *                                                                                             *
 *          credits  -- The initial credits to assign to this house.                           *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
extern bool NowSavingGame; // TEMP MBL: Need to discuss better solution with Steve
void HouseClass::Init_Data(PlayerColorType color, HousesType house, int credits)
{
	assert(Houses.ID(this) == ID);

	Credits = Control.InitialCredits = credits;
	VisibleCredits.Current = Credits;
	RemapColor = color;
	ActLike = house;

	// MBL 03.20.2020 
	// Attempt to fix Red Alert credit tick-up bug after saving a game that has had harvesting underway
	// Note that this code gets called with both game loads and saves
	// When this function is called, sometimes credits value has Tiberium (or HarvestedCredits?) variables applied, and sometimes now
	//
	if (NowSavingGame == true) 
	{
		// At this point VisibleCredits.Current (set above) does not have harvested ore/tiberium applied, but VisibleCredits.Credits does
		VisibleCredits.Current = VisibleCredits.Credits;
	}
}


/***********************************************************************************************
 * HouseClass::Power_Fraction -- Fetches the current power output rating.                      *
 *                                                                                             *
 *    Use this routine to fetch the current power output as a fixed point fraction. The        *
 *    value 0x0100 is 100% power.                                                              *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with power rating as a fixed pointer number.                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/22/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
fixed HouseClass::Power_Fraction(void) const
{
	assert(Houses.ID(this) == ID);

	if (Power >= Drain || Drain == 0) return(1);

	if (Power) {
		return(fixed(Power, Drain));
	}
	return(0);
}


/***********************************************************************************************
 * HouseClass::Sell_Wall -- Tries to sell the wall at the specified location.                  *
 *                                                                                             *
 *    This routine will try to sell the wall at the specified location. If there is a wall     *
 *    present and it is owned by this house, then it can be sold.                              *
 *                                                                                             *
 * INPUT:   cell  -- The cell that wall selling is desired.                                    *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/05/1995 JLB : Created.                                                                 *
 *   11/02/1996 JLB : Checks unsellable bit for wall type.                                     *
 *=============================================================================================*/
void HouseClass::Sell_Wall(CELL cell)
{
	assert(Houses.ID(this) == ID);

	if ((unsigned)cell > 0) {
		OverlayType overlay = Map[cell].Overlay;

		if (overlay != OVERLAY_NONE && Map[cell].Owner == Class->House) {
			OverlayTypeClass const & optr = OverlayTypeClass::As_Reference(overlay);

			if (optr.IsWall) {
				BuildingTypeClass const * btype = NULL;
				switch (overlay) {
					case OVERLAY_SANDBAG_WALL:
						btype = &BuildingTypeClass::As_Reference(STRUCT_SANDBAG_WALL);
						break;

					case OVERLAY_CYCLONE_WALL:
						btype = &BuildingTypeClass::As_Reference(STRUCT_CYCLONE_WALL);
						break;

					case OVERLAY_BRICK_WALL:
						btype = &BuildingTypeClass::As_Reference(STRUCT_BRICK_WALL);
						break;

					case OVERLAY_BARBWIRE_WALL:
						btype = &BuildingTypeClass::As_Reference(STRUCT_BARBWIRE_WALL);
						break;

					case OVERLAY_WOOD_WALL:
						btype = &BuildingTypeClass::As_Reference(STRUCT_WOOD_WALL);
						break;

					case OVERLAY_FENCE:
						btype = &BuildingTypeClass::As_Reference(STRUCT_FENCE);
						break;

					default:
						break;
				}
				if (btype != NULL && !btype->IsUnsellable) {

					if (PlayerPtr == this) {
						Sound_Effect(VOC_CASHTURN);
					}

					Refund_Money(btype->Raw_Cost() * Rule.RefundPercent);
					Map[cell].Overlay = OVERLAY_NONE;
					Map[cell].OverlayData = 0;
					Map[cell].Owner = HOUSE_NONE;
					Map[cell].Wall_Update();
					CellClass * ncell = Map[cell].Adjacent_Cell(FACING_N);
					if (ncell) ncell->Wall_Update();
					CellClass * wcell = Map[cell].Adjacent_Cell(FACING_W);
					if (wcell) wcell->Wall_Update();
					CellClass * scell = Map[cell].Adjacent_Cell(FACING_S);
					if (scell) scell->Wall_Update();
					CellClass * ecell = Map[cell].Adjacent_Cell(FACING_E);
					if (ecell) ecell->Wall_Update();
					Map[cell].Recalc_Attributes();
					Map[cell].Redraw_Objects();
					Map.Radar_Pixel(cell);
					Detach_This_From_All(::As_Target(cell), true);

					if (optr.IsCrushable) {
						Map.Zone_Reset(MZONEF_NORMAL);
					} else {
						Map.Zone_Reset(MZONEF_CRUSHER|MZONEF_NORMAL);
					}
				}
			}
		}
	}
}


/***********************************************************************************************
 * HouseClass::Suggest_New_Building -- Examines the situation and suggests a building.         *
 *                                                                                             *
 *    This routine is called when a construction yard needs to know what to build next. It     *
 *    will either examine the prebuilt base list or try to figure out what to build next       *
 *    based on the current game situation.                                                     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the building type class to build.                        *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/27/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
BuildingTypeClass const * HouseClass::Suggest_New_Building(void) const
{
	assert(Houses.ID(this) == ID);

	if (BuildStructure != STRUCT_NONE) {
		return(&BuildingTypeClass::As_Reference(BuildStructure));
	}
	return(NULL);
}


/***********************************************************************************************
 * HouseClass::Find_Building -- Finds a building of specified type.                            *
 *                                                                                             *
 *    This routine is used to find a building of the specified type. This is particularly      *
 *    useful for when some event requires a specific building instance. The nuclear missile    *
 *    launch is a good example.                                                                *
 *                                                                                             *
 * INPUT:   type  -- The building type to scan for.                                            *
 *                                                                                             *
 *          zone  -- The zone that the building must be located in. If no zone specific search *
 *                   is desired, then pass ZONE_NONE.                                          *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the building type requested. If there is no building     *
 *          of the type requested, then NULL is returned.                                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/27/1995 JLB : Created.                                                                 *
 *   10/02/1995 JLB : Allows for zone specifics.                                               *
 *=============================================================================================*/
BuildingClass * HouseClass::Find_Building(StructType type, ZoneType zone) const
{
	assert(Houses.ID(this) == ID);

	/*
	**	Only scan if we KNOW there is at least one building of the type
	**	requested.
	*/
	if (BQuantity[type] > 0) {

		/*
		**	Search for a suitable launch site for this missile.
		*/
		for (int index = 0; index < Buildings.Count(); index++) {
			BuildingClass * b = Buildings.Ptr(index);
			if (b && !b->IsInLimbo && b->House == this && *b == type) {
				if (zone == ZONE_NONE || Which_Zone(b) == zone) {
					return(b);
				}
			}
		}
	}
	return(NULL);
}


/***********************************************************************************************
 * HouseClass::Find_Build_Location -- Finds a suitable building location.                      *
 *                                                                                             *
 *    This routine is used to find a suitable building location for the building specified.    *
 *    The auto base building logic uses this when building the base for the computer.          *
 *                                                                                             *
 * INPUT:   building -- Pointer to the building that needs to be placed down.                  *
 *                                                                                             *
 * OUTPUT:  Returns with the coordinate to place the building at. If there are no suitable     *
 *          locations, then NULL is returned.                                                  *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/27/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
COORDINATE HouseClass::Find_Build_Location(BuildingClass * building) const
{
	assert(Houses.ID(this) == ID);

	int zonerating[ZONE_COUNT];
	struct {
		int AntiAir;			// Average air defense for the base.
		int AntiArmor;			// Average armor defense for the base.
		int AntiInfantry;		// Average infantry defense for the base.
	} zoneinfo = {0,0,0};
	int antiair = building->Anti_Air();
	int antiarmor = building->Anti_Armor();
	int antiinfantry = building->Anti_Infantry();
	bool adj = true;

	/*
	**	Never place combat buildings adjacent to each other. This is partly
	**	because combat buildings don't have a bib and jamming will occur as well
	**	as because spacing defensive buildings out will yield a better
	**	defense.
	*/
	if (antiair || antiarmor || antiinfantry) {
		adj = false;
	}

	/*
	**	Determine the average zone strengths for the base. This value is
	**	used to determine what zones are considered under or over strength.
	*/
	ZoneType z;
	for (z = ZONE_NORTH; z < ZONE_COUNT; z++) {
		zoneinfo.AntiAir += ZoneInfo[z].AirDefense;
		zoneinfo.AntiArmor += ZoneInfo[z].ArmorDefense;
		zoneinfo.AntiInfantry += ZoneInfo[z].InfantryDefense;
	}
	zoneinfo.AntiAir /= ZONE_COUNT-ZONE_NORTH;
	zoneinfo.AntiArmor /= ZONE_COUNT-ZONE_NORTH;
	zoneinfo.AntiInfantry /= ZONE_COUNT-ZONE_NORTH;

	/*
	**	Give each zone a rating for value. The higher the value the more desirable
	**	to place the specified building in that zone. Factor the average value of
	**	zone defense such that more weight is given to zones that are very under
	**	defended.
	*/
	memset(&zonerating[0], '\0', sizeof(zonerating));
	for (z = ZONE_FIRST; z < ZONE_COUNT; z++) {
		int diff;

		diff = zoneinfo.AntiAir-ZoneInfo[z].AirDefense;
		if (z == ZONE_CORE) diff /= 2;
		if (diff > 0) {
			zonerating[z] += min(antiair, diff);
		}

		diff = zoneinfo.AntiArmor-ZoneInfo[z].ArmorDefense;
		if (z == ZONE_CORE) diff /= 2;
		if (diff > 0) {
			zonerating[z] += min(antiarmor, diff);
		}

		diff = zoneinfo.AntiInfantry-ZoneInfo[z].InfantryDefense;
		if (z == ZONE_CORE) diff /= 2;
		if (diff > 0) {
			zonerating[z] += min(antiinfantry, diff);
		}
	}

	/*
	**	For defensive buildings, weight perimeter zones by their EXPOSURE
	**	to the open map. A zone is exposed if many cells in its perimeter
	**	sector are passable terrain. Sample multiple radii and an arc
	**	spread so partial-terrain zones score correctly. Off-map cells
	**	count as blocked.
	*/
	bool zone_blocked[ZONE_COUNT];
	for (int zb = 0; zb < ZONE_COUNT; zb++) zone_blocked[zb] = false;

	if ((antiair || antiarmor || antiinfantry) && Center != 0 && Radius > 0) {
		for (z = ZONE_NORTH; z <= ZONE_WEST; z++) {
			DirType dir = DIR_N;
			switch (z) {
				case ZONE_NORTH: dir = DIR_N; break;
				case ZONE_EAST:  dir = DIR_E; break;
				case ZONE_SOUTH: dir = DIR_S; break;
				case ZONE_WEST:  dir = DIR_W; break;
				default: break;
			}

			int passable = 0;
			int sampled  = 0;
			// Sample at multiple radii and across a small arc.
			for (int r = Radius * 2; r <= Radius * 5; r += CELL_LEPTON_W * 2) {
				for (int da = -48; da <= 48; da += 16) {
					DirType actual = (DirType)(((int)dir + da) & 0xFF);
					COORDINATE probe = Coord_Move(Center, actual, r);
					CELL c = Coord_Cell(probe);
					sampled++;
					if (!Map.In_Radar(c)) continue;   // off-map = blocked
					LandType lt = Map[c].Land_Type();
					if (lt == LAND_CLEAR || lt == LAND_ROAD || lt == LAND_BEACH) {
						passable++;
					}
				}
			}
			int exposure = (sampled > 0) ? (passable * 100 / sampled) : 0;

			// Strict cutoff: zones less than 40% exposed are flat-out
			// rejected for defenses regardless of under-defense rating.
			if (exposure < 40) {
				zonerating[z] = 0;
				zone_blocked[z] = true;
			} else {
				zonerating[z] = (zonerating[z] * exposure) / 100;
				if (zonerating[z] == 0) zonerating[z] = exposure;  // floor based on exposure
				// Add attack-pressure weight: zones we've actually been
				// attacked in get prioritized for new defenses.
				zonerating[z] += ZoneAttackPressure[z];
			}
		}

		// THREAT VECTOR — score zones by which face enemies. An enemy
		// sitting north of our base is going to attack from the north;
		// putting defenses on the south is wasted. Sum each enemy's
		// military power weighted by the direction they're in relative
		// to our Center. Boost the zone scores proportionally.
		{
			int my_cx = Cell_X(Coord_Cell(Center));
			int my_cy = Cell_Y(Coord_Cell(Center));
			int threat[4] = {0,0,0,0};  // N, E, S, W matching ZONE_NORTH..ZONE_WEST

			for (int hi = 0; hi < Houses.Count(); hi++) {
				HouseClass const * eh = Houses.Ptr(hi);
				if (eh == NULL || !eh->IsActive) continue;
				if (eh == this) continue;
				if (Is_Ally(eh)) continue;
				if (eh->Center == 0) continue;
				HousesType slot = eh->Class->House;
				if (slot == HOUSE_NEUTRAL || slot == HOUSE_JP) continue;

				int ex = Cell_X(Coord_Cell(eh->Center));
				int ey = Cell_Y(Coord_Cell(eh->Center));
				int dx = ex - my_cx;
				int dy = ey - my_cy;
				int adx = (dx < 0) ? -dx : dx;
				int ady = (dy < 0) ? -dy : dy;
				if (adx == 0 && ady == 0) continue;

				// Use actual military_power (HP + firepower*3) so a
				// Mammoth hoard weights more than a Light Tank swarm
				// of the same count. Scan the enemy's units + buildings
				// to compute it inline (cheap — only runs when a
				// defensive placement is being picked).
				int mp_hp = 0, mp_fp = 0;
				for (int ui2 = 0; ui2 < Units.Count(); ui2++) {
					UnitClass const * u = Units.Ptr(ui2);
					if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
					if ((HouseClass const *)u->House != eh) continue;
					UnitType ut = *u;
					if (ut == UNIT_HARVESTER || ut == UNIT_MCV) continue;
					mp_hp += (int)u->Class->MaxStrength;
					if (u->Class->PrimaryWeapon != NULL) mp_fp += u->Class->PrimaryWeapon->Attack;
				}
				int weight = mp_hp + mp_fp * 3;
				if (weight < 100) weight = 100;

				// Direction bucket (N/E/S/W). Diagonals split.
				if (adx > ady) {
					if (dx > 0) threat[1] += weight;  // enemy east
					else        threat[3] += weight;  // enemy west
				} else if (ady > adx) {
					if (dy > 0) threat[2] += weight;  // enemy south
					else        threat[0] += weight;  // enemy north
				} else {
					int half = (weight + 1) / 2;
					if (dx > 0) threat[1] += half; else threat[3] += half;
					if (dy > 0) threat[2] += half; else threat[0] += half;
				}
			}
			// Apply threat weights to non-blocked zones. Scale: each 100
			// armor points in a direction adds ~100 to that zone's rating,
			// enough to dominate when a real threat exists.
			int idx = 0;
			for (z = ZONE_NORTH; z <= ZONE_WEST; z++) {
				if (!zone_blocked[z]) {
					zonerating[z] += threat[idx] / 10;
				}
				idx++;
			}
		}
	}

	/*
	**	Pick zone. Non-defensive buildings ALWAYS go to ZONE_CORE so the
	**	base stays compact -- previous random pick across all zones was a
	**	major sprawl source. Defenses use the rating-driven pick across
	**	non-blocked perimeter zones (or CORE as last fallback).
	*/
	bool is_defense = (antiair || antiarmor || antiinfantry);
	ZoneType zone = ZONE_CORE;
	if (is_defense) {
		ZoneType candidates[ZONE_COUNT];
		int candidate_count = 0;
		for (z = ZONE_NORTH; z <= ZONE_WEST; z++) {
			if (!zone_blocked[z]) candidates[candidate_count++] = z;
		}
		if (candidate_count > 0) {
			zone = candidates[Random_Pick(0, candidate_count - 1)];
		}
	}
	int largest = 0;
	for (z = ZONE_FIRST; z < ZONE_COUNT; z++) {
		if (zone_blocked[z]) continue;
		if (zonerating[z] > largest) {
			zone = z;
			largest = zonerating[z];
		}
	}

	CELL zcell = Find_Cell_In_Zone(building, zone);
	if (zcell) {
		return(Cell_Coord(zcell));
	}

	/*
	**	Could not build in preferred zone, so try building in any zone.
	**	For defensive buildings, skip zones we already determined to be
	**	terrain/edge-blocked so we don't dump turrets facing nothing.
	*/
	static ZoneType _zones[] = {ZONE_CORE, ZONE_NORTH, ZONE_SOUTH, ZONE_EAST, ZONE_WEST};
	int start = Random_Pick(0, ARRAY_SIZE(_zones)-1);
	for (int zz = 0; zz < ARRAY_SIZE(_zones); zz++) {
		ZoneType tryzone = _zones[(zz + start) % ARRAY_SIZE(_zones)];
		if (zone_blocked[tryzone]) continue;
		zcell = Find_Cell_In_Zone(building, tryzone);
		if (zcell) return(zcell);
	}

	return(NULL);
}


/***********************************************************************************************
 * HouseClass::Recalc_Center -- Recalculates the center point of the base.                     *
 *                                                                                             *
 *    This routine will average the location of the base and record the center point. The      *
 *    recorded center point is used to determine such things as how far the base is spread     *
 *    out and where to protect the most. This routine should be called whenever a building     *
 *    is created or destroyed.                                                                 *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/28/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Recalc_Center(void)
{
	assert(Houses.ID(this) == ID);

	/*
	**	First presume that there is no base. If there is a base, then these values will be
	**	properly filled in below.
	*/
	Center = 0;
	Radius = 0;
	for (ZoneType zone = ZONE_FIRST; zone < ZONE_COUNT; zone++) {
		ZoneInfo[zone].AirDefense = 0;
		ZoneInfo[zone].ArmorDefense = 0;
		ZoneInfo[zone].InfantryDefense = 0;
	}

	/*
	**	Only process the center base size/position calculation if there are buildings to
	**	consider. When no buildings for this house are present, then no processing need
	**	occur.
	*/
	if (CurBuildings > 0) {
		int x = 0;
		int y = 0;
		int count = 0;
		int index;

		for (index = 0; index < Buildings.Count(); index++) {
			BuildingClass const * b = Buildings.Ptr(index);

			if (b != NULL && !b->IsInLimbo && (HouseClass *)b->House == this && b->Strength > 0) {

				/*
				**	Give more "weight" to buildings that cost more. The presumption is that cheap
				**	buildings don't affect the base disposition as much as the more expensive
				**	buildings do.
				*/
				int weight = (b->Class->Cost_Of() / 1000)+1;
				for (int i = 0; i < weight; i++) {
					x += Coord_X(b->Center_Coord());
					y += Coord_Y(b->Center_Coord());
					count++;
				}
			}
		}

		/*
		**	This second check for quantity of buildings is necessary because the first
		**	check against CurBuildings doesn't take into account if the building is in
		**	limbo, but for base calculation, the limbo state disqualifies a building
		**	from being processed. Thus, CurBuildings may indicate a base, but count may
		**	not match.
		*/
		if (count > 0) {
			x /= count;
			y /= count;

#ifdef NEVER
			/*
			**	Bias the center of the base away from the edges of the map.
			*/
			LEPTON left = Cell_To_Lepton(Map.MapCellX + 10);
			LEPTON top = Cell_To_Lepton(Map.MapCellY + 10);
			LEPTON right = Cell_To_Lepton(Map.MapCellX + Map.MapCellWidth - 10);
			LEPTON bottom = Cell_To_Lepton(Map.MapCellY + Map.MapCellHeight - 10);
			if (x < left) x = left;
			if (x > right) x = right;
			if (y < top) y = top;
			if (y > bottom) y = bottom;
#endif

			Center = XY_Coord(x, y);
		}

		/*
		**	If there were any buildings discovered as legal to consider as part of the base,
		**	then figure out the general average radius of the building disposition as it
		**	relates to the center of the base.
		*/
		if (count > 1) {
			int radius = 0;
	
			for (index = 0; index < Buildings.Count(); index++) {
				BuildingClass const * b = Buildings.Ptr(index);

				if (b != NULL && !b->IsInLimbo && (HouseClass *)b->House == this && b->Strength > 0) {
					radius += Distance(Center, b->Center_Coord());
				}
			}
			// Cap base radius to keep zones tight. Without this cap,
			// outlying buildings inflate Radius which expands all the
			// perimeter zone targets outward -> runaway sprawl.
			int avg_radius = radius / count;
			int const RADIUS_CAP = 6 * CELL_LEPTON_W;   // 6 cells
			if (avg_radius > RADIUS_CAP) avg_radius = RADIUS_CAP;
			Radius = max(avg_radius, 2 * CELL_LEPTON_W);

			/*
			**	Determine the relative strength of each base defense zone.
			*/
			for (index = 0; index < Buildings.Count(); index++) {
				BuildingClass const * b = Buildings.Ptr(index);

				if (b != NULL && !b->IsInLimbo && (HouseClass *)b->House == this && b->Strength > 0) {
					ZoneType z = Which_Zone(b);

					if (z != ZONE_NONE) {
						ZoneInfo[z].ArmorDefense += b->Anti_Armor();
						ZoneInfo[z].AirDefense += b->Anti_Air();
						ZoneInfo[z].InfantryDefense += b->Anti_Infantry();
					}
				}
			}

		} else {
			Radius = 0x0200;
		}
	}
}


/***********************************************************************************************
 * HouseClass::Expert_AI -- Handles expert AI processing.                                      *
 *                                                                                             *
 *    This routine is called when the computer should perform expert AI processing. This       *
 *    method of AI is categorized as an "Expert System" process.                               *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns the number of game frames to delay before calling this routine again.      *
 *                                                                                             *
 * WARNINGS:   This is relatively time consuming -- call periodically.                         *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int HouseClass::Expert_AI(void)
{
	assert(Houses.ID(this) == ID);

	// Refresh AI-Boost2 per-tick dynamic state (FFA flag, IQ boost,
	// naval-war detection, strategy mode) before any decision downstream.
	AI_Calc_Dynamics();

	// Apply the IQ boost on top of the base IQ (clamped to engine legal range).
	// Restored via re-read each tick since AI_Calc_Dynamics runs first.
	IQ = Control.IQ + TotalIQBoost;
	if (IQ < 0) IQ = 0;
	if (IQ > Rule.MaxIQ) IQ = Rule.MaxIQ;

	BuildingClass * b = 0;
	bool stop = false;
	int time = TICKS_PER_SECOND * 10;

	/*
	**	If the current enemy no longer has a base or is defeated, then don't consider
	**	that house a threat anymore. Clear out the enemy record and then try
	**	to find a new enemy.
	*/
	if (Enemy != HOUSE_NONE) {
		HouseClass * h = HouseClass::As_Pointer(Enemy);

		if (h == NULL || !h->IsActive || h->IsDefeated || Is_Ally(h) || h->BScan == 0) {
			Enemy = HOUSE_NONE;
		}
	}

	/*
	**	If there is no enemy assigned to this house, then assign one now. The
	**	enemy that is closest is picked. However, don't pick an enemy if the
	**	base has not been established yet.
	*/
	// Re-pick Enemy even when Attack timer > 0 if we don't have one. The
	// original gate (`Attack == 0`) meant Enemy stayed HOUSE_NONE after a
	// defeated rival for however long the attack timer takes to drain,
	// causing power-heavy houses (USSR Mammoth hoards) to idle with no
	// one to fight.
	if (ActiveBScan && Center && (Attack == 0 || Enemy == HOUSE_NONE)) {
		int close = 0;
		HousesType enemy = HOUSE_NONE;
		int maxunit = 0;
		int maxinfantry = 0;
		int maxvessel = 0;
		int maxaircraft = 0;
		int maxbuilding = 0;
		int enemycount = 0;

		for (HousesType house = HOUSE_FIRST; house < HOUSE_COUNT; house++) {
			HouseClass * h = HouseClass::As_Pointer(house);
			if (h != NULL && h->IsActive && !h->IsDefeated && !Is_Ally(h)) {

				/*
				**	Perform a special restriction check to ensure that no enemy is chosen if
				**	there is even one enemy that has not established a base yet. This will
				**	ensure an accurate first pick for enemy since the distance to base
				**	value can be determined.
				*/
				if (!h->IsStarted) {
					enemy = HOUSE_NONE;
					break;
				}

				/*
				**	Keep track of the number of buildings and units owned by the
				**	enemy. This is used to bring up the maximum allowed to match.
				*/
				maxunit += h->CurUnits;
				maxbuilding += h->CurBuildings;
				maxinfantry += h->CurInfantry;
				maxvessel += h->CurVessels;
				maxaircraft += h->CurAircraft;
				enemycount++;

				/*
				**	Determine a priority value based on distance to the center of the
				**	candidate base. The higher the value, the better the candidate house
				**	is to becoming the preferred enemy for this house.
				*/
				int value = ((MAP_CELL_W*2)-Distance(Center, h->Center));
				value *= 2;

				/*
				**	In addition to distance, record the number of kills directed
				**	against this house. The enemy that does more damage might be
				**	considered a greater threat.
				*/
				value += h->BuildingsKilled[Class->House]*5;
				value += h->UnitsKilled[Class->House];

				/*
				**	"Cull the weak" protocol: prefer enemies that are SMALLER
				**	than us. A wounded opponent is more winnable than an
				**	equally-matched one, and crushing them removes a full
				**	player from the board.
				*/
				value += (CurUnits - h->CurUnits);
				value += (CurBuildings - h->CurBuildings) * 2;
				value += (CurInfantry - h->CurInfantry)/4;

				/*
				**	Whoever last attacked is given a little more priority as
				**	a potential designated enemy.
				*/
				if (house == LAEnemy) {
					value += 100;
				}

#ifdef OBSOLETE
				/*
				**	Human players are a given preference as the target.
				*/
				if (h->IsHuman) {
					value *= 2;
				}
#endif

				/*
				**	Compare the calculated value for this candidate house and if it is
				**	greater than the previously recorded maximum, record this house as
				**	the prime candidate for enemy.
				*/
				if (value > close) {
					enemy = house;
					close = value;
				}
			}
		}

		/*
		**	Record this closest enemy base as the first enemy to attack.
		*/
		Enemy = enemy;

		/*
		**	Up the maximum allowed units and buildings to match a rough average
		**	of what the enemies are allowed.
		*/
		if (enemycount) {
			maxunit /= enemycount;
			maxbuilding /= enemycount;
			maxinfantry /= enemycount;
			maxvessel /= enemycount;
			maxaircraft /= enemycount;
		}

		if (Control.MaxBuilding < (unsigned)maxbuilding + 10) {
			Control.MaxBuilding = maxbuilding + 10;
		}
		if (Control.MaxUnit < (unsigned)maxunit + 10) {
			Control.MaxUnit = maxunit + 10;
		}
		if (Control.MaxInfantry < (unsigned)maxinfantry + 10) {
			Control.MaxInfantry = maxinfantry + 10;
		}
		if (Control.MaxVessel < (unsigned)maxvessel + 10) {
			Control.MaxVessel = maxvessel + 10;
		}
		if (Control.MaxAircraft < (unsigned)maxaircraft + 10) {
			Control.MaxAircraft = maxaircraft + 10;
		}
	}

	/*
	**	House state transition check occurs here. Transitions that occur here are ones
	**	that relate to general base condition rather than specific combat events.
	**	Typically, this is limited to transitions between normal buildup mode and
	**	broke mode.
	*/
	if (State == STATE_ENDGAME) {
		Fire_Sale();
		Do_All_To_Hunt();
	} else {
		if (State == STATE_BUILDUP) {
			if (Available_Money() < 25) {
				State = STATE_BROKE;
			}
		}
		if (State == STATE_BROKE) {
			if (Available_Money() >= 25) {
				State = STATE_BUILDUP;
			}
		}
		if (State == STATE_ATTACKED && LATime + TICKS_PER_MINUTE < Frame) {
			State = STATE_BUILDUP;
		}
		if (State != STATE_ATTACKED && LATime + TICKS_PER_MINUTE > Frame) {
			State = STATE_ATTACKED;
		}
	}

	/*
	**	Records the urgency of all actions possible.
	*/
	UrgencyType urgency[STRATEGY_COUNT];
	StrategyType strat;
	for (strat = STRATEGY_FIRST; strat < STRATEGY_COUNT; strat++) {
		urgency[strat] = URGENCY_NONE;

		switch (strat) {
			case STRATEGY_BUILD_POWER:
				urgency[strat] = Check_Build_Power();
				break;

			case STRATEGY_BUILD_DEFENSE:
				urgency[strat] = Check_Build_Defense();
				break;

			case STRATEGY_BUILD_INCOME:
				urgency[strat] = Check_Build_Income();
				break;

			case STRATEGY_FIRE_SALE:
				urgency[strat] = Check_Fire_Sale();
				break;

			case STRATEGY_BUILD_ENGINEER:
				urgency[strat] = Check_Build_Engineer();
				break;

			case STRATEGY_BUILD_OFFENSE:
				urgency[strat] = Check_Build_Offense();
				break;

			case STRATEGY_RAISE_MONEY:
				urgency[strat] = Check_Raise_Money();
				break;

			case STRATEGY_RAISE_POWER:
				urgency[strat] = Check_Raise_Power();
				break;

			case STRATEGY_LOWER_POWER:
				urgency[strat] = Check_Lower_Power();
				break;

			case STRATEGY_ATTACK:
				urgency[strat] = Check_Attack();
				break;

			default:
				urgency[strat] = URGENCY_NONE;
				break;
		}
	}

	/*
	**	Performs the action required for each of the strategies that share
	**	the most urgent category. Stop processing if any strategy at the
	**	highest urgency performed any action. This is because higher urgency
	**	actions tend to greatly affect the lower urgency actions.
	*/
	for (UrgencyType u = URGENCY_CRITICAL; u >= URGENCY_LOW; u--) {
		bool acted = false;

		for (strat = STRATEGY_FIRST; strat < STRATEGY_COUNT; strat++) {
			if (urgency[strat] == u) {
				switch (strat) {
					case STRATEGY_BUILD_POWER:
						acted |= AI_Build_Power(u);
						break;

					case STRATEGY_BUILD_DEFENSE:
						acted |= AI_Build_Defense(u);
						break;

					case STRATEGY_BUILD_INCOME:
						acted |= AI_Build_Income(u);
						break;

					case STRATEGY_FIRE_SALE:
						acted |= AI_Fire_Sale(u);
						break;

					case STRATEGY_BUILD_ENGINEER:
						acted |= AI_Build_Engineer(u);
						break;

					case STRATEGY_BUILD_OFFENSE:
						acted |= AI_Build_Offense(u);
						break;

					case STRATEGY_RAISE_MONEY:
						acted |= AI_Raise_Money(u);
						break;

					case STRATEGY_RAISE_POWER:
						acted |= AI_Raise_Power(u);
						break;

					case STRATEGY_LOWER_POWER:
						acted |= AI_Lower_Power(u);
						break;

					case STRATEGY_ATTACK:
						acted |= AI_Attack(u);
						break;

					default:
						break;
				}
			}
		}
	}

	return(TICKS_PER_SECOND*5 + Random_Pick(1, TICKS_PER_SECOND/2));
}


UrgencyType HouseClass::Check_Build_Power(void) const
{
	assert(Houses.ID(this) == ID);

	fixed frac = Power_Fraction();
	UrgencyType urgency = URGENCY_NONE;

	if (frac < 1 && Can_Make_Money()) {
		urgency = URGENCY_LOW;

		/*
		**	Very low power condition is considered a higher priority.
		*/
		if (frac < fixed::_3_4) urgency = URGENCY_MEDIUM;

		/*
		**	When under attack and there is a need for power in defense,
		**	then consider power building a higher priority.
		*/
		if (State == STATE_THREATENED || State == STATE_ATTACKED) {
			if (BScan | (STRUCTF_CHRONOSPHERE)) {
				urgency = URGENCY_HIGH;
			}
		}

	}
	return(urgency);
}


UrgencyType HouseClass::Check_Build_Defense(void) const
{
	assert(Houses.ID(this) == ID);
	if (IsHuman) return URGENCY_NONE;

	// Can't build defenses without a CY. Don't waste cycles on it.
	if (BQuantity[STRUCT_CONST] == 0) return URGENCY_NONE;

	// Count current defensive structures of ALL types.
	int defenses = (int)BQuantity[STRUCT_PILLBOX] + (int)BQuantity[STRUCT_CAMOPILLBOX]
	             + (int)BQuantity[STRUCT_TURRET]  + (int)BQuantity[STRUCT_FLAME_TURRET]
	             + (int)BQuantity[STRUCT_TESLA]   + (int)BQuantity[STRUCT_SAM]
	             + (int)BQuantity[STRUCT_AAGUN];

	// LLM override: if advice says BUILD_DEFENSES, force high urgency.
	LLMAdvice adv = LLMAdvisor_Snapshot_Advice(this->ID);
	bool fresh = (adv.ReceivedTickMs != 0 &&
	              (GetTickCount() - adv.ReceivedTickMs) < 45000);
	if (fresh && adv.Strategy == AISTRAT_BUILD_DEFENSES) {
		return URGENCY_CRITICAL;
	}

	// Baseline urgency ladder: fewer defenses + more valuable base
	// raises urgency. A house with a CY, refineries, tech but 0 defenses
	// is a sitting duck — auto-build even without LLM input.
	int base_value = (int)BQuantity[STRUCT_CONST] * 3
	               + (int)BQuantity[STRUCT_REFINERY] * 2
	               + (int)BQuantity[STRUCT_WEAP]
	               + (int)BQuantity[STRUCT_ADVANCED_TECH] * 2
	               + (int)BQuantity[STRUCT_SOVIET_TECH] * 2
	               + (int)BQuantity[STRUCT_MSLO] * 3;

	// Under attack? Push urgency higher.
	bool under_attack = (LATime + TICKS_PER_MINUTE > Frame);

	if (defenses == 0 && base_value >= 5) return URGENCY_CRITICAL;
	if (defenses < 2 && base_value >= 8) return URGENCY_HIGH;
	if (defenses < 4 && under_attack)    return URGENCY_HIGH;
	if (defenses < 6 && base_value >= 12) return URGENCY_MEDIUM;
	if (defenses < 3)                    return URGENCY_LOW;
	return URGENCY_NONE;
}


UrgencyType HouseClass::Check_Build_Offense(void) const
{
	assert(Houses.ID(this) == ID);

	/*
	**	This routine determines what urgency level that offensive
	**	weaponry should be given. Surplus money or a very strong
	**	defense will cause the offensive urgency to increase.
	*/
	return(URGENCY_NONE);
}

/*
**	Determines what the attack state of the base is. The higher the state,
**	the greater the immediate threat to base defense is.
*/
UrgencyType HouseClass::Check_Attack(void) const
{
	assert(Houses.ID(this) == ID);

	if (Frame > TICKS_PER_MINUTE && Attack == 0) {
		if (State == STATE_ATTACKED) {
			return(URGENCY_LOW);
		}
		return(URGENCY_CRITICAL);
	}
	return(URGENCY_NONE);
}


UrgencyType HouseClass::Check_Build_Income(void) const
{
	assert(Houses.ID(this) == ID);

	/*
	**	This routine should determine if income processing buildings
	**	should be constructed and at what urgency. The lower the money,
	**	the lower the refineries, or recent harvester losses should
	**	cause a greater urgency to be returned.
	*/
	return(URGENCY_NONE);
}


UrgencyType HouseClass::Check_Fire_Sale(void) const
{
	assert(Houses.ID(this) == ID);

	/*
	**	If there are no more factories at all, then sell everything off because the game
	**	is basically over at this point.
	*/
	if (State != STATE_ATTACKED && CurBuildings && !(ActiveBScan & (STRUCTF_TENT|STRUCTF_BARRACKS|STRUCTF_CONST|STRUCTF_AIRSTRIP|STRUCTF_WEAP|STRUCTF_HELIPAD))) {
		return(URGENCY_CRITICAL);
	}
	return(URGENCY_NONE);
}


UrgencyType HouseClass::Check_Build_Engineer(void) const
{
	assert(Houses.ID(this) == ID);

	/*
	**	This routine should check to see what urgency that the production of
	**	engineers should be. If a friendly building has been captured or the
	**	enemy has weak defenses, then building an engineer would be a priority.
	*/
	return(URGENCY_NONE);
}


/*
**	Checks to see if money is critically low and something must be done
**	to immediately raise cash.
*/
UrgencyType HouseClass::Check_Raise_Money(void) const
{
	assert(Houses.ID(this) == ID);

	UrgencyType urgency = URGENCY_NONE;
	if (Available_Money() < 100) {
		urgency = URGENCY_LOW;
	}
	if (Available_Money() < 2000 && !Can_Make_Money()) {
		urgency++;
	}

	return(urgency);
}

/*
**	Checks to see if power is very low and if so, a greater urgency to
**	build more power is returned.
*/
UrgencyType HouseClass::Check_Lower_Power(void) const
{
	assert(Houses.ID(this) == ID);

	if (Power > Drain+300) {
		return(URGENCY_LOW);
	}
	return(URGENCY_NONE);
}

/*
**	This routine determines if there is a power emergency. Such an
**	emergency might require selling of structures in order to free
**	up power. This might occur if the base is being attacked and there
**	are defenses that require power, but are just short of having
**	enough.
*/
UrgencyType HouseClass::Check_Raise_Power(void) const
{
	assert(Houses.ID(this) == ID);

	UrgencyType urgency = URGENCY_NONE;

	if (Power_Fraction() < Rule.PowerEmergencyFraction && Power < Drain - 400) {
//	if (Power_Fraction() < Rule.PowerEmergencyFraction && (BQuantity[STRUCT_CONST] == 0 || Available_Money() < 200 || Power < Drain-400)) {
		urgency = URGENCY_MEDIUM;
		if (State == STATE_ATTACKED) {
			urgency++;
		}
	}
	return(urgency);
}


/***********************************************************************************************
 * HouseClass::Choose_Strategic_Target -- Pick an enemy building to focus this attack on.      *
 *                                                                                             *
 *    Computes a single high-value enemy building to direct the next attack wave at. Policy:   *
 *    if the enemy leans heavily on powered defenses (tesla, SAM, AA gun), cutting their       *
 *    power cripples the defense -- so target power plants first. Otherwise fall back to a     *
 *    priority ladder of HVTs (CY -> superweapons -> tech centers -> war factory -> refinery). *
 *=============================================================================================*/
/***********************************************************************************************
 * HouseClass::Choose_Strategic_Target -- Pick enemy building to focus attack on.              *
 *                                                                                             *
 *    Two-step decision:                                                                       *
 *    1. Score each of the enemy's four perimeter zones (N/S/E/W) by the firepower of the      *
 *       defensive buildings in it. Tesla coils only contribute if the enemy's power grid      *
 *       is actually positive (powered-off coils are inert). This identifies the weakest       *
 *       approach vector into the enemy base.                                                  *
 *    2. When ranking candidate HVTs (power plants if enemy is tesla-heavy, otherwise          *
 *       CY -> superweapon -> tech -> factory -> refinery), prefer targets that sit in the     *
 *       weakest zone. Pathfinding from our base to that target naturally routes through       *
 *       the softest defensive arc.                                                            *
 *=============================================================================================*/
TARGET HouseClass::Choose_Strategic_Target(void) const
{
	// STALEMATE BREAKER — if no house has been eliminated in the last
	// 20 game-minutes AND only 2-3 houses remain, switch target priority
	// to economy (REFINERY > HARVESTER > POWER). Starve the opponent's
	// rebuild cycle instead of punching through turrets endlessly.
	// Tracks last elimination frame via a static that MPlayer_Defeated updates.
	{
		static unsigned long s_last_elim_frame = 0;

		// Detect recent eliminations by scanning for newly-defeated houses.
		// Cheap: just check if any active house has IsDefeated=true and
		// fewer buildings than last check. Actually simpler: count alive.
		int alive_count = 0;
		static int s_prev_alive = 99;
		for (int hi = 0; hi < Houses.Count(); hi++) {
			HouseClass const * eh = Houses.Ptr(hi);
			if (eh == NULL || !eh->IsActive) continue;
			HousesType slot = eh->Class->House;
			if (slot == HOUSE_NEUTRAL || slot == HOUSE_JP ||
			    slot == HOUSE_GOOD    || slot == HOUSE_BAD) continue;
			if (eh->IsDefeated) continue;
			if (eh->CurBuildings == 0 && eh->CurUnits == 0 && eh->CurInfantry == 0) continue;
			alive_count++;
		}
		if (alive_count < s_prev_alive && s_prev_alive < 99) {
			s_last_elim_frame = (unsigned long)Frame;
		}
		s_prev_alive = alive_count;

		bool stalemate = (alive_count <= 3) &&
		                 ((unsigned long)Frame - s_last_elim_frame > 18000) &&  // 20 game-min
		                 ((unsigned long)Frame > 27000);  // at least 30 min into game

		if (stalemate && Enemy != HOUSE_NONE) {
			HouseClass const * enemy = HouseClass::As_Pointer(Enemy);
			if (enemy != NULL) {
				LLMAdvisor_Log("STALEMATE_BREAKER h=%d targeting economy (alive=%d, no elim for %lu frames)",
					ID, alive_count, (unsigned long)Frame - s_last_elim_frame);

				// Priority: REFINERY first (kills income), then POWER
				// (kills Tesla/production speed), then HARVESTER (mobile
				// economic target). Fall through to normal ladder if none.
				auto pick_econ = [&](StructType const * types, int n) -> TARGET {
					BuildingClass * best = NULL;
					int best_dist = 0x7FFFFFFF;
					for (int bi = 0; bi < Buildings.Count(); bi++) {
						BuildingClass * b = Buildings.Ptr(bi);
						if (b == NULL || b->IsInLimbo || b->Strength <= 0) continue;
						if ((HouseClass const *)b->House == this) continue;
						if ((HouseClass const *)b->House != NULL && Is_Ally(b->House)) continue;
						bool match = false;
						for (int t = 0; t < n; t++) {
							if (*b->Class == types[t]) { match = true; break; }
						}
						if (!match) continue;
						int dx = Cell_X(Coord_Cell(b->Coord)) - Cell_X(Coord_Cell(Center));
						int dy = Cell_Y(Coord_Cell(b->Coord)) - Cell_Y(Coord_Cell(Center));
						int d = dx*dx + dy*dy;
						if (d < best_dist) { best_dist = d; best = b; }
					}
					return best ? best->As_Target() : TARGET_NONE;
				};

				static StructType const _econ1[] = { STRUCT_REFINERY };
				TARGET t = pick_econ(_econ1, 1);
				if (Target_Legal(t)) return t;

				static StructType const _econ2[] = { STRUCT_POWER, STRUCT_ADVANCED_POWER };
				t = pick_econ(_econ2, 2);
				if (Target_Legal(t)) return t;

				// Target enemy harvesters directly (unit target via building ladder fallback).
				for (int ui = 0; ui < Units.Count(); ui++) {
					UnitClass * u = Units.Ptr(ui);
					if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
					if ((HouseClass const *)u->House == this) continue;
					if ((HouseClass const *)u->House != NULL && Is_Ally(u->House)) continue;
					if (*u == UNIT_HARVESTER) return u->As_Target();
				}
			}
		}
	}

	// FINISH HIM — before any normal target selection, scan ALL enemy
	// houses for a crippled one (military_power < 5000). If found,
	// ignore the nominal Enemy assignment and pick any remaining
	// building of theirs. Eliminating a player is always the highest-
	// priority move — no point dismantling defenses on a healthy base
	// when a crippled opponent is one push from being wiped.
	auto House_Military_Power = [](HouseClass const * h) -> int {
		int hp = 0, fp = 0;
		for (int ui = 0; ui < Units.Count(); ui++) {
			UnitClass * u = Units.Ptr(ui);
			if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
			if ((HouseClass const *)u->House != h) continue;
			UnitType ut = *u;
			if (ut == UNIT_HARVESTER || ut == UNIT_MCV) continue;
			hp += (int)u->Class->MaxStrength;
			if (u->Class->PrimaryWeapon != NULL) fp += u->Class->PrimaryWeapon->Attack;
		}
		for (int ii = 0; ii < Infantry.Count(); ii++) {
			InfantryClass * inf = Infantry.Ptr(ii);
			if (inf == NULL || inf->IsInLimbo || inf->Strength <= 0) continue;
			if ((HouseClass const *)inf->House != h) continue;
			hp += (int)inf->Class->MaxStrength;
			if (inf->Class->PrimaryWeapon != NULL) fp += inf->Class->PrimaryWeapon->Attack;
		}
		for (int bi = 0; bi < Buildings.Count(); bi++) {
			BuildingClass * b = Buildings.Ptr(bi);
			if (b == NULL || b->IsInLimbo || b->Strength <= 0) continue;
			if ((HouseClass const *)b->House != h) continue;
			hp += (int)b->Class->MaxStrength;
			if (b->Class->PrimaryWeapon != NULL) fp += b->Class->PrimaryWeapon->Attack;
		}
		return hp + fp * 3;
	};

	HouseClass const * cripple = NULL;
	int cripple_power = 5000;
	for (int hi = 0; hi < Houses.Count(); hi++) {
		HouseClass const * eh = Houses.Ptr(hi);
		if (eh == NULL || !eh->IsActive) continue;
		if (eh == this) continue;
		if (Is_Ally(eh)) continue;
		if (eh->CurBuildings == 0) continue;  // no buildings = already gone
		HousesType slot = eh->Class->House;
		if (slot == HOUSE_NEUTRAL || slot == HOUSE_JP ||
		    slot == HOUSE_GOOD    || slot == HOUSE_BAD) continue;

		int mp = House_Military_Power(eh);
		if (mp < cripple_power) {
			cripple_power = mp;
			cripple = eh;
		}
	}
	if (cripple != NULL) {
		// Pick their strongest remaining building — just finish anything.
		BuildingClass * finisher = NULL;
		int best_hp = -1;
		for (int bi = 0; bi < Buildings.Count(); bi++) {
			BuildingClass * b = Buildings.Ptr(bi);
			if (b == NULL || b->IsInLimbo || b->Strength <= 0) continue;
			if ((HouseClass const *)b->House != cripple) continue;
			if ((int)b->Strength > best_hp) {
				best_hp = (int)b->Strength;
				finisher = b;
			}
		}
		if (finisher != NULL) return finisher->As_Target();
	}

	if (Enemy == HOUSE_NONE) return TARGET_NONE;
	HouseClass const * enemy = HouseClass::As_Pointer(Enemy);
	if (enemy == NULL) return TARGET_NONE;

	// Is the enemy tesla grid actually powered? If not, teslas don't count.
	bool enemy_powered = (enemy->Power >= enemy->Drain);

	// ---- 1. Score each of enemy's zones by defensive firepower ----
	int zone_strength[ZONE_COUNT];
	for (int z = 0; z < ZONE_COUNT; z++) zone_strength[z] = 0;

	for (int bi = 0; bi < Buildings.Count(); bi++) {
		BuildingClass const * b = Buildings.Ptr(bi);
		if (b == NULL || b->IsInLimbo || b->Strength <= 0) continue;
		if ((HouseClass const *)b->House != enemy) continue;

		int weight = 0;
		StructType st = *b;
		switch (st) {
			case STRUCT_TESLA:        weight = enemy_powered ? 80 : 0; break;
			case STRUCT_SAM:          weight = 30; break;
			case STRUCT_AAGUN:        weight = 30; break;
			case STRUCT_TURRET:       weight = 40; break;
			case STRUCT_PILLBOX:      weight = 20; break;
			case STRUCT_CAMOPILLBOX:  weight = 20; break;
			case STRUCT_FLAME_TURRET: weight = 30; break;
			default: continue;
		}
		ZoneType z = enemy->Which_Zone(b->Center_Coord());
		if (z != ZONE_NONE) zone_strength[z] += weight;
	}

	// Find the weakest perimeter zone (skip CORE -- attacks approach from outside).
	ZoneType weakest = ZONE_NORTH;
	int weakest_val = zone_strength[ZONE_NORTH];
	for (int z = ZONE_NORTH; z < ZONE_COUNT; z++) {
		if (zone_strength[z] < weakest_val) {
			weakest = (ZoneType)z;
			weakest_val = zone_strength[z];
		}
	}

	int powered_defense = (int)enemy->BQuantity[STRUCT_TESLA]
	                    + (int)enemy->BQuantity[STRUCT_SAM]
	                    + (int)enemy->BQuantity[STRUCT_AAGUN];

	// ---- 2. Rank targets, bonus for sitting in the weakest zone ----
	// Helper lambda-like: a scoring pass for a given set of valid types.
	// We prefer: in weakest zone > closer to us > healthier.

	auto pick_best = [&](StructType const * types, int ntypes) -> TARGET {
		BuildingClass * best = NULL;
		int best_score = -1;
		for (int i = 0; i < Buildings.Count(); i++) {
			BuildingClass * b = Buildings.Ptr(i);
			if (b == NULL || b->IsInLimbo || b->Strength <= 0) continue;
			if ((HouseClass const *)b->House != enemy) continue;
			StructType st = *b;
			bool ok = false;
			for (int t = 0; t < ntypes; t++) {
				if (types[t] == st) { ok = true; break; }
			}
			if (!ok) continue;

			int score = b->Strength - Distance(Center, b->Center_Coord()) / 256;
			if (enemy->Which_Zone(b->Center_Coord()) == weakest) score += 500;

			if (best == NULL || score > best_score) {
				best = b;
				best_score = score;
			}
		}
		return (best != NULL) ? best->As_Target() : TARGET_NONE;
	};

	// ---- FACTION-AWARE TARGET PRIORITY ----
	// Problem: AI waves kept charging into the CY straight through the
	// defensive ring and getting shredded like sitting ducks. Fix: knock
	// out the threat layer FIRST, then the production, then the CY.
	//
	// Soviet with Tesla: take out power plants — teslas go dark without
	//   power, and without teslas the base is nearly defenseless.
	// Allied with turrets/pillboxes: take out the turrets directly
	//   (they aren't powered).
	// Mixed/other: fall back to the standard CY -> superweapon -> tech
	//   ladder.
	bool is_soviet = (enemy->ActLike == HOUSE_USSR || enemy->ActLike == HOUSE_UKRAINE);
	int tesla_count  = (int)enemy->BQuantity[STRUCT_TESLA];
	int turret_count = (int)enemy->BQuantity[STRUCT_TURRET]
	                 + (int)enemy->BQuantity[STRUCT_PILLBOX]
	                 + (int)enemy->BQuantity[STRUCT_CAMOPILLBOX]
	                 + (int)enemy->BQuantity[STRUCT_FLAME_TURRET];

	// Soviet with live Tesla grid: target POWER first (blacks out teslas).
	if (is_soviet && tesla_count >= 2 && enemy_powered) {
		static StructType const _power[] = { STRUCT_ADVANCED_POWER, STRUCT_POWER };
		TARGET t = pick_best(_power, ARRAY_SIZE(_power));
		if (Target_Legal(t)) return t;
	}

	// Allied (or unpowered-Soviet) with heavy static defenses: target
	// the turrets directly before going for buildings behind them.
	if (!is_soviet && turret_count >= 3) {
		static StructType const _turrets[] = {
			STRUCT_TURRET, STRUCT_PILLBOX, STRUCT_CAMOPILLBOX, STRUCT_FLAME_TURRET
		};
		TARGET t = pick_best(_turrets, ARRAY_SIZE(_turrets));
		if (Target_Legal(t)) return t;
	}

	// Generic "3+ powered defenses" = still go for power (legacy behavior).
	if (powered_defense >= 3) {
		static StructType const _power[] = { STRUCT_POWER, STRUCT_ADVANCED_POWER };
		TARGET t = pick_best(_power, ARRAY_SIZE(_power));
		if (Target_Legal(t)) return t;
	}

	// Production layer: kill the factories so they can't rebuild.
	static StructType const _production[] = {
		STRUCT_WEAP, STRUCT_AIRSTRIP, STRUCT_HELIPAD
	};
	TARGET t = pick_best(_production, ARRAY_SIZE(_production));
	if (Target_Legal(t)) return t;

	// Top-tier HVTs: CY and superweapons.
	static StructType const _hvt_tier1[] = {
		STRUCT_CONST, STRUCT_MSLO, STRUCT_CHRONOSPHERE, STRUCT_IRON_CURTAIN
	};
	t = pick_best(_hvt_tier1, ARRAY_SIZE(_hvt_tier1));
	if (Target_Legal(t)) return t;

	// Fallback: economy and tech.
	static StructType const _hvt_tier2[] = {
		STRUCT_ADVANCED_TECH, STRUCT_SOVIET_TECH, STRUCT_REFINERY
	};
	t = pick_best(_hvt_tier2, ARRAY_SIZE(_hvt_tier2));
	if (Target_Legal(t)) return t;

	return TARGET_NONE;
}


bool HouseClass::AI_Attack(UrgencyType )
{
	assert(Houses.ID(this) == ID);

	// Minimum-armor gate + GARRISON FLOOR: never empty the base. The
	// garrison floor (units that always stay home) is enforced inside
	// the dispatch loop. The entry threshold here decides whether a
	// wave is even attempted.
	//   - No LLM input: need armor >= min_armor_to_attack (12).
	//   - LLM PUSH_*  : need armor >= garrison_floor + 2 (8) so even a
	//                   small force will actually leave when authorized.
	// Bumped again — 1v1 feedback: 8-unit waves were too weak to crack a
	// player with real defenses. Requiring 25+ armor (30+ for
	// non-LLM-authorized) means each wave commits 12-15 vehicles — a
	// genuine threat instead of a trickle.
	int garrison_floor = 10;
	int min_armor_to_attack = 30;
	if (!IsHuman) {
		LLMAdvice advice = LLMAdvisor_Snapshot_Advice(this->ID);
		bool fresh = advice.ReceivedTickMs != 0 &&
			(GetTickCount() - advice.ReceivedTickMs) < 45000;

		// LLM VETO: if the model picked a non-attacking strategy AND we
		// don't already have an overwhelming force, suppress the wave.
		// ARMOR OVERRIDE: once armor >= 25 OR credits > 20000, ignore
		// the passive advice and attack anyway. Hoarding 30+ Mammoths
		// and 70K credits with ARMY_BUILD forever was the bug the user
		// kept seeing — the veto needs a cap so giant armies actually
		// get used.
		int armor_now_veto = (int)CurUnits
		                   - (int)UQuantity[UNIT_HARVESTER]
		                   - (int)UQuantity[UNIT_MCV];
		bool armor_override = (armor_now_veto >= 25) || ((long)Credits > 20000);

		if (fresh && !armor_override && (advice.Strategy == AISTRAT_DEFEND ||
		              advice.Strategy == AISTRAT_GROW ||
		              advice.Strategy == AISTRAT_ARMY_BUILD ||
		              advice.Strategy == AISTRAT_STAGE_ATTACK ||
		              advice.Strategy == AISTRAT_BUILD_DEFENSES ||
		              advice.Strategy == AISTRAT_SURRENDER ||
		              advice.Strategy == AISTRAT_SIEGE_PREP)) {
			Attack = TICKS_PER_MINUTE;
			return(true);
		}
		// DEFEND is special — honor it even with the override, but only
		// when genuine power emergency, not at 25+ armor idle.
		if (fresh && advice.Strategy == AISTRAT_DEFEND && LATime + TICKS_PER_MINUTE > Frame) {
			Attack = TICKS_PER_MINUTE;
			return(true);
		}

		// LLM RAID DISPATCH — surgical strikes bypass the main wave entirely.
		// The raid functions handle their own unit selection and targeting;
		// on success, suppress this wave cycle. On failure (insufficient
		// inventory), fall through to the normal wave logic.
		if (fresh && advice.Strategy == AISTRAT_RAID_CHRONO) {
			TARGET raid_target = TARGET_NONE;
			if (advice.TargetPriority != STRUCT_NONE) {
				// Find closest enemy building of the requested type.
				BuildingClass * best = NULL;
				int best_dist = 0x7FFFFFFF;
				for (int bi = 0; bi < Buildings.Count(); bi++) {
					BuildingClass * b = Buildings.Ptr(bi);
					if (b == NULL || b->IsInLimbo || b->Strength <= 0) continue;
					if ((HouseClass *)b->House == this) continue;
					if ((HouseClass *)b->House != NULL && Is_Ally(b->House)) continue;
					if (*b->Class != advice.TargetPriority) continue;
					int dx = Cell_X(Coord_Cell(b->Coord)) - Cell_X(Coord_Cell(Center));
					int dy = Cell_Y(Coord_Cell(b->Coord)) - Cell_Y(Coord_Cell(Center));
					int d = dx*dx + dy*dy;
					if (d < best_dist) { best_dist = d; best = b; }
				}
				if (best != NULL) raid_target = best->As_Target();
			}
			if (!Target_Legal(raid_target)) raid_target = Choose_Strategic_Target();
			if (Execute_Chrono_Raid(raid_target)) {
				Attack = TICKS_PER_MINUTE * 2;  // cooldown after raid
				return(true);
			}
			// Fall through to normal wave if no chronos available.
		}
		if (fresh && advice.Strategy == AISTRAT_RAID_ENGINEER) {
			TARGET raid_target = TARGET_NONE;
			if (advice.TargetPriority != STRUCT_NONE) {
				BuildingClass * best = NULL;
				int best_dist = 0x7FFFFFFF;
				for (int bi = 0; bi < Buildings.Count(); bi++) {
					BuildingClass * b = Buildings.Ptr(bi);
					if (b == NULL || b->IsInLimbo || b->Strength <= 0) continue;
					if ((HouseClass *)b->House == this) continue;
					if ((HouseClass *)b->House != NULL && Is_Ally(b->House)) continue;
					if (*b->Class != advice.TargetPriority) continue;
					int dx = Cell_X(Coord_Cell(b->Coord)) - Cell_X(Coord_Cell(Center));
					int dy = Cell_Y(Coord_Cell(b->Coord)) - Cell_Y(Coord_Cell(Center));
					int d = dx*dx + dy*dy;
					if (d < best_dist) { best_dist = d; best = b; }
				}
				if (best != NULL) raid_target = best->As_Target();
			}
			if (!Target_Legal(raid_target)) raid_target = Choose_Strategic_Target();
			if (Execute_Engineer_Raid(raid_target)) {
				Attack = TICKS_PER_MINUTE * 3;  // longer cooldown for capture raid
				return(true);
			}
		}

		bool llm_attack = advice.AttackNow && fresh;
		int armor = (int)CurUnits - (int)UQuantity[UNIT_HARVESTER] - (int)UQuantity[UNIT_MCV];
		// LLM authorization lets the wave fire at garrison + 15 (25 total)
		// — committing ~15 vehicles per wave rather than 8. Big enough to
		// actually punch through a player with Tesla coils + armor.
		// LLM-authorized attacks get a low gate — if the model says push,
		// trust it. Only hold back the garrison floor + 2 skeleton
		// defenders. Was garrison_floor + 15 (=23) which blocked every
		// push in low-economy games where armor hovers at 15-20.
		int gate = llm_attack ? (garrison_floor + 2) : min_armor_to_attack;
		if (armor < gate) {
			Attack = TICKS_PER_MINUTE * 3 / 4;
			return(true);
		}
	}

	// Aggression boost: original code rolled 33% to "hold" the wave (shuffle=true)
	// AND each unit then rolled 75% to dispatch — so only ~50% of the army
	// attacked per wave. Now: every wave commits, every armed unit goes.
	bool shuffle = false;
	bool forced = true;

	// Harvester-hunt roll: small % of attack waves go after the enemy
	// economy specifically (AI-Boost2 AIHarvesterHuntMadness, default 5).
	DoAntiHarvesterRun = Percent_Chance(AIBoost.AIHarvesterHuntMadness);

	// Pick one strategic target to anchor this wave on.
	//
	// LLM picks the focus. Two precedence levels:
	//   1. target_unit  — if set, find the closest enemy UNIT of that
	//                     type and gang on it (e.g. "MAMMOTH_TANK" so all
	//                     attackers focus-fire the lone mammoth).
	//   2. target       — building-type fallback (CONST_YARD, WAR_FACTORY).
	//   3. hardcoded ladder if both miss (or LLM advice is stale).
	//
	// Rally-point mustering: dispatched units are sent to a midpoint
	// between our base center and the target FIRST. They group up there
	// before the next wave switches them to engage. This is what makes
	// the wave look + behave like a coordinated push instead of a trickle.
	TARGET strategic = TARGET_NONE;
	if (!IsHuman) {
		LLMAdvice advice = LLMAdvisor_Snapshot_Advice(this->ID);
		bool advice_fresh = (advice.ReceivedTickMs != 0 &&
			(GetTickCount() - advice.ReceivedTickMs) < 45000);

		// 1. Target enemy UNIT type if specified.
		if (advice_fresh && advice.TargetUnitType != UNIT_NONE) {
			UnitClass * best = NULL;
			int best_dist = 0x7FFFFFFF;
			for (int ui = 0; ui < Units.Count(); ui++) {
				UnitClass * u = Units.Ptr(ui);
				if (u == NULL || u->IsInLimbo || u->Strength <= 0) continue;
				if ((HouseClass *)u->House == this) continue;
				if ((HouseClass *)u->House != NULL && Is_Ally(u->House)) continue;
				if (*u != advice.TargetUnitType) continue;
				int dx = Cell_X(Coord_Cell(u->Coord)) - Cell_X(Coord_Cell(Center));
				int dy = Cell_Y(Coord_Cell(u->Coord)) - Cell_Y(Coord_Cell(Center));
				int d = dx*dx + dy*dy;
				if (d < best_dist) { best_dist = d; best = u; }
			}
			if (best != NULL) strategic = best->As_Target();
		}
		// 2. Target enemy BUILDING type if no unit picked (or no enemy unit of that type).
		if (!Target_Legal(strategic) && advice_fresh && advice.TargetPriority != STRUCT_NONE) {
			BuildingClass * best = NULL;
			int best_dist = 0x7FFFFFFF;
			for (int bi = 0; bi < Buildings.Count(); bi++) {
				BuildingClass * b = Buildings.Ptr(bi);
				if (b == NULL || b->IsInLimbo || b->Strength <= 0) continue;
				if ((HouseClass *)b->House == this) continue;
				if ((HouseClass *)b->House != NULL && Is_Ally(b->House)) continue;
				if (*b->Class != advice.TargetPriority) continue;
				int dx = Cell_X(Coord_Cell(b->Coord)) - Cell_X(Coord_Cell(Center));
				int dy = Cell_Y(Coord_Cell(b->Coord)) - Cell_Y(Coord_Cell(Center));
				int d = dx*dx + dy*dy;
				if (d < best_dist) { best_dist = d; best = b; }
			}
			if (best != NULL) strategic = best->As_Target();
		}
	}
	if (!Target_Legal(strategic)) strategic = Choose_Strategic_Target();

	// FLANK-AWARE RALLY POINT — uses the power grid (influence map) to
	// pick the weakest approach direction. Replaces the old per-building
	// arbitrary-weight scan with real military_power (HP + firepower×3)
	// for every unit + building in each quadrant around the target.
	CELL rally_cell = -1;
	if (Target_Legal(strategic)) {
		COORDINATE tcoord = ::As_Coord(strategic);
		int tx = Cell_X(Coord_Cell(tcoord));
		int ty = Cell_Y(Coord_Cell(tcoord));

		// Query power grid for enemy power in each quadrant around the
		// target. We need to know which house owns the target so we can
		// query the right layer.
		int target_house_id = -1;
		{
			ObjectClass * tobj = As_Object(strategic);
			if (tobj != NULL) {
				HousesType owner = tobj->Owner();
				if (owner != HOUSE_NONE) {
					HouseClass * th = HouseClass::As_Pointer(owner);
					if (th != NULL) target_house_id = th->ID;
				}
			}
		}

		int def_per_dir[4] = {0,0,0,0};
		int best_dir = 0;
		if (target_house_id >= 0) {
			best_dir = LLMAdvisor_Power_By_Quadrant(
				(int)Coord_Cell(tcoord), target_house_id, def_per_dir);
		}

		// Tie-break among equally-weak dirs: prefer the one closest to
		// our own base (shorter detour).
		int cx = Cell_X(Coord_Cell(Center));
		int cy = Cell_Y(Coord_Cell(Center));
		int min_def = def_per_dir[best_dir];
		int best_score = 0x7fffffff;
		static int const OFFX[4] = {  0,  18,   0, -18 }; // N E S W
		static int const OFFY[4] = {-18,   0,  18,   0 };
		for (int d = 0; d < 4; d++) {
			if (def_per_dir[d] != min_def) continue;
			int rx = tx + OFFX[d];
			int ry = ty + OFFY[d];
			int bdx = rx - cx; if (bdx < 0) bdx = -bdx;
			int bdy = ry - cy; if (bdy < 0) bdy = -bdy;
			int score = bdx + bdy;
			if (score < best_score) { best_score = score; best_dir = d; }
		}

		// Rally is 18 cells from the target on the soft side — far
		// enough that the engine's shortest-path calculator MUST bend
		// around defenses on the other sides instead of cutting through.
		int rx = tx + OFFX[best_dir];
		int ry = ty + OFFY[best_dir];

		// INTERMEDIATE-BASE DEFLECTION — if a third-party enemy base sits
		// near the line from our base to the rally, shift the rally
		// orthogonally away from that base. Forces the engine's
		// pathfinder to route AROUND the intermediate base instead of
		// through its defenses. Only handles one intermediate cleanly;
		// gauntlet scenarios may need a NavQueue waypoint upgrade later.
		//
		// Corridor check: project each third-party base center onto the
		// our-center -> rally segment. If projection falls inside the
		// segment AND perpendicular distance < ~8 cells, it's "in the
		// way" and gets pushed out of.
		{
			int sx = rx - cx;
			int sy = ry - cy;
			int seg_len_sq = sx*sx + sy*sy;
			if (seg_len_sq > 0) {
				int deflect_dx = 0, deflect_dy = 0;
				int strongest_weight = 0;
				for (int hi = 0; hi < Houses.Count(); hi++) {
					HouseClass * other = Houses.Ptr(hi);
					if (other == NULL || !other->IsActive) continue;
					if (other == this) continue;
					if (Is_Ally(other)) continue;
					// Skip the target's owner — we WANT to approach them.
					if (Target_Legal(strategic)) {
						ObjectClass * tobj = As_Object(strategic);
						if (tobj != NULL && tobj->Owner() == other->Class->House) continue;
					}
					// Compute other's base center by averaging its building
					// coordinates. Skip if no buildings (ghost slot).
					long ax = 0, ay = 0; int nb = 0;
					for (int bi = 0; bi < Buildings.Count(); bi++) {
						BuildingClass * eb = Buildings.Ptr(bi);
						if (eb == NULL || eb->IsInLimbo || eb->Strength <= 0) continue;
						if ((HouseClass *)eb->House != other) continue;
						ax += Cell_X(Coord_Cell(eb->Coord));
						ay += Cell_Y(Coord_Cell(eb->Coord));
						nb++;
					}
					if (nb == 0) continue;
					int ox = (int)(ax / nb);
					int oy = (int)(ay / nb);

					// Project (ox,oy) onto segment from (cx,cy) -> (rx,ry).
					int ox_rel = ox - cx;
					int oy_rel = oy - cy;
					int dot = ox_rel * sx + oy_rel * sy;
					if (dot <= 0 || dot >= seg_len_sq) continue;  // outside segment
					// Perpendicular distance squared via cross.
					long cross = (long)ox_rel * sy - (long)oy_rel * sx;
					long perp_sq = (cross * cross) / seg_len_sq;
					int const CORRIDOR_CELLS = 8;
					if (perp_sq > (long)CORRIDOR_CELLS * CORRIDOR_CELLS) continue;

					// In the way. Weight by building count so the fattest
					// intermediate base wins if multiple lie on the path.
					if (nb > strongest_weight) {
						strongest_weight = nb;
						// Perpendicular unit-ish vector (flip sign to push
						// AWAY from the intermediate base). Use integer
						// approximation — magnitude normalized to ~12 cells.
						// Perp direction from segment: (-sy, sx). Pick
						// whichever side of the line the base is on, then
						// flip so rally moves to the opposite side.
						int side = (cross > 0) ? 1 : -1;
						// To push rally away, deflect toward +side * (sy, -sx).
						// Normalize using a cheap |sx|+|sy| magnitude.
						int mag = (sx < 0 ? -sx : sx) + (sy < 0 ? -sy : sy);
						if (mag < 1) mag = 1;
						int const DEFLECT_CELLS = 12;
						deflect_dx = (  sy * side * DEFLECT_CELLS) / mag;
						deflect_dy = (-(sx) * side * DEFLECT_CELLS) / mag;
					}
				}
				if (strongest_weight > 0) {
					rx += deflect_dx;
					ry += deflect_dy;
				}
			}
		}

		// Clamp to map bounds before touching the cell lookup.
		int rx_c = rx, ry_c = ry;
		int map_w = Map.MapCellWidth, map_h = Map.MapCellHeight;
		int map_x = Map.MapCellX,     map_y = Map.MapCellY;
		if (rx_c < map_x)             rx_c = map_x + 1;
		if (rx_c >= map_x + map_w)    rx_c = map_x + map_w - 2;
		if (ry_c < map_y)             ry_c = map_y + 1;
		if (ry_c >= map_y + map_h)    ry_c = map_y + map_h - 2;
		rally_cell = XY_Cell(rx_c, ry_c);
		if (rally_cell <= 0 || rally_cell >= MAP_CELL_TOTAL) rally_cell = -1;

		// TERRAIN PASSABILITY — the rally must be reachable by wheeled
		// units. If the computed cell is water/tree/cliff, snap to the
		// nearest passable cell within a growing radius. Without this,
		// the flank deflection could put the rally on unreachable
		// terrain and the whole wave stalls walking toward a dead end.
		if (rally_cell > 0) {
			CELL safe = Map.Nearby_Location(
				rally_cell, SPEED_WHEEL, -1, MZONE_NORMAL, false);
			if (safe != 0) {
				rally_cell = safe;
			}
		}
	}

	int index;
	for (index = 0; index < Aircraft.Count(); index++) {
		AircraftClass * a = Aircraft.Ptr(index);

		if (a != NULL && !a->IsInLimbo && a->House == this && a->Strength > 0) {
			if (!shuffle && a->Is_Weapon_Equipped() && (forced || Percent_Chance(75))) {
				if (Target_Legal(strategic)) a->ArchiveTarget = strategic;
				a->Assign_Mission(MISSION_HUNT);
			}
		}
	}
	// Chrono Tank group-jump (AI-Boost2): when the AI has enough Chrono
	// Tanks and a strategic target, teleport them all onto one land cell
	// near the target this wave. Below the threshold, each one chases
	// normally.
	CELL chrono_jump_cell = -1;
	if (!IsHuman && Target_Legal(strategic) &&
	    (int)UQuantity[UNIT_CHRONOTANK] >= AIBoost.AIMaxChronotanks) {
		CELL tcell = Coord_Cell(::As_Coord(strategic));
		CELL free_cell = Map.Nearby_Location(tcell, SPEED_WHEEL, -1, MZONE_NORMAL, false);
		if (free_cell != 0) chrono_jump_cell = free_cell;
	}

	// Garrison enforcement: dispatch up to (armor - garrison_floor) units,
	// then leave the remaining as base defenders. AI houses only.
	// GARRISON CAP — ALWAYS leave at least 50% of armor at home, plus
	// the hard floor of 8. So with 20 vehicles, dispatch <= 10 (50%
	// rule wins). With 40 vehicles, dispatch <= 20. Was previously
	// just (armor - garrison_floor) which dispatched 32 of 40 (80%) —
	// AI was emptying its base for big pushes and getting back-doored.
	int armor_now = (int)CurUnits - (int)UQuantity[UNIT_HARVESTER] - (int)UQuantity[UNIT_MCV];
	int dispatch_cap_floor = armor_now - garrison_floor;
	int dispatch_cap_half  = armor_now / 2;
	int max_dispatch = IsHuman ? armor_now :
		(dispatch_cap_floor < dispatch_cap_half ? dispatch_cap_floor : dispatch_cap_half);
	if (max_dispatch < 0) max_dispatch = 0;

	// POWER HOARD BONUS: if an AI has massive armor (20+), the 50% rule
	// leaves 10+ units idle at home while the wave walks. Lift the cap
	// to 75% dispatch so big armies actually commit. Was causing USSR
	// with 30 Mammoths to send 15 while 15 sat at base doing nothing.
	if (!IsHuman && armor_now >= 20) {
		int dispatch_cap_big = (armor_now * 3) / 4;
		if (dispatch_cap_big > max_dispatch) max_dispatch = dispatch_cap_big;
		if (max_dispatch > dispatch_cap_floor) max_dispatch = dispatch_cap_floor;
	}
	int dispatched = 0;

	for (index = 0; index < Units.Count(); index++) {
		UnitClass * u = Units.Ptr(index);

		if (u != NULL && !u->IsInLimbo && u->House == this && u->Strength > 0) {
			// Chrono jump — respects max_dispatch (garrison rule) and
			// FANS OUT each chrono to a different nearby cell instead
			// of stacking them on one landing spot. Ring offsets cycle
			// per chrono so chronos land in a loose arc around target.
			if (*u == UNIT_CHRONOTANK && chrono_jump_cell != -1 &&
			    dispatched < max_dispatch) {
				static int const RING_DX[8] = { 0, 2, 2, 2, 0,-2,-2,-2};
				static int const RING_DY[8] = {-2,-2, 0, 2, 2, 2, 0,-2};
				int slot = dispatched % 8;
				int ox = Cell_X(chrono_jump_cell) + RING_DX[slot];
				int oy = Cell_Y(chrono_jump_cell) + RING_DY[slot];
				CELL landing = XY_Cell(ox, oy);
				CELL safe = Map.Nearby_Location(landing, SPEED_WHEEL, -1, MZONE_NORMAL, false);
				if (safe == 0) safe = chrono_jump_cell;
				u->Teleport_To(safe);
				Sound_Effect(VOC_CHRONO, u->Coord);
				if (Target_Legal(strategic)) u->ArchiveTarget = strategic;
				u->Assign_Mission(MISSION_HUNT);
				dispatched++;
				continue;
			}
			if (!shuffle && u->Is_Weapon_Equipped() && (forced || Percent_Chance(75))
			    && dispatched < max_dispatch) {
				if (Target_Legal(strategic)) {
					u->ArchiveTarget = strategic;
					// Two-phase wave: TRANSIT (MOVE) until at flank rally,
					// then ENGAGE (HUNT). MISSION_MOVE makes units walk
					// without engaging anything en route — they don't get
					// distracted by harvesters or pulled into half-cooked
					// fights along the flank route. Once they reach the
					// rally, switch to HUNT so they actually fight.
					//
					// SKIP RALLY if unit is already deep in the fight.
					// Previously, a unit that had just destroyed an HVT
					// and was sitting inside the enemy base would get
					// yanked BACK to the midpoint rally on the next wave,
					// creating the "attack, return to base, try again"
					// dance the player was seeing. If the unit is already
					// within 8 cells of the new strategic or 10 cells of
					// the enemy's center, skip PHASE 1 entirely.
					CELL ucell = Coord_Cell(u->Coord);
					int near_rally = 999999;
					if (rally_cell != -1) {
						int dx = Cell_X(ucell) - Cell_X(rally_cell);
						int dy = Cell_Y(ucell) - Cell_Y(rally_cell);
						near_rally = dx*dx + dy*dy;
					}
					bool already_engaged = false;
					{
						COORDINATE scoord = ::As_Coord(strategic);
						if (scoord != 0) {
							int sdx = Cell_X(Coord_Cell(scoord)) - Cell_X(ucell);
							int sdy = Cell_Y(Coord_Cell(scoord)) - Cell_Y(ucell);
							if (sdx*sdx + sdy*sdy <= 64) already_engaged = true;  // 8 cells
						}
						HouseClass * ehouse = (Enemy != HOUSE_NONE) ? HouseClass::As_Pointer(Enemy) : NULL;
						if (!already_engaged && ehouse != NULL && ehouse->Center != 0) {
							int edx = Cell_X(Coord_Cell(ehouse->Center)) - Cell_X(ucell);
							int edy = Cell_Y(Coord_Cell(ehouse->Center)) - Cell_Y(ucell);
							if (edx*edx + edy*edy <= 100) already_engaged = true;  // 10 cells
						}
					}
					if (rally_cell != -1 && near_rally > 36 && !already_engaged) {
						// PHASE 1 transit — pure move, no engagement.
						u->Assign_Destination(::As_Target(rally_cell));
						u->Assign_Target(TARGET_NONE);
						u->Assign_Mission(MISSION_MOVE);
					} else {
						// PHASE 2 engage — autotarget retaliation but
						// gravitate to the strategic anchor.
						u->Assign_Destination(strategic);
						u->Assign_Target(TARGET_NONE);
						u->Assign_Mission(MISSION_HUNT);
					}
				} else {
					u->Assign_Mission(MISSION_HUNT);
				}
				dispatched++;
			} else {
				if (Percent_Chance(20) && u->Mission == MISSION_GUARD_AREA && Which_Zone(u) != ZONE_NONE) {
					u->ArchiveTarget = ::As_Target(Where_To_Go(u));
				}
			}
		}
	}
	for (index = 0; index < Infantry.Count(); index++) {
		InfantryClass * i = Infantry.Ptr(index);

		if (i != NULL && !i->IsInLimbo && i->House == this && i->Strength > 0) {
			// Scatter-first (anti-stuck): always kick the infantryman before
			// picking a mission so stalled units re-enter pathfinding.
			i->Scatter(false, true, true);

			// Support units stay in base and auto-heal/repair via GUARD_AREA.
			if (*i == INFANTRY_MEDIC || *i == INFANTRY_MECHANIC) {
				i->Assign_Mission(MISSION_GUARD_AREA);
			}
			// Engineers always hunt toward the strategic anchor (so they
			// beeline for a capture target instead of getting lost in shuffle).
			else if (*i == INFANTRY_RENOVATOR) {
				if (Target_Legal(strategic)) i->ArchiveTarget = strategic;
				i->Assign_Mission(MISSION_HUNT);
			}
			// Spy/Thief: always dispatch (bypass shuffle/percent gates).
			else if (*i == INFANTRY_SPY || *i == INFANTRY_THIEF) {
				if (Target_Legal(strategic)) i->ArchiveTarget = strategic;
				i->Assign_Mission(MISSION_HUNT);
			}
			else if (!shuffle && i->Is_Weapon_Equipped() && (forced || Percent_Chance(75))) {
				if (Target_Legal(strategic)) i->ArchiveTarget = strategic;
				i->Assign_Mission(MISSION_HUNT);
			} else {
				if (Percent_Chance(20) && i->Mission == MISSION_GUARD_AREA && Which_Zone(i) != ZONE_NONE) {
					i->ArchiveTarget = ::As_Target(Where_To_Go(i));
				}
			}
		}
	}
	// MULTI-WAVE CADENCE. Instead of always setting Attack to the
	// "full cooldown" value (45-150s range), we now track how many
	// consecutive waves have fired in the current attack cycle. The
	// first 3 waves fire back-to-back (~30s apart) — wave 1 softens
	// defenses, wave 2 pushes through, wave 3 cleans up. After the
	// 3rd wave completes, enter a long cooldown (~3-4 min) to
	// rebuild before the next cycle. This gives the AI true
	// multi-wave pressure instead of one-and-wait.
	//
	// The wave counter is ONLY incremented when a wave ACTUALLY
	// dispatched units. Aborted waves (garrison gate fail, armor too
	// low, LLM veto) don't count — they use the 45s re-check cadence
	// set at the abort site, not this cycle logic.
	if (dispatched > 0 && !IsHuman) {
		AIWaveCountInCycle++;
		if (AIWaveCountInCycle < 3) {
			// Short delay before next wave in same cycle: 25-40 seconds.
			Attack = Random_Pick(TICKS_PER_MINUTE * 5 / 12,
			                     TICKS_PER_MINUTE * 2 / 3);
		} else {
			// Cycle complete — long cooldown before next 3-wave cycle.
			Attack = Random_Pick(TICKS_PER_MINUTE * 2,
			                     TICKS_PER_MINUTE * 4);
			AIWaveCountInCycle = 0;
		}
	} else {
		// Human-owned (shouldn't hit this path) or nothing dispatched.
		// Fall back to stock-ish cadence.
		Attack = Rule.AttackInterval * Random_Pick(TICKS_PER_MINUTE/3, (TICKS_PER_MINUTE*4)/3);
	}
	return(true);
}


/*
**	Given the specified urgency, build a power structure to meet
**	this need.
*/
bool HouseClass::AI_Build_Power(UrgencyType ) const
{
	assert(Houses.ID(this) == ID);

	return(false);
}


/*
**	Given the specified urgency, build base defensive structures
**	according to need and according to existing base disposition.
*/
bool HouseClass::AI_Build_Defense(UrgencyType ) const
{
	assert(Houses.ID(this) == ID);

	return(false);
}

/*
**	Given the specified urgency, build offensive units according
**	to need and according to the opponents base defenses.
*/
bool HouseClass::AI_Build_Offense(UrgencyType ) const
{
	assert(Houses.ID(this) == ID);

	return(false);
}

/*
**	Given the specified urgency, build income producing
**	structures according to need.
*/
bool HouseClass::AI_Build_Income(UrgencyType ) const
{
	assert(Houses.ID(this) == ID);

	return(false);
}


bool HouseClass::AI_Fire_Sale(UrgencyType urgency)
{
	assert(Houses.ID(this) == ID);

	if (CurBuildings && urgency == URGENCY_CRITICAL) {
		Fire_Sale();
		Do_All_To_Hunt();
		return(true);
	}
	return(false);
}

/*
**	Given the specified urgency, build an engineer.
*/
bool HouseClass::AI_Build_Engineer(UrgencyType ) const
{
	assert(Houses.ID(this) == ID);

	return(false);
}

/*
**	Given the specified urgency, sell of some power since
**	there appears to be excess.
*/
bool HouseClass::AI_Lower_Power(UrgencyType ) const
{
	assert(Houses.ID(this) == ID);

	BuildingClass * b = Find_Building(STRUCT_POWER);
	if (b != NULL) {
		b->Sell_Back(1);
		return(true);
	}

	b = Find_Building(STRUCT_ADVANCED_POWER);
	if (b != NULL) {
		b->Sell_Back(1);
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * HouseClass::AI_Raise_Power -- Try to raise power levels by selling off buildings.           *
 *                                                                                             *
 *    This routine is called when the computer needs to raise power by selling off buildings.  *
 *    Usually this occurs because of some catastrophe that has lowered power levels to         *
 *    the danger zone.                                                                         *
 *                                                                                             *
 * INPUT:   urgency  -- The urgency that the power needs to be raised. This controls what      *
 *                      buildings will be sold.                                                *
 *                                                                                             *
 * OUTPUT:  bool; Was a building sold to raise power?                                          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/02/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::AI_Raise_Power(UrgencyType urgency) const
{
	assert(Houses.ID(this) == ID);

	/*
	**	Sell off structures in this order.
	*/
	static struct {
		StructType Structure;
		UrgencyType Urgency;
	} _types[] = {
		// Superweapons and tech structures intentionally removed from this
		// list -- selling them cripples the AI's late-game. Power must come
		// from secondary structures.
		{STRUCT_SHIP_YARD, URGENCY_LOW},
		{STRUCT_SUB_PEN, URGENCY_LOW},
		{STRUCT_FORWARD_COM, URGENCY_LOW},
		{STRUCT_RADAR, URGENCY_MEDIUM},
		{STRUCT_REPAIR, URGENCY_MEDIUM},
		{STRUCT_TESLA, URGENCY_HIGH}
	};

	/*
	**	Find a structure to sell and then sell it. Bail from further scanning until
	**	the next time.
	*/
	for (int i = 0; i < ARRAY_SIZE(_types); i++) {
		if (urgency >= _types[i].Urgency) {
			BuildingClass * b = Find_Building(_types[i].Structure);
			if (b != NULL) {
				b->Sell_Back(1);
				return(true);
			}
		}
	}
	return(false);
}


/***********************************************************************************************
 * HouseClass::AI_Raise_Money -- Raise emergency cash by selling buildings.                    *
 *                                                                                             *
 *    This routine handles the situation where the computer desperately needs cash but cannot  *
 *    wait for normal harvesting to raise it. Buildings must be sold.                          *
 *                                                                                             *
 * INPUT:   urgency  -- The urgency level that cash must be raised. The greater the urgency,   *
 *                      the more important the buildings that can be sold become.              *
 *                                                                                             *
 * OUTPUT:  bool; Was a building sold to raise cash?                                           *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/02/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::AI_Raise_Money(UrgencyType urgency) const
{
	assert(Houses.ID(this) == ID);

	/*
	**	Sell off structures in this order.
	*/
	static struct {
		StructType	Structure;
		UrgencyType	Urgency;
	} _types[] = {
		// Superweapons and tech structures intentionally removed -- selling
		// them was the cause of "AI builds tech center then immediately
		// sells it" behavior.
		{STRUCT_SHIP_YARD, URGENCY_LOW},
		{STRUCT_SUB_PEN, URGENCY_LOW},
		{STRUCT_FORWARD_COM, URGENCY_LOW},
		// STRUCT_STORAGE removed: silos are now actively built (3 forced)
		// and shouldn't be sold off in routine money-raise operations.
		{STRUCT_REPAIR,URGENCY_LOW},
		{STRUCT_TESLA,URGENCY_MEDIUM},
		{STRUCT_HELIPAD,URGENCY_MEDIUM},
		{STRUCT_POWER,URGENCY_HIGH},
		{STRUCT_AIRSTRIP,URGENCY_HIGH},
//		{STRUCT_WEAP,URGENCY_HIGH},
//		{STRUCT_BARRACKS,URGENCY_HIGH},
//		{STRUCT_TENT,URGENCY_HIGH},
		{STRUCT_CONST,URGENCY_CRITICAL}
	};
	BuildingClass * b = 0;

	/*
	**	Find a structure to sell and then sell it. Bail from further scanning until
	**	the next time.
	*/
	for (int i = 0; i < ARRAY_SIZE(_types); i++) {
		if (urgency >= _types[i].Urgency) {
			b = Find_Building(_types[i].Structure);
			if (b != NULL) {
				b->Sell_Back(1);
				return(true);
			}
		}
	}
	return(false);
}


#ifdef NEVER

/***********************************************************************************************
 * HouseClass::AI_Base_Defense -- Handles maintaining a strong base defense.                   *
 *                                                                                             *
 *    This logic is used to maintain a base defense.                                           *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of game frames to delay before calling this routine again. *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int HouseClass::AI_Base_Defense(void)
{
	assert(Houses.ID(this) == ID);

	/*
	**	Check to find if any zone of the base is over defended. Such zones should have
	**	some of their defenses sold off to make better use of the money.
	*/

	/*
	**	Make sure that the core defense is only about 1/2 of the perimeter defense average.
	*/
	int average = 0;
	for (ZoneType z = ZONE_NORTH; z < ZONE_COUNT; z++) {
		average += ZoneInfo[z].AirDefense;
		average += ZoneInfo[z].ArmorDefense;
		average += ZoneInfo[z].InfantryDefense;
	}
	average /= (ZONE_COUNT-ZONE_NORTH);

	/*
	**	If the core value is greater than the average, then sell off some of the
	**	inner defensive structures.
	*/
	int core = ZoneInfo[ZONE_CORE].AirDefense + ZoneInfo[ZONE_CORE].ArmorDefense + ZoneInfo[ZONE_CORE].InfantryDefense;
	if (core >= average) {
		static StructType _stype[] = {
			STRUCT_GTOWER,
			STRUCT_TURRET,
			STRUCT_ATOWER,
			STRUCT_OBELISK,
			STRUCT_TESLA,
			STRUCT_SAM
		};
		BuildingClass * b;

		for (int index = 0; index < sizeof(_stype)/sizeof(_stype[0]); index++) {
			b = Find_Building(_stype[index], ZONE_CORE);
			if (b) {
				b->Sell_Back(1);
				break;
			}
		}
	}

	/*
	**	If the enemy doesn't have any offensive air capability, then sell off any
	**	SAM sites. Only do this when money is moderately low.
	*/
	if (Available_Money() < 1000 && (ActiveBScan & STRUCTF_SAM)) {

		/*
		**	Scan to find if ANY human opponents have aircraft or a helipad. If one
		** is found then consider that opponent to have a valid air threat potential.
		**	Don't sell off SAM sites in that case.
		*/
		bool nothreat = true;
		for (HousesType h = HOUSE_FIRST; h < HOUSE_COUNT; h++) {
			HouseClass * house = HouseClass::As_Pointer(h);

			if (house && house->IsActive && house->IsHuman && !Is_Ally(house)) {
				if ((house->ActiveAScan & (AIRCRAFTF_ORCA|AIRCRAFTF_TRANSPORT|AIRCRAFTF_HELICOPTER)) || (house->ActiveBScan & STRUCTF_HELIPAD)) {
					nothreat = false;
					break;
				}
			}
		}
	}

	return(TICKS_PER_SECOND*5);
}
#endif


/***********************************************************************************************
 * HouseClass::AI_Building -- Determines what building to build.                               *
 *                                                                                             *
 *    This routine handles the general case of determining what building to build next.        *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of game frames to delay before calling this routine again. *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/29/1995 JLB : Created.                                                                 *
 *   11/03/1996 JLB : Tries to match aircraft of enemy                                         *
 *=============================================================================================*/
int HouseClass::AI_Building(void)
{
	assert(Houses.ID(this) == ID);

	// Rotation must run before early-return (see AI_Unit fix above).
	if (!IsHuman) {
		AICurrentNrOfConstYards = (int)BQuantity[STRUCT_CONST];
		AICurrentSelectedConstYard++;
		if (AICurrentSelectedConstYard > AICurrentNrOfConstYards || AICurrentSelectedConstYard < 1) {
			AICurrentSelectedConstYard = 1;
		}
	}

	if (BuildStructure != STRUCT_NONE) return(TICKS_PER_SECOND);

	if (Session.Type == GAME_NORMAL && Base.House == Class->House) {
		BaseNodeClass * node = Base.Next_Buildable();
		if (node) {
			BuildStructure = node->Type;
		}
	}

	if (IsBaseBuilding) {
		/*
		**	Don't suggest anything to build if the base is already big enough.
		*/
		unsigned int quant = 0;
		for (HousesType h = HOUSE_FIRST; h < HOUSE_COUNT; h++) {
			HouseClass const * hptr = HouseClass::As_Pointer(h);

			if (hptr != NULL && hptr->IsActive && hptr->IsHuman && quant < hptr->CurBuildings) {
				quant = hptr->CurBuildings;
			}
		}
		quant += Rule.BaseSizeAdd;

// TCTC -- Should multiply largest player base by some rational number.
//		if (CurBuildings >= quant) return(TICKS_PER_SECOND);

		BuildChoice.Free_All();
		BuildChoiceClass * choiceptr;
		StructType stype = STRUCT_NONE;
		int money = Available_Money();
		int level = Control.TechLevel;
		bool hasincome = (BQuantity[STRUCT_REFINERY] > 0 && !IsTiberiumShort && UQuantity[UNIT_HARVESTER] > 0);
		BuildingTypeClass const * b = NULL;

		/*
		**	PHASE-DRIVEN BUILD ORDER (overrides everything else via
		**	URGENCY_CRITICAL). Stages the AI through a deliberate opening:
		**	  1. Barracks / Tent
		**	  2. Refinery
		**	  3. War Factory
		**	  4. Radar
		**	  5. First defense (any)
		**	  6. Service Depot
		**	  7. Second Barracks AND second War Factory (factory ×2 = build speed)
		**	  8. Tech Center
		**	  9. Superweapons (one per pass via existing block)
		**	10+. Maintenance (existing rules below)
		*/
		auto try_phase = [&](StructType st) -> bool {
			BuildingTypeClass const * pt = &BuildingTypeClass::As_Reference(st);
			if (!Can_Build(pt, ActLike)) return false;
			if (pt->Cost_Of() > money && !hasincome) return false;
			BuildChoiceClass * cp = BuildChoice.Alloc();
			if (cp != NULL) *cp = BuildChoiceClass(URGENCY_CRITICAL, st);
			return true;
		};
		bool phase_locked = false;

		// PHASE 0 — POWER EMERGENCY. Brownout (Power < Drain) means
		// every defense, radar, and superweapon is offline. Beats every
		// other phase including the first barracks. Otherwise we'd see
		// 5 unpowered Tesla coils sitting around while the AI builds
		// tanks. Fires before phase 1 unconditionally.
		if (!phase_locked && Power < Drain) {
			if (try_phase(STRUCT_ADVANCED_POWER) || try_phase(STRUCT_POWER)) phase_locked = true;
		}

		if (!phase_locked && BQuantity[STRUCT_BARRACKS] + BQuantity[STRUCT_TENT] == 0) {
			if (try_phase(STRUCT_BARRACKS) || try_phase(STRUCT_TENT)) phase_locked = true;
		}
		if (!phase_locked && BQuantity[STRUCT_REFINERY] == 0) {
			if (try_phase(STRUCT_REFINERY)) phase_locked = true;
		}
		// Silo follows every refinery 1:1. If silo count is below
		// refinery count, build a silo before doing anything else.
		if (!phase_locked && BQuantity[STRUCT_REFINERY] > 0 &&
		    BQuantity[STRUCT_STORAGE] < BQuantity[STRUCT_REFINERY]) {
			if (try_phase(STRUCT_STORAGE)) phase_locked = true;
		}
		// Phase 2.5: build 2nd refinery RIGHT after the 1st so the
		// economy can fund everything else without stalling.
		if (!phase_locked && BQuantity[STRUCT_REFINERY] < 2 && !IsTiberiumShort) {
			if (try_phase(STRUCT_REFINERY)) phase_locked = true;
		}
		// Silo for the 2nd refinery.
		if (!phase_locked && BQuantity[STRUCT_REFINERY] > 0 &&
		    BQuantity[STRUCT_STORAGE] < BQuantity[STRUCT_REFINERY]) {
			if (try_phase(STRUCT_STORAGE)) phase_locked = true;
		}
		if (!phase_locked && BQuantity[STRUCT_WEAP] == 0) {
			if (try_phase(STRUCT_WEAP)) phase_locked = true;
		}
		if (!phase_locked && BQuantity[STRUCT_RADAR] == 0) {
			if (try_phase(STRUCT_RADAR)) phase_locked = true;
		}
		// 2nd war factory MUST come before defense interleaving — the
		// defense rule was queueing turrets/tesla forever and locking
		// the phase before WF#2 ever got a chance. Tank parallelism
		// (rotation hack) is more valuable than another defensive ring.
		if (!phase_locked && BQuantity[STRUCT_WEAP] < 2) {
			if (try_phase(STRUCT_WEAP)) phase_locked = true;
		}
		// TECH CENTER also has to come before defense interleaving for
		// the same reason — the AI was capping out at "lots of pillboxes"
		// and never unlocking Mammoth/Chrono/superweapons. Once we have
		// a war factory + radar, push tech immediately.
		if (!phase_locked && BQuantity[STRUCT_RADAR] > 0 &&
		    BQuantity[STRUCT_ADVANCED_TECH] + BQuantity[STRUCT_SOVIET_TECH] == 0) {
			if (try_phase(STRUCT_SOVIET_TECH) || try_phase(STRUCT_ADVANCED_TECH)) phase_locked = true;
		}
		// SUPERWEAPONS one-at-a-time once tech exists. Iron Curtain
		// (Soviet) / Chronosphere (Allied) / MSLO (both). Was deferred
		// indefinitely by defense interleaving same as tech.
		if (!phase_locked &&
		    BQuantity[STRUCT_ADVANCED_TECH] + BQuantity[STRUCT_SOVIET_TECH] > 0) {
			if (BQuantity[STRUCT_MSLO] == 0) {
				if (try_phase(STRUCT_MSLO)) phase_locked = true;
			} else if (BQuantity[STRUCT_IRON_CURTAIN] + BQuantity[STRUCT_CHRONOSPHERE] == 0) {
				if (try_phase(STRUCT_IRON_CURTAIN) ||
				    try_phase(STRUCT_CHRONOSPHERE)) phase_locked = true;
			}
		}
		// MILESTONE DEFENSE QUOTA — defenses unlock in bursts at
		// strategic milestones, otherwise stay quiet (don't starve
		// tech/superweapon phases). td drops when defenses are killed,
		// so the same quota auto-rebuilds destroyed turrets next tick.
		//   1st WF complete    -> +3 defenses (initial perimeter)
		//   2nd WF complete    -> +5 (full ring once production scales)
		//   tech center        -> +3 (cover the HVT)
		//   MSLO               -> +3 (cover superweapon #1)
		//   IC/Chrono          -> +3 (cover superweapon #2)
		// Cumulative max ~17 defenses across all milestones.
		int defense_quota = 0;
		if (BQuantity[STRUCT_WEAP] >= 1) defense_quota += 3;
		if (BQuantity[STRUCT_WEAP] >= 2) defense_quota += 5;
		if (BQuantity[STRUCT_ADVANCED_TECH] + BQuantity[STRUCT_SOVIET_TECH] > 0) defense_quota += 3;
		if (BQuantity[STRUCT_MSLO] > 0) defense_quota += 3;
		if (BQuantity[STRUCT_IRON_CURTAIN] + BQuantity[STRUCT_CHRONOSPHERE] > 0) defense_quota += 3;

		if (!phase_locked && BQuantity[STRUCT_WEAP] >= 1) {
			int td = (int)BQuantity[STRUCT_PILLBOX] + (int)BQuantity[STRUCT_CAMOPILLBOX]
			       + (int)BQuantity[STRUCT_TURRET]  + (int)BQuantity[STRUCT_FLAME_TURRET]
			       + (int)BQuantity[STRUCT_TESLA]
			       + (int)BQuantity[STRUCT_SAM]    + (int)BQuantity[STRUCT_AAGUN];
			if (td < defense_quota) {
				// Heavy:light 2:1 rule for what to build.
				// Heavy = Turret (Allied) OR Tesla (Soviet). Try the
				// Allied option first; if it can't build (wrong faction)
				// fall through to Tesla so Soviet gets real defense
				// instead of stalling and dropping to flame turrets.
				int heavy = (int)BQuantity[STRUCT_TURRET] + (int)BQuantity[STRUCT_TESLA];
				int light = (int)BQuantity[STRUCT_PILLBOX] + (int)BQuantity[STRUCT_CAMOPILLBOX] + (int)BQuantity[STRUCT_FLAME_TURRET];
				bool need_heavy = (heavy < light * 2 + 1);
				// Full fallback chain so the defense NEVER silently fails
				// — Soviet pre-tech AI was getting stuck because TURRET
				// (Allied) and TESLA (needs Soviet Tech) both failed, so
				// heavy queue never locked and defense phase skipped.
				// Now always falls through to PILLBOX/FLAME if nothing
				// heavier is buildable.
				if (need_heavy) {
					if (try_phase(STRUCT_TURRET) || try_phase(STRUCT_TESLA) ||
					    try_phase(STRUCT_PILLBOX) || try_phase(STRUCT_FLAME_TURRET))
						phase_locked = true;
				} else {
					if (try_phase(STRUCT_PILLBOX) || try_phase(STRUCT_FLAME_TURRET) ||
					    try_phase(STRUCT_TURRET) || try_phase(STRUCT_TESLA))
						phase_locked = true;
				}
			}
		}
		// 2nd refinery is now queued in phase 2.5 (right after the first
		// one) to avoid mid-game resource starvation.
		// First defense: prefer Turret > Tesla (need power) > Pillbox > Flame.
		int total_def_now = BQuantity[STRUCT_PILLBOX] + BQuantity[STRUCT_CAMOPILLBOX]
		                  + BQuantity[STRUCT_TURRET]  + BQuantity[STRUCT_FLAME_TURRET]
		                  + BQuantity[STRUCT_TESLA];
		if (!phase_locked && total_def_now == 0) {
			// First defense priority: TURRET (Allied) -> TESLA (Soviet)
			// -> PILLBOX -> FLAME. The TESLA insertion gives Soviet
			// houses a proper anti-armor option instead of always
			// landing on flame turrets.
			if (try_phase(STRUCT_TURRET) || try_phase(STRUCT_TESLA) ||
			    try_phase(STRUCT_PILLBOX) || try_phase(STRUCT_FLAME_TURRET))
				phase_locked = true;
		}
		if (!phase_locked && BQuantity[STRUCT_REPAIR] == 0) {
			if (try_phase(STRUCT_REPAIR)) phase_locked = true;
		}
		if (!phase_locked && BQuantity[STRUCT_BARRACKS] + BQuantity[STRUCT_TENT] < 2) {
			if (try_phase(STRUCT_BARRACKS) || try_phase(STRUCT_TENT)) phase_locked = true;
		}
		if (!phase_locked && BQuantity[STRUCT_WEAP] < 2) {
			if (try_phase(STRUCT_WEAP)) phase_locked = true;
		}
		if (!phase_locked && BQuantity[STRUCT_ADVANCED_TECH] + BQuantity[STRUCT_SOVIET_TECH] == 0) {
			if (try_phase(STRUCT_ADVANCED_TECH) || try_phase(STRUCT_SOVIET_TECH)) phase_locked = true;
		}

		// Phase 10 (ongoing): keep refineries growing with the base.
		// Each new refinery is paired with a silo (1:1).
		{
			int ref_target = (int)Round_Up(Rule.RefineryRatio * fixed(CurBuildings));
			if (ref_target < 2) ref_target = 2;
			if (!phase_locked && !IsTiberiumShort &&
			    (int)BQuantity[STRUCT_REFINERY] < ref_target &&
			    (int)BQuantity[STRUCT_REFINERY] < (int)Rule.RefineryLimit) {
				if (try_phase(STRUCT_REFINERY)) phase_locked = true;
			}
		}
		// Continuous silo follow-up.
		if (!phase_locked && BQuantity[STRUCT_REFINERY] > 0 &&
		    BQuantity[STRUCT_STORAGE] < BQuantity[STRUCT_REFINERY]) {
			if (try_phase(STRUCT_STORAGE)) phase_locked = true;
		}
		// Past phase 10 -> let the maintenance rules below run normally.
		HouseClass const * enemy = NULL;
		if (Enemy != HOUSE_NONE) {
			enemy = HouseClass::As_Pointer(Enemy);
		}

		level = Control.TechLevel;

		/*
		**	Power scaling — was MEDIUM regardless of severity, which let
		**	tank/defense priorities beat it. Now urgency scales with how
		**	close we are to brownout so 5 Teslas don't sit unpowered:
		**	  Power < Drain                  -> CRITICAL (brownout NOW)
		**	  Power < Drain + 50             -> HIGH     (about to brownout)
		**	  Power < Drain + PowerSurplus   -> MEDIUM   (below buffer)
		*/
		UrgencyType power_urg = URGENCY_MEDIUM;
		if (Power < Drain)              power_urg = URGENCY_CRITICAL;
		else if (Power < Drain + 50)    power_urg = URGENCY_HIGH;

		b = &BuildingTypeClass::As_Reference(STRUCT_ADVANCED_POWER);
		if (Can_Build(b, ActLike) && Power <= Drain+Rule.PowerSurplus && b->Cost_Of() < money) {
			choiceptr = BuildChoice.Alloc();
			if (choiceptr != NULL) {
				*choiceptr = BuildChoiceClass(power_urg, b->Type);
			}
		} else {
			b = &BuildingTypeClass::As_Reference(STRUCT_POWER);
			if (Can_Build(b, ActLike) && Power <= Drain+Rule.PowerSurplus && b->Cost_Of() < money) {
				choiceptr = BuildChoice.Alloc();
				if (choiceptr != NULL) {
					*choiceptr = BuildChoiceClass(power_urg, b->Type);
				}
			}
		}

		/*
		**	Build a refinery if there isn't one already available.
		*/
		unsigned int current = BQuantity[STRUCT_REFINERY];
		if (!IsTiberiumShort && current < Round_Up(Rule.RefineryRatio*fixed(CurBuildings)) && current < (unsigned)Rule.RefineryLimit) {
			b = &BuildingTypeClass::As_Reference(STRUCT_REFINERY);
			if (Can_Build(b, ActLike) && (money > b->Cost_Of() || hasincome)) {
				choiceptr = BuildChoice.Alloc();
				if (choiceptr != NULL) {
					*choiceptr = BuildChoiceClass(BQuantity[STRUCT_REFINERY] == 0 ? URGENCY_HIGH : URGENCY_MEDIUM, b->Type);
				}
			}
		}

		/*
		**	Always make sure there is a barracks available, but only if there
		**	will be sufficient money to train troopers.
		*/
		current = BQuantity[STRUCT_BARRACKS] + BQuantity[STRUCT_TENT];
		if (current < Round_Up(Rule.BarracksRatio*fixed(CurBuildings)) && current < (unsigned)Rule.BarracksLimit && (money > 300 || hasincome)) {
			b = &BuildingTypeClass::As_Reference(STRUCT_BARRACKS);
			if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome)) {
				choiceptr = BuildChoice.Alloc();
				if (choiceptr != NULL) {
					*choiceptr = BuildChoiceClass(current > 0 ? URGENCY_LOW : URGENCY_MEDIUM, b->Type);
				}
			} else {
				b = &BuildingTypeClass::As_Reference(STRUCT_TENT);
				if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome)) {
					choiceptr = BuildChoice.Alloc();
					if (choiceptr != NULL) {
						*choiceptr = BuildChoiceClass(current > 0 ? URGENCY_LOW : URGENCY_MEDIUM, b->Type);
					}
				}
			}
		}

		/*
		**	Try to build one dog house.
		*/
		current = BQuantity[STRUCT_KENNEL];
		if (current < 1 && (money > 300 || hasincome)) {
			b = &BuildingTypeClass::As_Reference(STRUCT_KENNEL);
			if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome)) {
				choiceptr = BuildChoice.Alloc();
				if (choiceptr != NULL) {
					*choiceptr = BuildChoiceClass(URGENCY_MEDIUM, b->Type);
				}
			}
		}

		/*
		**	Gap generator build disabled -- player needs visibility for
		**	debugging AI behavior.
		*/

		/*
		**	Build silos for ore overflow capacity. Force 3 silos once we
		**	have a refinery so harvesters never lose loads to overflow.
		*/
		// Old silo maintenance block disabled; silos are now chained
		// 1:1 with refineries via the phase prioritizer above.

		/*
		**	Build a radar dome proactively as soon as we can (not gated on
		**	any detected air threat). Radar is a prerequisite for tech
		**	center / advanced units, so getting it early accelerates tech.
		*/
		if (BQuantity[STRUCT_RADAR] == 0) {
			b = &BuildingTypeClass::As_Reference(STRUCT_RADAR);
			if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome)) {
				choiceptr = BuildChoice.Alloc();
				if (choiceptr != NULL) {
					*choiceptr = BuildChoiceClass(URGENCY_HIGH, b->Type);
				}
			}
		}

		/*
		**	A source of combat vehicles is always needed, but only if there will
		**	be sufficient money to build vehicles.
		*/
		current = BQuantity[STRUCT_WEAP];
		if (current < Round_Up(Rule.WarRatio*fixed(CurBuildings)) && current < (unsigned)Rule.WarLimit && (money > 2000 || hasincome)) {
			b = &BuildingTypeClass::As_Reference(STRUCT_WEAP);
			if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome)) {
				choiceptr = BuildChoice.Alloc();
				if (choiceptr != NULL) {
					*choiceptr = BuildChoiceClass(current > 0 ? URGENCY_LOW : URGENCY_MEDIUM, b->Type);
				}
			}
		}

		/*
		**	Always build up some base defense.
		*/
		current = BQuantity[STRUCT_PILLBOX] + BQuantity[STRUCT_CAMOPILLBOX] + BQuantity[STRUCT_TURRET] + BQuantity[STRUCT_FLAME_TURRET];
		{
			unsigned int defense_target = Round_Up(Rule.DefenseRatio*fixed(CurBuildings));
			if (current < defense_target && current < (unsigned)Rule.DefenseLimit) {
				UrgencyType def_urg = (current * 2 < defense_target) ? URGENCY_HIGH : URGENCY_MEDIUM;

				// Composition rule: keep heavy defenses (turret + tesla)
				// at TWICE the count of light defenses (pillbox/camo +
				// flame). If we're below the 2:1 ratio, build heavy;
				// otherwise build light.
				int heavy = BQuantity[STRUCT_TURRET] + BQuantity[STRUCT_TESLA];
				int light = BQuantity[STRUCT_PILLBOX] + BQuantity[STRUCT_CAMOPILLBOX] + BQuantity[STRUCT_FLAME_TURRET];
				bool need_heavy = (heavy < light * 2 + 1);

				StructType picks[3];
				int npicks = 0;
				if (need_heavy) {
					picks[npicks++] = STRUCT_TURRET;        // Allied heavy
				} else {
					picks[npicks++] = STRUCT_PILLBOX;       // Allied light
					picks[npicks++] = STRUCT_FLAME_TURRET;  // Soviet light
				}
				for (int p = 0; p < npicks; p++) {
					b = &BuildingTypeClass::As_Reference(picks[p]);
					if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome)) {
						choiceptr = BuildChoice.Alloc();
						if (choiceptr != NULL) {
							*choiceptr = BuildChoiceClass(def_urg, b->Type);
						}
						break;
					}
				}
			}
		}

		/*
		**	Build some air defense.
		*/
		current = BQuantity[STRUCT_SAM] + BQuantity[STRUCT_AAGUN];
		if (current < Round_Up(Rule.AARatio*fixed(CurBuildings)) && current < (unsigned)Rule.AALimit) {

			/*
			**	Building air defense only makes sense if the opponent has aircraft
			**	of some kind.
			*/
			bool airthreat = false;
			int threat_quantity = 0;
			if (enemy != NULL && enemy->AScan != 0) {
				airthreat = true;
				threat_quantity = enemy->CurAircraft;
			}
			if (!airthreat) {
				for (HousesType house = HOUSE_FIRST; house < HOUSE_COUNT; house++) {
					HouseClass * h = HouseClass::As_Pointer(house);
					if (h != NULL && !Is_Ally(house) && h->AScan != 0) {
						airthreat = true;
						break;
					}
				}
			}

			if (airthreat) {

				if (BQuantity[STRUCT_RADAR] == 0) {
					b = &BuildingTypeClass::As_Reference(STRUCT_RADAR);
					if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome)) {
						choiceptr = BuildChoice.Alloc();
						if (choiceptr != NULL) {
							*choiceptr = BuildChoiceClass(URGENCY_HIGH, b->Type);
						}
					}
				}

				b = &BuildingTypeClass::As_Reference(STRUCT_SAM);
				if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome)) {
					choiceptr = BuildChoice.Alloc();
					if (choiceptr != NULL) {
						*choiceptr = BuildChoiceClass((current < (unsigned)threat_quantity) ? URGENCY_HIGH : URGENCY_MEDIUM, b->Type);
					}
				} else {
					b = &BuildingTypeClass::As_Reference(STRUCT_AAGUN);
					if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome)) {
						choiceptr = BuildChoice.Alloc();
						if (choiceptr != NULL) {
							*choiceptr = BuildChoiceClass((current < (unsigned)threat_quantity) ? URGENCY_HIGH : URGENCY_MEDIUM, b->Type);
						}
					}
				}
			}
		}

		/*
		**	Advanced base defense would be good.
		*/
		{
			unsigned int tesla_current = BQuantity[STRUCT_TESLA];
			unsigned int tesla_target  = Round_Up(Rule.TeslaRatio*fixed(CurBuildings));
			if (tesla_current < tesla_target && tesla_current < (unsigned)Rule.TeslaLimit) {
				b = &BuildingTypeClass::As_Reference(STRUCT_TESLA);
				// Loosened power gate: Tesla queues even when power is
				// near full (>= 80%) instead of strictly full. The phased
				// prioritizer handles power-plant builds in parallel so
				// we'll be back to 100% by the time the Tesla finishes.
				if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome) && Power_Fraction() >= fixed(8, 10)) {
					choiceptr = BuildChoice.Alloc();
					if (choiceptr != NULL) {
						UrgencyType tesla_urg = (tesla_current == 0) ? URGENCY_HIGH : URGENCY_MEDIUM;
						*choiceptr = BuildChoiceClass(tesla_urg, b->Type);
					}
				}
			}
		}

		/*
		**	Build a tech center as soon as possible. HIGH urgency so it
		**	beats the routine infrastructure choices at MEDIUM.
		*/
		current = BQuantity[STRUCT_ADVANCED_TECH] + BQuantity[STRUCT_SOVIET_TECH];
		if (current < 1) {
			b = &BuildingTypeClass::As_Reference(STRUCT_ADVANCED_TECH);
			if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome) && Power_Fraction() >= 1) {
				choiceptr = BuildChoice.Alloc();
				if (choiceptr != NULL) {
					*choiceptr = BuildChoiceClass(URGENCY_HIGH, b->Type);
				}
			} else {
				b = &BuildingTypeClass::As_Reference(STRUCT_SOVIET_TECH);
				if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome) && Power_Fraction() >= 1) {
					choiceptr = BuildChoice.Alloc();
					if (choiceptr != NULL) {
						*choiceptr = BuildChoiceClass(URGENCY_HIGH, b->Type);
					}
				}
			}
		}

		/*
		**	Build superweapons once we have the prerequisites and spare cash.
		**	Default AI never built these; they now get added to the build-choice
		**	pool with MEDIUM urgency so they compete with other mid-game
		**	priorities.  Targeting of nukes/chrono/iron already works via
		**	Special_Weapon_AI once the structure exists.
		*/
		// Once we have a tech center, superweapons are HIGH priority so
		// they actually get built. Queue one at a time (most strategic
		// first) so we don't flood BuildChoice with all three.
		if (BQuantity[STRUCT_ADVANCED_TECH] > 0 || BQuantity[STRUCT_SOVIET_TECH] > 0) {
			StructType sw_target = STRUCT_NONE;
			if (BQuantity[STRUCT_MSLO] < 1)                     sw_target = STRUCT_MSLO;
			else if (BQuantity[STRUCT_IRON_CURTAIN] < 1)        sw_target = STRUCT_IRON_CURTAIN;
			else if (BQuantity[STRUCT_CHRONOSPHERE] < 1)        sw_target = STRUCT_CHRONOSPHERE;

			if (sw_target != STRUCT_NONE) {
				b = &BuildingTypeClass::As_Reference(sw_target);
				if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome) && Power_Fraction() >= 1) {
					choiceptr = BuildChoice.Alloc();
					if (choiceptr != NULL) {
						*choiceptr = BuildChoiceClass(URGENCY_HIGH, b->Type);
					}
				}
			}
		}

		/*
		**	A helipad would be good.
		*/
		current = BQuantity[STRUCT_HELIPAD];
		if (current < Round_Up(Rule.HelipadRatio*fixed(CurBuildings)) && current < (unsigned)Rule.HelipadLimit) {
			b = &BuildingTypeClass::As_Reference(STRUCT_HELIPAD);
			if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome)) {
				choiceptr = BuildChoice.Alloc();
				if (choiceptr != NULL) {
					int threat_quantity = 0;
					if (enemy != NULL) {
						threat_quantity = enemy->CurAircraft;
					}

					*choiceptr = BuildChoiceClass((CurAircraft < (unsigned)threat_quantity) ? URGENCY_HIGH : URGENCY_MEDIUM, b->Type);
				}
			}
		}

		/*
		**	An airstrip would be good.
		*/
		current = BQuantity[STRUCT_AIRSTRIP];
		if (current < Round_Up(Rule.AirstripRatio*fixed(CurBuildings)) && current < (unsigned)Rule.AirstripLimit) {
			b = &BuildingTypeClass::As_Reference(STRUCT_AIRSTRIP);
			if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome)) {
				choiceptr = BuildChoice.Alloc();
				if (choiceptr != NULL) {
					int threat_quantity = 0;
					if (enemy != NULL) {
						threat_quantity = enemy->CurAircraft;
					}

					*choiceptr = BuildChoiceClass((CurAircraft < (unsigned)threat_quantity) ? URGENCY_HIGH : URGENCY_MEDIUM, b->Type);
				}
			}
		}

		/*
		**	Build a service depot so we can repair and also produce MCVs.
		*/
		current = BQuantity[STRUCT_REPAIR];
		if (current == 0) {
			b = &BuildingTypeClass::As_Reference(STRUCT_REPAIR);
			if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome)) {
				choiceptr = BuildChoice.Alloc();
				if (choiceptr) {
					*choiceptr = BuildChoiceClass(URGENCY_MEDIUM, b->Type);
				}
			}
		}

		/*
		**	Naval production (AI-Boost2 #9/#10). If the AI is in a naval
		**	strategy mode or has detected enemy naval presence, queue up a
		**	Sub Pen or Ship Yard. Priority scales with strategy aggression.
		*/
		{
			bool want_naval = AIDetectedNavalWar ||
			                  AIBoostStrategyMode == AI_STRATEGY_NAVAL_MIX ||
			                  AIBoostStrategyMode == AI_STRATEGY_NAVAL_RUSH;
			UrgencyType naval_urgency = URGENCY_NONE;
			if (AIBoostStrategyMode == AI_STRATEGY_NAVAL_RUSH) naval_urgency = URGENCY_HIGH;
			else if (AIBoostStrategyMode == AI_STRATEGY_NAVAL_MIX) naval_urgency = URGENCY_MEDIUM;
			else if (AIDetectedNavalWar) naval_urgency = URGENCY_MEDIUM;

			if (want_naval && naval_urgency != URGENCY_NONE &&
			    BQuantity[STRUCT_SUB_PEN] == 0 && BQuantity[STRUCT_SHIP_YARD] == 0) {
				StructType want = (ActLike == HOUSE_USSR || ActLike == HOUSE_UKRAINE)
				                     ? STRUCT_SUB_PEN : STRUCT_SHIP_YARD;
				b = &BuildingTypeClass::As_Reference(want);
				if (Can_Build(b, ActLike) && (b->Cost_Of() < money || hasincome)) {
					choiceptr = BuildChoice.Alloc();
					if (choiceptr) *choiceptr = BuildChoiceClass(naval_urgency, want);
				}
			}
		}

		/*
		**	Pick the choice that is the most urgent.
		*/
		UrgencyType best = URGENCY_NONE;
		int bestindex;
		for (int index = 0; index < BuildChoice.Count(); index++) {
			if (BuildChoice.Ptr(index)->Urgency > best) {
				bestindex = index;
				best = BuildChoice.Ptr(index)->Urgency;
			}
		}
		if (best != URGENCY_NONE) {
			BuildStructure = BuildChoice.Ptr(bestindex)->Structure;
		}

		// LLM no longer drives building selection — the in-game AI's
		// urgency ladder handles base economy, power, and defenses
		// reliably. Splitting responsibility here let the model keep
		// suggesting weird tech/superweapons while ignoring core needs.
		// The LLM still owns offensive unit selection + attack timing +
		// target choice; see AI_Unit and AI_Attack below.
	}

	return(TICKS_PER_SECOND);
}


/***********************************************************************************************
 * HouseClass::AI_Unit -- Determines what unit to build next.                                  *
 *                                                                                             *
 *    This routine handles the general case of determining what units to build next.           *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of games frames to delay before calling this routine again.*
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int HouseClass::AI_Unit(void)
{
	assert(Houses.ID(this) == ID);

	// Primary-factory rotation MUST run on every call, BEFORE any early
	// return — otherwise rotation only advances when BuildUnit clears
	// (i.e. once per build complete), so only WF#1 is ever primary and
	// production is serial. Moving rotation above the BuildUnit check
	// lets every WF take a turn even while a tank is in flight elsewhere.
	if (!IsHuman) {
		AICurrentNrOfWEAPs = (int)BQuantity[STRUCT_WEAP];
		AICurrentSelectedWeap++;
		if (AICurrentSelectedWeap > AICurrentNrOfWEAPs || AICurrentSelectedWeap < 1) {
			AICurrentSelectedWeap = 1;
		}
	}

	if (BuildUnit != UNIT_NONE) return(TICKS_PER_SECOND);
	if (CurUnits >= Control.MaxUnit) return(TICKS_PER_SECOND);

	/*
	**	A computer controlled house will try to build a replacement
	**	harvester if possible. LLM ABB / SIEGE_PREP preempt harvester
	**	force-build when the economy has enough harvesters per refinery
	**	(>=1 each) — without this, harvester replacement runs every
	**	AI_Unit tick on a 2-WF base and the LLM tank override never
	**	gets to run. Critical-recovery harvester rebuild (no harvesters
	**	at all) still fires unconditionally below.
	*/
	{
		// Default harvester target = one per refinery (matches what
		// refineries spawn). Once we have 2+ war factories, target +2
		// extra so the economy can fund the upcoming tank + defense
		// production push.
		int harvester_target = (int)BQuantity[STRUCT_REFINERY];
		if (BQuantity[STRUCT_WEAP] >= 2) {
			harvester_target += 2;
		}
		bool llm_wants_tanks = false;
		if (!IsHuman) {
			LLMAdvice adv = LLMAdvisor_Snapshot_Advice(this->ID);
			bool fresh = (adv.ReceivedTickMs != 0 &&
				(GetTickCount() - adv.ReceivedTickMs) < 45000);
			if (fresh && (adv.Strategy == AISTRAT_ABB ||
			              adv.Strategy == AISTRAT_SIEGE_PREP ||
			              adv.Strategy == AISTRAT_PUSH_BUILDING ||
			              adv.Strategy == AISTRAT_PUSH_UNIT)) {
				llm_wants_tanks = true;
			}
		}
		bool harvester_critical =
			(int)UQuantity[UNIT_HARVESTER] < (int)BQuantity[STRUCT_REFINERY];
		if (IQ >= Rule.IQHarvester && !IsTiberiumShort && !IsHuman &&
		    harvester_target > (int)UQuantity[UNIT_HARVESTER] &&
		    (harvester_critical || !llm_wants_tanks)) {
			if (UnitTypeClass::As_Reference(UNIT_HARVESTER).Level <= (unsigned)Control.TechLevel) {
				BuildUnit = UNIT_HARVESTER;
				return(TICKS_PER_SECOND);
			}
		}
	}

	/*
	**	Replacement MCV: only build one if we have ZERO Construction Yards
	**	(we lost ours and need to redeploy). If a CY exists, an MCV is
	**	wasted spend.
	*/
	if (!IsHuman && BQuantity[STRUCT_CONST] == 0 && BQuantity[STRUCT_WEAP] > 0 &&
	    UQuantity[UNIT_MCV] == 0 && Available_Money() > 2500) {
		if (Can_Build(&UnitTypeClass::As_Reference(UNIT_MCV), Class->House) &&
		    UnitTypeClass::As_Reference(UNIT_MCV).Level <= (unsigned)Control.TechLevel) {
			BuildUnit = UNIT_MCV;
			return(TICKS_PER_SECOND);
		}
	}

	if (Session.Type == GAME_NORMAL) {

		int counter[UNIT_COUNT];
		memset(counter, 0x00, sizeof(counter));

		/*
		**	Build a list of the maximum of each type we wish to produce. This will be
		**	twice the number required to fill all teams.
		*/
		int index;
		for (index = 0; index < Teams.Count(); index++) {
			TeamClass * tptr = Teams.Ptr(index);
			if (tptr != NULL) {
				TeamTypeClass const * team = tptr->Class;
				if (((team->IsReinforcable && !tptr->IsFullStrength) || (!tptr->IsForcedActive && !tptr->IsHasBeen && !tptr->JustAltered)) && team->House == Class->House) {
					for (int subindex = 0; subindex < team->ClassCount; subindex++) {
						TechnoTypeClass const * memtype = team->Members[subindex].Class;
						if (memtype->What_Am_I() == RTTI_UNITTYPE) {
							counter[((UnitTypeClass const *)memtype)->Type] = 1;
						}
					}
				}
			}
		}

		/*
		**	Team types that are flagged as prebuilt, will always try to produce enough
		**	to fill one team of this type regardless of whether there is a team active
		**	of that type.
		*/
		for (index = 0; index < TeamTypes.Count(); index++) {
			TeamTypeClass const * team = TeamTypes.Ptr(index);
			if (team != NULL && team->House == Class->House && team->IsPrebuilt && (!team->IsAutocreate || IsAlerted)) {
				for (int subindex = 0; subindex < team->ClassCount; subindex++) {
					TechnoTypeClass const * memtype = team->Members[subindex].Class;

					if (memtype->What_Am_I() == RTTI_UNITTYPE) {
						int subtype = ((UnitTypeClass const *)memtype)->Type;
						counter[subtype] = max(counter[subtype], team->Members[subindex].Quantity);
					}
				}
			}
		}

		/*
		**	Reduce the theoretical maximum by the actual number of objects currently
		**	in play.
		*/
		for (int uindex = 0; uindex < Units.Count(); uindex++) {
			UnitClass * unit = Units.Ptr(uindex);
			if (unit != NULL && unit->Is_Recruitable(this) && counter[unit->Class->Type] > 0) {
				counter[unit->Class->Type]--;
			}
		}

		/*
		**	Pick to build the most needed object but don't consider those objects that
		**	can't be built because of scenario restrictions or insufficient cash.
		*/
		int bestval = -1;
		int bestcount = 0;
		UnitType bestlist[UNIT_COUNT];
		for (UnitType utype = UNIT_FIRST; utype < UNIT_COUNT; utype++) {
			if (counter[utype] > 0 && Can_Build(&UnitTypeClass::As_Reference(utype), Class->House) && UnitTypeClass::As_Reference(utype).Cost_Of() <= Available_Money()) {
				if (bestval == -1 || bestval < counter[utype]) {
					bestval = counter[utype];
					bestcount = 0;
				}
				bestlist[bestcount++] = utype;
			}
		}

		/*
		**	The unit type to build is now known. Fetch a pointer to the techno type class.
		*/
		if (bestcount) {
			BuildUnit = bestlist[Random_Pick(0, bestcount-1)];
		}
	}

	if (IsBaseBuilding) {

		// Gather buildable armed non-harvester units with their Cost_Of()
		// values. Highest cost is used as a proxy for "strongest".
		struct ArmedEntry { UnitType type; int cost; };
		ArmedEntry armed[UNIT_COUNT];
		int armed_count = 0;
		UnitType unarmed[UNIT_COUNT];
		int unarmed_count = 0;

		for (UnitType index = UNIT_FIRST; index < UNIT_COUNT; index++) {
			UnitTypeClass const * utype = &UnitTypeClass::As_Reference(index);
			if (!Can_Build(utype, ActLike)) continue;
			if (index == UNIT_HARVESTER) continue;
			// Ban special-use units the AI can't operate meaningfully.
			if (index == UNIT_MAD) continue;        // Timequake tank
			if (index == UNIT_MINELAYER) continue;  // Minelayer (no AI mine logic)
#ifdef FIXIT_CSII
			if (index == UNIT_DEMOTRUCK) continue;  // fragile + slow + AI can't escort properly
#endif
			if (utype->PrimaryWeapon != NULL) {
				armed[armed_count].type = index;
				int eff_cost = utype->Cost_Of();
				// Effective-cost penalty for niche / fragile units so the
				// "most expensive armed" picker doesn't default to them.
				// CHRONO_TANK ($2400 base) is fragile and Allied has no
				// mammoth — without this the picker would pick chrono and
				// the AI would field a few weak teleporters instead of a
				// horde of medium tanks. Push effective cost below medium.
#ifdef FIXIT_CSII
				if (index == UNIT_CHRONOTANK) eff_cost = 700;  // < MTANK2 $800
				if (index == UNIT_TESLATANK)  eff_cost = (eff_cost * 8) / 10; // slight demote, still ok
#endif
				armed[armed_count].cost = eff_cost;
				armed_count++;
			} else {
				unarmed[unarmed_count++] = index;
			}
		}

		// Sort armed list by cost DESCENDING (simple insertion sort).
		for (int i = 1; i < armed_count; i++) {
			ArmedEntry key = armed[i];
			int j = i - 1;
			while (j >= 0 && armed[j].cost < key.cost) {
				armed[j+1] = armed[j];
				j--;
			}
			armed[j+1] = key;
		}

		// FACTION BUILD WHEEL — rotate through a weighted mix of unit
		// types so the AI fields combined arms instead of mass-anything.
		// Mammoth/Tesla are powerful but each can only target ONE thing,
		// so a swarm of mediums + a mammoth + V2 support is way stronger
		// than 5 mammoths in a clump. Each AI_Unit call advances the
		// wheel; first buildable+affordable hit wins; falls back to
		// armed[0] if nothing in the wheel works.
		struct WheelEntry { UnitType type; int weight; };
		bool is_soviet = (Class->House == HOUSE_USSR ||
		                  Class->House == HOUSE_UKRAINE);
		// Wheel skewed harder toward heavy armor — APC dropped, tank
		// weights bumped. With AI build speed doubled and rotation
		// parallelizing, this wheel produces ~10 tanks/min for a 4-WF
		// AI vs ~4-5/min before. Combined arms still preserved via
		// V2/ARTY siege weight.
		static WheelEntry const SOVIET_WHEEL[] = {
			{ UNIT_HTANK,        4 },  // Mammoth (anchor, +1)
#ifdef FIXIT_CSII
			{ UNIT_TESLATANK,    3 },  // Tesla Tank (+1)
#endif
			{ UNIT_V2_LAUNCHER,  2 },  // V2 (siege)
			{ UNIT_MTANK,        4 },  // Heavy (workhorse, +1)
		};
		static WheelEntry const ALLIED_WHEEL[] = {
			{ UNIT_MTANK2,       6 },  // Medium (workhorse, mass +2)
#ifdef FIXIT_CSII
			{ UNIT_CHRONOTANK,   1 },  // Chrono (niche)
#endif
			{ UNIT_ARTY,         2 },  // Artillery (siege)
			{ UNIT_LTANK,        2 },  // Light (cheap fast, +1)
		};
		WheelEntry const * wheel = is_soviet ? SOVIET_WHEEL : ALLIED_WHEEL;
		int wheel_count = is_soviet
			? (int)(sizeof(SOVIET_WHEEL) / sizeof(SOVIET_WHEEL[0]))
			: (int)(sizeof(ALLIED_WHEEL) / sizeof(ALLIED_WHEEL[0]));

		// Flatten weighted wheel into a slot table (max 24 slots).
		UnitType slots[24];
		int slot_count = 0;
		for (int w = 0; w < wheel_count && slot_count < 24; w++) {
			for (int n = 0; n < wheel[w].weight && slot_count < 24; n++) {
				slots[slot_count++] = wheel[w].type;
			}
		}

		// Walk the wheel from current step. First buildable+affordable wins.
		BuildUnit = UNIT_NONE;
		if (slot_count > 0) {
			for (int s = 0; s < slot_count; s++) {
				UnitType pick = slots[(AIUnitWheelStep + s) % slot_count];
				UnitTypeClass const * pt = &UnitTypeClass::As_Reference(pick);
				if (Can_Build(pt, ActLike) && pt->Cost_Of() <= Available_Money()) {
					BuildUnit = pick;
					AIUnitWheelStep = (AIUnitWheelStep + s + 1) % slot_count;
					break;
				}
			}
		}
		// If nothing in the wheel was buildable, fall back to top armed
		// (early game before tech, or off-faction wheel mismatch).
		if (BuildUnit == UNIT_NONE) {
			if (armed_count > 0) BuildUnit = armed[0].type;
			else if (unarmed_count > 0) BuildUnit = unarmed[0];
		}

		// LLM advisor override: take the strategy's pick if buildable +
		// affordable. SIEGE_PREP specifically tries V2_LAUNCHER (Soviet)
		// then ARTILLERY (Allied) so the strategy works for both factions
		// without the parser needing to know the faction.
		{
			LLMAdvice advice = LLMAdvisor_Snapshot_Advice(this->ID);
			if (advice.CancelUnit) {
				Abandon_Production(RTTI_UNITTYPE);
				BuildUnit = UNIT_NONE;
			}
			UnitType picks[8];
			int npicks = 0;
			if (advice.Strategy == AISTRAT_SIEGE_PREP) {
				picks[npicks++] = UNIT_V2_LAUNCHER;
				picks[npicks++] = UNIT_ARTY;
			} else if (advice.Strategy == AISTRAT_ABB) {
				// ABB now means "trust the engine wheel's mixed pick".
				// Was previously a single-pick chain (always Mammoth)
				// which produced clumps of identical units. The wheel
				// already gave us combined arms — leave BuildUnit alone.
				// (Empty picks array → no override below.)
			} else if (advice.BuildNext != UNIT_NONE) {
				picks[npicks++] = advice.BuildNext;
			}
			for (int p = 0; p < npicks; p++) {
				UnitTypeClass const * sug = &UnitTypeClass::As_Reference(picks[p]);
				if (Can_Build(sug, ActLike) && sug->Cost_Of() <= Available_Money()) {
					BuildUnit = picks[p];
					break;
				}
			}
		}
	}

	return(TICKS_PER_SECOND);
}


int HouseClass::AI_Vessel(void)
{
	assert(Houses.ID(this) == ID);

	// Rotation must run before early-return (see AI_Unit fix above).
	if (!IsHuman) {
		AICurrentNrOfSubPens = (int)BQuantity[STRUCT_SUB_PEN];
		AICurrentNrOfShipYards = (int)BQuantity[STRUCT_SHIP_YARD];
		AICurrentSelectedSubPen++;
		if (AICurrentSelectedSubPen > AICurrentNrOfSubPens || AICurrentSelectedSubPen < 1) {
			AICurrentSelectedSubPen = 1;
		}
		AICurrentSelectedShipYard++;
		if (AICurrentSelectedShipYard > AICurrentNrOfShipYards || AICurrentSelectedShipYard < 1) {
			AICurrentSelectedShipYard = 1;
		}
	}

	if (BuildVessel != VESSEL_NONE) return(TICKS_PER_SECOND);
	if (CurVessels >= Control.MaxVessel) return(TICKS_PER_SECOND);

	if (Session.Type == GAME_NORMAL) {

		int counter[VESSEL_COUNT];
		if (Session.Type == GAME_NORMAL) {
			memset(counter, 0x00, sizeof(counter));
		} else {
			for (VesselType index = VESSEL_FIRST; index < VESSEL_COUNT; index++) {
				if (Can_Build(&VesselTypeClass::As_Reference(index), Class->House) && VesselTypeClass::As_Reference(index).Level <= (unsigned)Control.TechLevel) {
					counter[index] = 16;
				} else {
					counter[index] = 0;
				}
			}
		}

		/*
		**	Build a list of the maximum of each type we wish to produce. This will be
		**	twice the number required to fill all teams.
		*/
		int index;
		for (index = 0; index < Teams.Count(); index++) {
			TeamClass * tptr = Teams.Ptr(index);
			if (tptr) {
				TeamTypeClass const * team = tptr->Class;

				if (((team->IsReinforcable && !tptr->IsFullStrength) || (!tptr->IsForcedActive && !tptr->IsHasBeen && !tptr->JustAltered)) && team->House == Class->House) {
					for (int subindex = 0; subindex < team->ClassCount; subindex++) {
						if (team->Members[subindex].Class->What_Am_I() == RTTI_VESSELTYPE) {
							counter[((VesselTypeClass const *)(team->Members[subindex].Class))->Type] = 1;
						}
					}
				}
			}
		}

		/*
		**	Team types that are flagged as prebuilt, will always try to produce enough
		**	to fill one team of this type regardless of whether there is a team active
		**	of that type.
		*/
		for (index = 0; index < TeamTypes.Count(); index++) {
			TeamTypeClass const * team = TeamTypes.Ptr(index);
			if (team) {
				if (team->House == Class->House && team->IsPrebuilt && (!team->IsAutocreate || IsAlerted)) {
					for (int subindex = 0; subindex < team->ClassCount; subindex++) {
						if (team->Members[subindex].Class->What_Am_I() == RTTI_VESSELTYPE) {
							int subtype = ((VesselTypeClass const *)(team->Members[subindex].Class))->Type;
							counter[subtype] = max(counter[subtype], team->Members[subindex].Quantity);
						}
					}
				}
			}
		}

		/*
		**	Reduce the theoretical maximum by the actual number of objects currently
		**	in play.
		*/
		for (int vindex = 0; vindex < Vessels.Count(); vindex++) {
			VesselClass * unit = Vessels.Ptr(vindex);
			if (unit != NULL && unit->Is_Recruitable(this) && counter[unit->Class->Type] > 0) {
				counter[unit->Class->Type]--;
			}
		}

		/*
		**	Pick to build the most needed object but don't consider those object that
		**	can't be built because of scenario restrictions or insufficient cash.
		*/
		int bestval = -1;
		int bestcount = 0;
		VesselType bestlist[VESSEL_COUNT];
		for (VesselType utype = VESSEL_FIRST; utype < VESSEL_COUNT; utype++) {
			if (counter[utype] > 0 && Can_Build(&VesselTypeClass::As_Reference(utype), Class->House) && VesselTypeClass::As_Reference(utype).Cost_Of() <= Available_Money()) {
				if (bestval == -1 || bestval < counter[utype]) {
					bestval = counter[utype];
					bestcount = 0;
				}
				bestlist[bestcount++] = utype;
			}
		}

		/*
		**	The unit type to build is now known. Fetch a pointer to the techno type class.
		*/
		if (bestcount) {
			BuildVessel = bestlist[Random_Pick(0, bestcount-1)];
		}
	}

	if (IsBaseBuilding) {
		BuildVessel = VESSEL_NONE;
	}

	return(TICKS_PER_SECOND);
}



/***********************************************************************************************
 * HouseClass::AI_Infantry -- Determines the infantry unit to build.                           *
 *                                                                                             *
 *    This routine handles the general case of determining what infantry unit to build         *
 *    next.                                                                                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of game frames to delay before being called again.         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int HouseClass::AI_Infantry(void)
{
	assert(Houses.ID(this) == ID);

	// Rotation must run before early-return (see AI_Unit fix above).
	if (!IsHuman) {
		AICurrentNrOfBarracks = (int)BQuantity[STRUCT_BARRACKS];
		AICurrentNrOfTents = (int)BQuantity[STRUCT_TENT];
		AICurrentSelectedBarrack++;
		if (AICurrentSelectedBarrack > AICurrentNrOfBarracks || AICurrentSelectedBarrack < 1) {
			AICurrentSelectedBarrack = 1;
		}
		AICurrentSelectedTent++;
		if (AICurrentSelectedTent > AICurrentNrOfTents || AICurrentSelectedTent < 1) {
			AICurrentSelectedTent = 1;
		}
	}

	if (BuildInfantry != INFANTRY_NONE) return(TICKS_PER_SECOND);
	if (CurInfantry >= Control.MaxInfantry) return(TICKS_PER_SECOND);

	if (Session.Type == GAME_NORMAL) {
		TechnoTypeClass const * techno = 0;
		int counter[INFANTRY_COUNT];
		memset(counter, 0x00, sizeof(counter));

		/*
		**	Build a list of the maximum of each type we wish to produce. This will be
		**	twice the number required to fill all teams.
		*/
		int index;
		for (index = 0; index < Teams.Count(); index++) {
			TeamClass * tptr = Teams.Ptr(index);
			if (tptr != NULL) {
				TeamTypeClass const * team = tptr->Class;

				if (((team->IsReinforcable && !tptr->IsFullStrength) || (!tptr->IsForcedActive && !tptr->IsHasBeen && !tptr->JustAltered)) && team->House == Class->House) {
					for (int subindex = 0; subindex < team->ClassCount; subindex++) {
						if (team->Members[subindex].Class->What_Am_I() == RTTI_INFANTRYTYPE) {
							counter[((InfantryTypeClass const *)(team->Members[subindex].Class))->Type] += team->Members[subindex].Quantity + (team->IsReinforcable ? 1 : 0);
						}
					}
				}
			}
		}

		/*
		**	Team types that are flagged as prebuilt, will always try to produce enough
		**	to fill one team of this type regardless of whether there is a team active
		**	of that type.
		*/
		for (index = 0; index < TeamTypes.Count(); index++) {
			TeamTypeClass const * team = TeamTypes.Ptr(index);
			if (team != NULL) {
				if (team->House == Class->House && team->IsPrebuilt && (!team->IsAutocreate || IsAlerted)) {
					for (int subindex = 0; subindex < team->ClassCount; subindex++) {
						if (team->Members[subindex].Class->What_Am_I() == RTTI_INFANTRYTYPE) {
							int subtype = ((InfantryTypeClass const *)(team->Members[subindex].Class))->Type;
//									counter[subtype] = 1;
							counter[subtype] = max(counter[subtype], team->Members[subindex].Quantity);
							counter[subtype] = min(counter[subtype], 5);
						}
					}
				}
			}
		}

		/*
		**	Reduce the theoretical maximum by the actual number of objects currently
		**	in play.
		*/
		for (int uindex = 0; uindex < Infantry.Count(); uindex++) {
			InfantryClass * infantry = Infantry.Ptr(uindex);
			if (infantry != NULL && infantry->Is_Recruitable(this) && counter[infantry->Class->Type] > 0) {
				counter[infantry->Class->Type]--;
			}
		}

		/*
		**	Pick to build the most needed object but don't consider those object that
		**	can't be built because of scenario restrictions or insufficient cash.
		*/
		int bestval = -1;
		int bestcount = 0;
		InfantryType bestlist[INFANTRY_COUNT];
		for (InfantryType utype = INFANTRY_FIRST; utype < INFANTRY_COUNT; utype++) {

			// Dogs were previously excluded via a bogus gate -- allow them.
			{
				if (counter[utype] > 0 && Can_Build(&InfantryTypeClass::As_Reference(utype), Class->House) && InfantryTypeClass::As_Reference(utype).Cost_Of() <= Available_Money()) {
					if (bestval == -1 || bestval < counter[utype]) {
						bestval = counter[utype];
						bestcount = 0;
					}
					bestlist[bestcount++] = utype;
				}
			}
		}

		/*
		**	The infantry type to build is now known. Fetch a pointer to the techno type class.
		*/
		if (bestcount) {
			int pick = Random_Pick(0, bestcount-1);
			BuildInfantry = bestlist[pick];
		}

	}

	if (IsBaseBuilding) {
		HouseClass const * enemy = NULL;
		if (Enemy != HOUSE_NONE) {
			enemy = HouseClass::As_Pointer(Enemy);
		}

		/*
		**	This structure is used to keep track of the list of infantry types that should be
		**	built. The infantry type and the value assigned to it is recorded.
		*/
		struct {
			InfantryType	Type;		// Infantry type.
			int				Value;	// Relative value assigned.
		} typetrack[INFANTRY_COUNT];
		int count = 0;
		int total = 0;

		// Scale the infantry-per-building cap down as tech matures. Early
		// game we want infantry-heavy forces; once the tech center (and
		// later superweapons) exists the AI should tilt its spend toward
		// vehicles for firepower and survivability.
		int inf_scale_pct = 100;
		if (BQuantity[STRUCT_ADVANCED_TECH] > 0 || BQuantity[STRUCT_SOVIET_TECH] > 0) {
			inf_scale_pct = 50;
		}
		if (BQuantity[STRUCT_MSLO] > 0 || BQuantity[STRUCT_CHRONOSPHERE] > 0 || BQuantity[STRUCT_IRON_CURTAIN] > 0) {
			inf_scale_pct = 30;
		}
		int inf_limit = (int)(CurBuildings * Rule.InfantryBaseMult);
		inf_limit = (inf_limit * inf_scale_pct) / 100;

		for (InfantryType index = INFANTRY_FIRST; index < INFANTRY_COUNT; index++) {
			if (Can_Build(&InfantryTypeClass::As_Reference(index), ActLike) && InfantryTypeClass::As_Reference(index).Level <= (unsigned)Control.TechLevel) {
				typetrack[count].Value = 0;
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98 This looks like a potential bug. It is prob. for save game format compatibility.
				int clipindex = index;
				if (clipindex >= INFANTRY_RA_COUNT) clipindex -= INFANTRY_RA_COUNT;
				if ((enemy != NULL && enemy->IQuantity[clipindex] > IQuantity[clipindex]) || Available_Money() > Rule.InfantryReserve || (int)CurInfantry < inf_limit) {
#else
				if ((enemy != NULL && enemy->IQuantity[index] > IQuantity[index]) || Available_Money() > Rule.InfantryReserve || (int)CurInfantry < inf_limit) {
#endif

					switch (index) {
						// Grunt infantry mostly zeroed — they get vaporized by
						// Tesla coils. EXCEPT rocket soldiers (E3): their
						// Dragon was buffed 1.5×, giving them real anti-armor
						// + anti-air punch. Keep a modest weight so the AI
						// fields a few of them to screen enemy tanks + heli.
						case INFANTRY_E1:  // rifleman
						case INFANTRY_E2:  // grenadier
						case INFANTRY_E4:  // flamer
							typetrack[count].Value = 0;
							break;
						case INFANTRY_E3: { // rocket soldier — buffed Dragon
							// Target ~1 rocket soldier per 2 vehicles (enemy
							// armor check) or 4 total infantry. Cap at 6 so
							// barracks output still has room for specialists.
							int rocket_target = 4;
							int armor_cnt = (int)CurUnits - (int)UQuantity[UNIT_HARVESTER];
							if (armor_cnt >= 4) rocket_target = armor_cnt / 2;
							if (rocket_target > 6) rocket_target = 6;
							if ((int)IQuantity[INFANTRY_E3] < rocket_target) {
								typetrack[count].Value = 3;
							}
							break;
						}

						case INFANTRY_RENOVATOR:
							if (CurInfantry > 5) {
								typetrack[count].Value = 1 - max(IQuantity[index], 0);
							}
							break;

						case INFANTRY_TANYA:
							typetrack[count].Value = 1 - max(IQuantity[index], 0);
							break;

						case INFANTRY_DOG:
							// Keep 2-3 dogs around if we've built kennel(s).
							if (BQuantity[STRUCT_KENNEL] > 0 && IQuantity[index] < 3) {
								typetrack[count].Value = 3;
							}
							break;

						case INFANTRY_MEDIC: {
							// Target ratio: ~1 medic per 15 combat infantry.
							// Hard cap at 3 medics regardless of army size —
							// infantry doesn't scale that high in this mod
							// (grunts are deprioritized) so more is waste.
							int combat_inf = (int)CurInfantry - (int)IQuantity[INFANTRY_MEDIC];
							int target_medics = combat_inf / 15;
							if (combat_inf >= 8 && target_medics < 1) target_medics = 1;
							if (target_medics > 3) target_medics = 3;
							if ((int)IQuantity[index] < target_medics) typetrack[count].Value = 1;
							break;
						}

#ifdef FIXIT_CSII
						case INFANTRY_MECHANIC: {
							// CRITICAL: IQuantity is sized [INFANTRY_RA_COUNT]
							// = INFANTRY_SHOCK. INFANTRY_MECHANIC sits past
							// that bound, so IQuantity[INFANTRY_MECHANIC]
							// reads garbage and previous "cap" checks were
							// no-ops — that's why the AI ended up with 5+
							// mechanics. Count by walking the Infantry list
							// directly for this house.
							int mech_count = 0;
							for (int ii = 0; ii < Infantry.Count(); ii++) {
								InfantryClass * inf = Infantry.Ptr(ii);
								if (inf == NULL || inf->IsInLimbo) continue;
								if ((HouseClass *)inf->House != this) continue;
								if (*inf == INFANTRY_MECHANIC) mech_count++;
							}
							int armor_count = (int)CurUnits - (int)UQuantity[UNIT_HARVESTER];
							int target_mechs = armor_count / 10;
							if (target_mechs > 3) target_mechs = 3;
							if (mech_count < target_mechs) typetrack[count].Value = 1;
							break;
						}
#endif

						case INFANTRY_THIEF:
							// Single thief to harass enemy economy (AI-Boost2).
							if ((int)IQuantity[INFANTRY_THIEF] < 1) {
								typetrack[count].Value = 1;
							}
							break;

						default:
							typetrack[count].Value = 0;
							break;
					}
				}

				if (typetrack[count].Value > 0) {
					typetrack[count].Type = index;
					total += typetrack[count].Value;
					count++;
				}
			}
		}

		/*
		**	If there is at least one choice, then pick it. The object picked
		**	is influenced by the weight (value) assigned to it. This is accomplished
		**	by picking a number between 0 and the total weight value. The appropriate
		**	infantry object that matches the number picked is then selected to be built.
		*/
		if (count > 0) {
			int pick = Random_Pick(0, total-1);
			for (int index = 0; index < count; index++) {
				if (pick < typetrack[index].Value) {
					BuildInfantry = typetrack[index].Type;
					break;
				}
				pick -= typetrack[index].Value;
			}
		}
	}
	return(TICKS_PER_SECOND);
}


/***********************************************************************************************
 * HouseClass::AI_Aircraft -- Determines what aircraft to build next.                          *
 *                                                                                             *
 *    This routine is used to determine the general case of what aircraft to build next.       *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of frame to delay before calling this routine again.       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int HouseClass::AI_Aircraft(void)
{
	assert(Houses.ID(this) == ID);

	if (!IsHuman && IQ >= Rule.IQAircraft) {
		if (BuildAircraft != AIRCRAFT_NONE) return(TICKS_PER_SECOND);
		if (CurAircraft >= Control.MaxAircraft) return(TICKS_PER_SECOND);

		if (Can_Build(&AircraftTypeClass::As_Reference(AIRCRAFT_LONGBOW), ActLike) &&
				 AircraftTypeClass::As_Reference(AIRCRAFT_LONGBOW).Level <= (unsigned)Control.TechLevel &&
				 BQuantity[STRUCT_HELIPAD] > AQuantity[AIRCRAFT_LONGBOW] + AQuantity[AIRCRAFT_HIND]) {
			BuildAircraft = AIRCRAFT_LONGBOW;
			return(TICKS_PER_SECOND);
		}

		if (Can_Build(&AircraftTypeClass::As_Reference(AIRCRAFT_HIND), ActLike) &&
				 AircraftTypeClass::As_Reference(AIRCRAFT_HIND).Level <= (unsigned)Control.TechLevel &&
				 BQuantity[STRUCT_HELIPAD] > AQuantity[AIRCRAFT_LONGBOW] + AQuantity[AIRCRAFT_HIND]) {
			BuildAircraft = AIRCRAFT_HIND;
			return(TICKS_PER_SECOND);
		}

		if (Can_Build(&AircraftTypeClass::As_Reference(AIRCRAFT_MIG), ActLike) &&
				 AircraftTypeClass::As_Reference(AIRCRAFT_MIG).Level <= (unsigned)Control.TechLevel &&
				 BQuantity[STRUCT_AIRSTRIP] > AQuantity[AIRCRAFT_MIG] + AQuantity[AIRCRAFT_YAK]) {
			BuildAircraft = AIRCRAFT_MIG;
			return(TICKS_PER_SECOND);
		}

		if (Can_Build(&AircraftTypeClass::As_Reference(AIRCRAFT_YAK), ActLike) &&
				 AircraftTypeClass::As_Reference(AIRCRAFT_YAK).Level <= (unsigned)Control.TechLevel &&
				 BQuantity[STRUCT_AIRSTRIP] > AQuantity[AIRCRAFT_MIG] + AQuantity[AIRCRAFT_YAK]) {
			BuildAircraft = AIRCRAFT_YAK;
			return(TICKS_PER_SECOND);
		}
	}

	return(TICKS_PER_SECOND);
}


/***********************************************************************************************
 * HouseClass::Production_Begun -- Records that production has begun.                          *
 *                                                                                             *
 *    This routine is used to inform the Expert System that production of the specified object *
 *    has begun. This allows the AI to proceed with picking another object to begin production *
 *    on.                                                                                      *
 *                                                                                             *
 * INPUT:   product  -- Pointer to the object that production has just begun on.               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Production_Begun(TechnoClass const * product)
{
	assert(Houses.ID(this) == ID);

	if (product != NULL) {
		switch (product->What_Am_I()) {
			case RTTI_UNIT:
				if (*((UnitClass*)product) == BuildUnit) {
					BuildUnit = UNIT_NONE;
				}
				break;

			case RTTI_VESSEL:
				if (*((VesselClass*)product) == BuildVessel) {
					BuildVessel = VESSEL_NONE;
				}
				break;

			case RTTI_INFANTRY:
				if (*((InfantryClass*)product) == BuildInfantry) {
					BuildInfantry = INFANTRY_NONE;
				}
				break;

			case RTTI_BUILDING:
				if (*((BuildingClass*)product) == BuildStructure) {
					BuildStructure = STRUCT_NONE;
				}
				break;

			case RTTI_AIRCRAFT:
				if (*((AircraftClass*)product) == BuildAircraft) {
					BuildAircraft = AIRCRAFT_NONE;
				}
				break;

			default:
				break;
		}
	}
}


/***********************************************************************************************
 * HouseClass::Tracking_Remove -- Remove object from house tracking system.                    *
 *                                                                                             *
 *    This routine informs the Expert System that the specified object is no longer part of    *
 *    this house's inventory. This occurs when the object is destroyed or captured.            *
 *                                                                                             *
 * INPUT:   techno   -- Pointer to the object to remove from the tracking systems of this      *
 *                      house.                                                                 *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Tracking_Remove(TechnoClass const * techno)
{
	assert(Houses.ID(this) == ID);

	int type;

	switch (techno->What_Am_I()) {
		case RTTI_BUILDING:
			CurBuildings--;
			BQuantity[((BuildingTypeClass const &)techno->Class_Of()).Type]--;
			break;

		case RTTI_AIRCRAFT:
			CurAircraft--;
			AQuantity[((AircraftTypeClass const &)techno->Class_Of()).Type]--;
			break;

		case RTTI_INFANTRY:
			CurInfantry--;
			if (!((InfantryClass *)techno)->IsTechnician) {
				type = ((InfantryTypeClass const &)techno->Class_Of()).Type;
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
				if (type >= INFANTRY_RA_COUNT) type -= INFANTRY_RA_COUNT;
#endif
				IQuantity[type]--;
			}
			if (((InfantryTypeClass const &)techno->Class_Of()).Type == INFANTRY_TANYA) {
				IsRecalcNeeded = true;   // sidebar may need to re-enable Tanya
			}
			break;

		case RTTI_UNIT: {
			CurUnits--;
			UnitType raw_unit = ((UnitTypeClass const &)techno->Class_Of()).Type;
			type = raw_unit;
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
			if (type >= UNIT_RA_COUNT) type -= UNIT_RA_COUNT;
#endif
			UQuantity[type]--;
#ifdef FIXIT_PHASETRANSPORT
			if (raw_unit == UNIT_PHASE) {
				IsRecalcNeeded = true;   // sidebar may need to re-enable Phase
			}
#endif
			break;
		}

		case RTTI_VESSEL:
			CurVessels--;
			type = ((VesselTypeClass const &)techno->Class_Of()).Type;
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
			if (type >= VESSEL_RA_COUNT) type -= VESSEL_RA_COUNT;
#endif
			VQuantity[type]--;
			break;

		default:
			break;
	}
}


/***********************************************************************************************
 * HouseClass::Tracking_Add -- Informs house of new inventory item.                            *
 *                                                                                             *
 *    This function is called when the specified object is now available as part of the house's*
 *    inventory. This occurs when the object is newly produced and also when it is captured    *
 *    by this house.                                                                           *
 *                                                                                             *
 * INPUT:   techno   -- Pointer to the object that is now part of the house inventory.         *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Tracking_Add(TechnoClass const * techno)
{
	assert(Houses.ID(this) == ID);

	StructType building;
	AircraftType aircraft;
	InfantryType infantry;
	UnitType unit;
	VesselType vessel;
	int quant;

	switch (techno->What_Am_I()) {
		case RTTI_BUILDING:
			CurBuildings++;
			building = ((BuildingTypeClass const &)techno->Class_Of()).Type;
			BQuantity[building]++;
			BScan |= (1L << building);
			if (Session.Type == GAME_INTERNET) {
				BuildingTotals->Increment_Unit_Total(techno->Class_Of().ID);
			}
			break;

		case RTTI_AIRCRAFT:
			CurAircraft++;
			aircraft = ((AircraftTypeClass const &)techno->Class_Of()).Type;
			AQuantity[aircraft]++;
			AScan |= (1L << aircraft);
			if (Session.Type == GAME_INTERNET) {
				AircraftTotals->Increment_Unit_Total(techno->Class_Of().ID);
			}
			break;

		case RTTI_INFANTRY:
			CurInfantry++;
			infantry = ((InfantryTypeClass const &)techno->Class_Of()).Type;
			if (!((InfantryClass *)techno)->IsTechnician) {
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
				quant = infantry;
				if (quant >= INFANTRY_RA_COUNT) quant -= INFANTRY_RA_COUNT;
				IQuantity[quant]++;
#else
				IQuantity[infantry]++;
#endif
				if (!((InfantryTypeClass const &)techno->Class_Of()).IsCivilian && Session.Type == GAME_INTERNET) {
					InfantryTotals->Increment_Unit_Total(techno->Class_Of().ID);
				}
				IScan |= (1L << infantry);
			}
			if (infantry == INFANTRY_TANYA) {
				IsRecalcNeeded = true;   // refresh sidebar to enforce 2-cap
			}
			break;

		case RTTI_UNIT:
			CurUnits++;
			unit = ((UnitTypeClass const &)techno->Class_Of()).Type;
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
			quant = unit;
			if (quant >= UNIT_RA_COUNT) quant -= UNIT_RA_COUNT;
			UQuantity[quant]++;
#else
			UQuantity[unit]++;
#endif
			UScan |= (1L << unit);
#ifdef FIXIT_PHASETRANSPORT
			// Phase Transport hits its 2-cap -> trigger sidebar refresh
			// so Can_Build is reconsulted and the icon greys out.
			if (unit == UNIT_PHASE) {
				IsRecalcNeeded = true;
			}
#endif
			if (Session.Type == GAME_INTERNET) {
				UnitTotals->Increment_Unit_Total(techno->Class_Of().ID);
			}
			break;

		case RTTI_VESSEL:
			CurVessels++;
			vessel = ((VesselTypeClass const &)techno->Class_Of()).Type;
#ifdef FIXIT_CSII	//	checked - ajw 9/28/98
			quant = vessel;
			if (quant >= VESSEL_RA_COUNT) quant -= VESSEL_RA_COUNT;
			VQuantity[quant]++;
#else
			VQuantity[vessel]++;
#endif
			VScan |= (1L << vessel);
			if (Session.Type == GAME_INTERNET) {
				VesselTotals->Increment_Unit_Total(techno->Class_Of().ID);
			}
			break;

		default:
			break;
	}
}


/***********************************************************************************************
 * HouseClass::Factory_Counter -- Fetches a pointer to the factory counter value.              *
 *                                                                                             *
 *    Use this routine to fetch a pointer to the variable that holds the number of factories   *
 *    that can produce the specified object type. This is a helper routine used when           *
 *    examining the number of factories as well as adjusting their number.                     *
 *                                                                                             *
 * INPUT:   rtti  -- The RTTI of the object that could be produced.                            *
 *                                                                                             *
 * OUTPUT:  Returns with the number of factories owned by this house that could produce the    *
 *          object of the type specified.                                                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/30/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
int * HouseClass::Factory_Counter(RTTIType rtti)
{
	switch (rtti) {
		case RTTI_UNITTYPE:
		case RTTI_UNIT:
			return(&UnitFactories);

		case RTTI_VESSELTYPE:
		case RTTI_VESSEL:
			return(&VesselFactories);

		case RTTI_AIRCRAFTTYPE:
		case RTTI_AIRCRAFT:
			return(&AircraftFactories);

		case RTTI_INFANTRYTYPE:
		case RTTI_INFANTRY:
			return(&InfantryFactories);

		case RTTI_BUILDINGTYPE:
		case RTTI_BUILDING:
			return(&BuildingFactories);

		default:
			break;
	}
	return(NULL);
}


/***********************************************************************************************
 * HouseClass::Active_Remove -- Remove this object from active duty for this house.            *
 *                                                                                             *
 *    This routine will recognize the specified object as having been removed from active      *
 *    duty.                                                                                    *
 *                                                                                             *
 * INPUT:   techno   -- Pointer to the object to remove from active duty.                      *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/16/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Active_Remove(TechnoClass const * techno)
{
	if (techno == NULL) return;

	if (techno->What_Am_I() == RTTI_BUILDING) {
		int * fptr = Factory_Counter(((BuildingClass *)techno)->Class->ToBuild);
		if (fptr != NULL) {
			*fptr = *fptr - 1;
		}
	}
}


/***********************************************************************************************
 * HouseClass::Active_Add -- Add an object to active duty for this house.                      *
 *                                                                                             *
 *    This routine will recognize the specified object as having entered active duty. Any      *
 *    abilities granted to the house by that object are now available.                         *
 *                                                                                             *
 * INPUT:   techno   -- Pointer to the object that is entering active duty.                    *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/16/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Active_Add(TechnoClass const * techno)
{
	if (techno == NULL) return;

	if (techno->What_Am_I() == RTTI_BUILDING) {
		int * fptr = Factory_Counter(((BuildingClass *)techno)->Class->ToBuild);
		if (fptr != NULL) {
			*fptr = *fptr + 1;
		}
	}
}


/***********************************************************************************************
 * HouseClass::Which_Zone -- Determines what zone a coordinate lies in.                        *
 *                                                                                             *
 *    This routine will determine what zone the specified coordinate lies in with respect to   *
 *    this house's base. A location that is too distant from the base, even though it might    *
 *    be a building, is not considered part of the base and returns ZONE_NONE.                 *
 *                                                                                             *
 * INPUT:   coord -- The coordinate to examine.                                                *
 *                                                                                             *
 * OUTPUT:  Returns with the base zone that the specified coordinate lies in.                  *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/02/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
ZoneType HouseClass::Which_Zone(COORDINATE coord) const
{
	assert(Houses.ID(this) == ID);

	if (coord == 0) return(ZONE_NONE);

	int distance = Distance(Center, coord);
	if (distance <= Radius) return(ZONE_CORE);
	if (distance > Radius*4) return(ZONE_NONE);

	DirType facing = Direction(Center, coord);
	if (facing < DIR_NE || facing > DIR_NW) return(ZONE_NORTH);
	if (facing >= DIR_NE && facing < DIR_SE) return(ZONE_EAST);
	if (facing >= DIR_SE && facing < DIR_SW) return(ZONE_SOUTH);
	return(ZONE_WEST);
}


/***********************************************************************************************
 * HouseClass::Which_Zone -- Determines which base zone the specified object lies in.          *
 *                                                                                             *
 *    Use this routine to determine what zone the specified object lies in.                    *
 *                                                                                             *
 * INPUT:   object   -- Pointer to the object that will be checked for zone occupation.        *
 *                                                                                             *
 * OUTPUT:  Returns with the base zone that the object lies in. For objects that are too       *
 *          distant from the center of the base, ZONE_NONE is returned.                        *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/02/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
ZoneType HouseClass::Which_Zone(ObjectClass const * object) const
{
	assert(Houses.ID(this) == ID);

	if (!object) return(ZONE_NONE);
	return(Which_Zone(object->Center_Coord()));
}


/***********************************************************************************************
 * HouseClass::Which_Zone -- Determines which base zone the specified cell lies in.            *
 *                                                                                             *
 *    This routine is used to determine what base zone the specified cell is in.               *
 *                                                                                             *
 * INPUT:   cell  -- The cell to examine.                                                      *
 *                                                                                             *
 * OUTPUT:  Returns the base zone that the cell lies in or ZONE_NONE if the cell is too far    *
 *          away.                                                                              *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/02/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
ZoneType HouseClass::Which_Zone(CELL cell) const
{
	assert(Houses.ID(this) == ID);

	return(Which_Zone(Cell_Coord(cell)));
}


/***********************************************************************************************
 * HouseClass::Recalc_Attributes -- Recalcs all houses existence bits.                         *
 *                                                                                             *
 *    This routine will go through all game objects and reset the existence bits for the       *
 *    owning house. This method ensures that if the object exists, then the corresponding      *
 *    existence bit is also set.                                                               *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/02/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Recalc_Attributes(void)
{
	/*
	**	Clear out all tracking values that will be filled in by this
	**	routine. This allows the filling in process to not worry about
	**	old existing values.
	*/
	int index;
	for (index = 0; index < Houses.Count(); index++) {
		HouseClass * house = Houses.Ptr(index);

		if (house != NULL) {
			house->BScan = 0;
			house->ActiveBScan = 0;
			house->IScan = 0;
			house->ActiveIScan = 0;
			house->UScan = 0;
			house->ActiveUScan = 0;
			house->AScan = 0;
			house->ActiveAScan = 0;
			house->VScan = 0;
			house->ActiveVScan = 0;
		}
	}

	/*
	**	A second pass through the sentient objects is required so that the appropriate scan
	**	bits will be set for the owner house.
	*/
	for (index = 0; index < Units.Count(); index++) {
		UnitClass const * unit = Units.Ptr(index);
		unit->House->UScan |= (1L << unit->Class->Type);
		if (unit->IsLocked && (Session.Type != GAME_NORMAL || !unit->House->IsHuman || unit->IsDiscoveredByPlayer)) {
			if (!unit->IsInLimbo) {
				unit->House->ActiveUScan |= (1L << unit->Class->Type);
			}
		}
	}
	for (index = 0; index < Infantry.Count(); index++) {
		InfantryClass const * infantry = Infantry.Ptr(index);
		infantry->House->IScan |= (1L << infantry->Class->Type);
		if (infantry->IsLocked && (Session.Type != GAME_NORMAL || !infantry->House->IsHuman || infantry->IsDiscoveredByPlayer)) {
			if (!infantry->IsInLimbo) {
				infantry->House->ActiveIScan |= (1L << infantry->Class->Type);
				infantry->House->OldIScan |= (1L << infantry->Class->Type);
			}
		}
	}
	for (index = 0; index < Aircraft.Count(); index++) {
		AircraftClass const * aircraft = Aircraft.Ptr(index);
		aircraft->House->AScan |= (1L << aircraft->Class->Type);
		if (aircraft->IsLocked && (Session.Type != GAME_NORMAL || !aircraft->House->IsHuman || aircraft->IsDiscoveredByPlayer)) {
			if (!aircraft->IsInLimbo) {
				aircraft->House->ActiveAScan |= (1L << aircraft->Class->Type);
				aircraft->House->OldAScan |= (1L << aircraft->Class->Type);
			}
		}
	}
	for (index = 0; index < Buildings.Count(); index++) {
		BuildingClass const * building = Buildings.Ptr(index);
		if (building->Class->Type < 32) {
			building->House->BScan |= (1L << building->Class->Type);
			if (building->IsLocked && (Session.Type != GAME_NORMAL || !building->House->IsHuman || building->IsDiscoveredByPlayer)) {
				if (!building->IsInLimbo) {
					building->House->ActiveBScan |= (1L << building->Class->Type);
					building->House->OldBScan |= (1L << building->Class->Type);
				}
			}
		}
	}
	for (index = 0; index < Vessels.Count(); index++) {
		VesselClass const * vessel = Vessels.Ptr(index);
		vessel->House->VScan |= (1L << vessel->Class->Type);
		if (vessel->IsLocked && (Session.Type != GAME_NORMAL || !vessel->House->IsHuman || vessel->IsDiscoveredByPlayer)) {
			if (!vessel->IsInLimbo) {
				vessel->House->ActiveVScan |= (1L << vessel->Class->Type);
				vessel->House->OldVScan |= (1L << vessel->Class->Type);
			}
		}
	}
}


/***********************************************************************************************
 * HouseClass::Zone_Cell -- Finds the cell closest to the center of the zone.                  *
 *                                                                                             *
 *    This routine is used to find the cell that is closest to the center point of the         *
 *    zone specified. Typical use of this routine is for building and unit placement so that   *
 *    they can "cover" the specified zone.                                                     *
 *                                                                                             *
 * INPUT:   zone  -- The zone that the center point is to be returned.                         *
 *                                                                                             *
 * OUTPUT:  Returns with the cell that is closest to the center point of the zone specified.   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/02/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
CELL HouseClass::Zone_Cell(ZoneType zone) const
{
	assert(Houses.ID(this) == ID);

	switch (zone) {
		case ZONE_CORE:
			return(Coord_Cell(Center));

		case ZONE_NORTH:
			return(Coord_Cell(Coord_Move(Center, DIR_N, Radius*3)));

		case ZONE_EAST:
			return(Coord_Cell(Coord_Move(Center, DIR_E, Radius*3)));

		case ZONE_WEST:
			return(Coord_Cell(Coord_Move(Center, DIR_W, Radius*3)));

		case ZONE_SOUTH:
			return(Coord_Cell(Coord_Move(Center, DIR_S, Radius*3)));

		default:
			break;
	}
	return(0);
}


/***********************************************************************************************
 * HouseClass::Where_To_Go -- Determines where the object should go and wait.                  *
 *                                                                                             *
 *    This function is called for every new unit produced or delivered in order to determine   *
 *    where the unit should "hang out" to await further orders. The best area for the          *
 *    unit to loiter is returned as a cell location.                                           *
 *                                                                                             *
 * INPUT:   object   -- Pointer to the object that needs to know where to go.                  *
 *                                                                                             *
 * OUTPUT:  Returns with the cell that the unit should move to.                                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/02/1995 JLB : Created.                                                                 *
 *   11/04/1996 JLB : Simplified to use helper functions                                       *
 *=============================================================================================*/
CELL HouseClass::Where_To_Go(FootClass const * object) const
{
	assert(Houses.ID(this) == ID);
	assert(object != NULL);

	ZoneType zone;			// The zone that the object should go to.
	if (object->Anti_Air() + object->Anti_Armor() + object->Anti_Infantry() == 0) {
		zone = ZONE_CORE;
	} else {
		zone = Random_Pick(ZONE_NORTH, ZONE_WEST);
	}

	CELL cell = Random_Cell_In_Zone(zone);
	assert(cell != 0);

	return(Map.Nearby_Location(cell, SPEED_TRACK, Map[cell].Zones[MZONE_NORMAL], MZONE_NORMAL));
}


/***********************************************************************************************
 * HouseClass::Find_Juicy_Target -- Finds a suitable field target.                             *
 *                                                                                             *
 *    This routine is used to find targets out in the field and away from base defense.        *
 *    Typical of this would be the attack helicopters and the roving attack bands of           *
 *    hunter killers.                                                                          *
 *                                                                                             *
 * INPUT:   coord -- The coordinate of the attacker. Closer targets are given preference.      *
 *                                                                                             *
 * OUTPUT:  Returns with a suitable target to attack.                                          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/12/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
TARGET HouseClass::Find_Juicy_Target(COORDINATE coord) const
{
	assert(Houses.ID(this) == ID);

	UnitClass * best = 0;
	int value = 0;

	for (int index = 0; index < Units.Count(); index++) {
		UnitClass * unit = Units.Ptr(index);

		if (unit && !unit->IsInLimbo && !Is_Ally(unit) && unit->House->Which_Zone(unit) == ZONE_NONE) {
			int val = Distance(coord, unit->Center_Coord());

			if (unit->Anti_Air()) val *= 2;

			if (*unit == UNIT_HARVESTER) {
				// HARVESTERS ARE NOT TARGETS. Stock RA gave harvesters
				// 2x preference (val /= 2) so roving attackers veered off
				// to chase them — looked silly and wasted attack waves on
				// soft non-threats. Now harvesters are heavily DE-
				// prioritized (val *= 4) so the AI ignores them in favor
				// of real combat units. The hunt-mode roll is also
				// disabled (see AIHarvesterHuntMadness=0 default below).
				val *= 4;
			}

			if (value == 0 || val < value) {
				value = val;
				best = unit;
			}
		}
	}
	if (best) {
		return(best->As_Target());
	}
	return(TARGET_NONE);
}


/***********************************************************************************************
 * HouseClass::Get_Quantity -- Fetches the total number of aircraft of the specified type.     *
 *                                                                                             *
 *    Call this routine to fetch the total quantity of aircraft of the type specified that is  *
 *    owned by this house.                                                                     *
 *                                                                                             *
 * INPUT:   aircraft -- The aircraft type to check the quantity of.                            *
 *                                                                                             *
 * OUTPUT:  Returns with the total quantity of all aircraft of that type that is owned by this *
 *          house.                                                                             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/09/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
int  HouseClass::Get_Quantity(AircraftType aircraft)
{
	return(AQuantity[aircraft]);
}


/***********************************************************************************************
 * HouseClass::Fetch_Factory -- Finds the factory associated with the object type specified.   *
 *                                                                                             *
 *    This is the counterpart to the Set_Factory function. It will return with a factory       *
 *    pointer that is associated with the object type specified.                               *
 *                                                                                             *
 * INPUT:   rtti  -- The RTTI of the object type to find the factory for.                      *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the factory (if present) that can manufacture the        *
 *          object type specified.                                                             *
 *                                                                                             *
 * WARNINGS:   If this returns a non-NULL pointer, then the factory is probably already busy   *
 *             producing another unit of that category.                                        *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/09/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
FactoryClass * HouseClass::Fetch_Factory(RTTIType rtti) const
{
	int factory_index = -1;

	switch (rtti) {
		case RTTI_INFANTRY:
		case RTTI_INFANTRYTYPE:
			factory_index = InfantryFactory;
			break;

		case RTTI_UNIT:
		case RTTI_UNITTYPE:
			factory_index = UnitFactory;
			break;

		case RTTI_BUILDING:
		case RTTI_BUILDINGTYPE:
			factory_index = BuildingFactory;
			break;

		case RTTI_AIRCRAFT:
		case RTTI_AIRCRAFTTYPE:
			factory_index = AircraftFactory;
			break;

		case RTTI_VESSEL:
		case RTTI_VESSELTYPE:
			factory_index = VesselFactory;
			break;

		default:
			factory_index = -1;
			break;
	}

	/*
	**	Fetch the actual pointer to the factory object. If there is
	**	no object factory that matches the specified rtti type, then
	**	null is returned.
	*/
	if (factory_index != -1) {
		return(Factories.Raw_Ptr(factory_index));
	}
	return(NULL);
}


/***********************************************************************************************
 * HouseClass::Set_Factory -- Assign specified factory to house tracking.                      *
 *                                                                                             *
 *    Call this routine when a factory has been created and it now must be passed on to the    *
 *    house for tracking purposes. The house maintains several factory pointers and this       *
 *    routine will ensure that the factory pointer gets stored correctly.                      *
 *                                                                                             *
 * INPUT:   rtti  -- The RTTI of the object the factory it to manufacture.                     *
 *                                                                                             *
 *          factory  -- The factory object pointer.                                            *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/09/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Set_Factory(RTTIType rtti, FactoryClass * factory)
{
	int * factory_index = 0;

	assert(rtti != RTTI_NONE);

	switch (rtti) {
		case RTTI_UNIT:
		case RTTI_UNITTYPE:
			factory_index = &UnitFactory;
			break;

		case RTTI_INFANTRY:
		case RTTI_INFANTRYTYPE:
			factory_index = &InfantryFactory;
			break;

		case RTTI_VESSEL:
		case RTTI_VESSELTYPE:
			factory_index = &VesselFactory;
			break;

		case RTTI_BUILDING:
		case RTTI_BUILDINGTYPE:
			factory_index = &BuildingFactory;
			break;

		case RTTI_AIRCRAFT:
		case RTTI_AIRCRAFTTYPE:
			factory_index = &AircraftFactory;
			break;
	}

	assert(factory_index != NULL);

	/*
	**	Assign the factory to the appropriate slot. For the case of clearing
	**	the factory out, then -1 is assigned.
	*/
	if (factory != NULL) {
		*factory_index = factory->ID;
	} else {
		*factory_index = -1;
	}
}


/***********************************************************************************************
 * HouseClass::Factory_Count -- Fetches the number of factories for specified type.            *
 *                                                                                             *
 *    This routine will count the number of factories owned by this house that can build       *
 *    objects of the specified type.                                                           *
 *                                                                                             *
 * INPUT:   rtti  -- The type of object (RTTI) that the factories are to be counted for.       *
 *                                                                                             *
 * OUTPUT:  Returns with the number of factories that can build the object type specified.     *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/30/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
int HouseClass::Factory_Count(RTTIType rtti) const
{
	int const * ptr = ((HouseClass *)this)->Factory_Counter(rtti);
	if (ptr != NULL) {
		return(*ptr);
	}
	return(0);
}


/***********************************************************************************************
 * HouseClass::Get_Quantity -- Gets the quantity of the building type specified.               *
 *                                                                                             *
 *    This will return the total number of buildings of that type owned by this house.         *
 *                                                                                             *
 * INPUT:   building -- The building type to check.                                            *
 *                                                                                             *
 * OUTPUT:  Returns with the number of buildings of that type owned by this house.             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/09/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
int  HouseClass::Get_Quantity(StructType building)
{
	return(BQuantity[building]);
}


/***********************************************************************************************
 * HouseClass::Read_INI -- Reads house specific data from INI.                                 *
 *                                                                                             *
 *    This routine reads the house specific data for a particular                              *
 *    scenario from the scenario INI file. Typical data includes starting                      *
 *    credits, maximum unit count, etc.                                                        *
 *                                                                                             *
 * INPUT:   buffer   -- Pointer to loaded scenario INI file.                                   *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/24/1994 JLB : Created.                                                                 *
 *   05/18/1995 JLB : Creates all houses.                                                      *
 *=============================================================================================*/
void HouseClass::Read_INI(CCINIClass & ini)
{
	HouseClass 	* p;				// Pointer to current player data.
	char const	* hname;			//	Pointer to house name.

	for (HousesType index = HOUSE_FIRST; index < HOUSE_COUNT; index++) {
		hname = HouseTypeClass::As_Reference(index).IniName;

		p = new HouseClass(index);
		p->Control.TechLevel = ini.Get_Int(hname, "TechLevel", Scen.Scenario);
		p->Control.MaxBuilding = ini.Get_Int(hname, "MaxBuilding", p->Control.MaxBuilding);
		p->Control.MaxUnit = ini.Get_Int(hname, "MaxUnit", p->Control.MaxUnit);
		p->Control.MaxInfantry = ini.Get_Int(hname, "MaxInfantry", p->Control.MaxInfantry);
		p->Control.MaxVessel = ini.Get_Int(hname, "MaxVessel", p->Control.MaxVessel);
		if (p->Control.MaxVessel == 0) p->Control.MaxVessel = p->Control.MaxUnit;
		p->Control.InitialCredits = ini.Get_Int(hname, "Credits", 0) * 100;
		p->Credits = p->Control.InitialCredits;

		int iq = ini.Get_Int(hname, "IQ", 0);
		if (iq > Rule.MaxIQ) iq = 1;
		p->IQ = p->Control.IQ = iq;

		p->Control.Edge = ini.Get_SourceType(hname, "Edge", SOURCE_NORTH);
		p->IsPlayerControl = ini.Get_Bool(hname, "PlayerControl", false);

		int owners = ini.Get_Owners(hname, "Allies", (1 << HOUSE_NEUTRAL));
		p->Make_Ally(index);
		p->Make_Ally(HOUSE_NEUTRAL);
		for (HousesType h = HOUSE_FIRST; h < HOUSE_COUNT; h++) {
			if ((owners & (1 << h)) != 0) {
				p->Make_Ally(h);
			}
		}
	}
}


/***********************************************************************************************
 * HouseClass::Write_INI -- Writes the house data to the INI database.                         *
 *                                                                                             *
 *    This routine will write out all data necessary to recreate it in anticipation of a       *
 *    new scenario. All houses (that are active) will have their scenario type data written    *
 *    out.                                                                                     *
 *                                                                                             *
 * INPUT:   ini   -- Reference to the INI database to write the data to.                       *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/09/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Write_INI(CCINIClass & ini)
{
	/*
	**	The identity house control object. Only if the house value differs from the
	**	identity, will the data be written out.
	*/
	HouseStaticClass control;

	for (HousesType i = HOUSE_FIRST; i < HOUSE_COUNT; i++) {
		HouseClass * p = As_Pointer(i);

		if (p != NULL) {
			char const * name = p->Class->IniName;

			ini.Clear(name);
			if (i >= HOUSE_MULTI1) continue;

			if (p->Control.InitialCredits != control.InitialCredits) {
				ini.Put_Int(name, "Credits", (int)(p->Control.InitialCredits / 100));
			}

			if (p->Control.Edge != control.Edge) {
				ini.Put_SourceType(name, "Edge", p->Control.Edge);
			}

			if (p->Control.MaxUnit > 0 && p->Control.MaxUnit != control.MaxUnit) {
				ini.Put_Int(name, "MaxUnit", p->Control.MaxUnit);
			}

			if (p->Control.MaxInfantry > 0 && p->Control.MaxInfantry != control.MaxInfantry) {
				ini.Put_Int(name, "MaxInfantry", p->Control.MaxInfantry);
			}

			if (p->Control.MaxBuilding > 0 && p->Control.MaxBuilding != control.MaxBuilding) {
				ini.Put_Int(name, "MaxBuilding", p->Control.MaxBuilding);
			}

			if (p->Control.MaxVessel > 0 && p->Control.MaxVessel != control.MaxVessel) {
				ini.Put_Int(name, "MaxVessel", p->Control.MaxVessel);
			}

			if (p->Control.TechLevel != control.TechLevel) {
				ini.Put_Int(name, "TechLevel", p->Control.TechLevel);
			}

			if (p->Control.IQ != control.IQ) {
				ini.Put_Int(name, "IQ", p->Control.IQ);
			}

			if (p->IsPlayerControl != false && p != PlayerPtr) {
				ini.Put_Bool(name, "PlayerControl", p->IsPlayerControl);
			}

			ini.Put_Owners(name, "Allies", p->Control.Allies & ~((1 << p->Class->House) | (1 << HOUSE_NEUTRAL)));
		}
	}
}


/***********************************************************************************************
 * HouseClass::Is_No_YakMig -- Determines if no more yaks or migs should be allowed.           *
 *                                                                                             *
 *    This routine will examine the current yak and mig situation verses airfields. If there   *
 *    are equal aircraft to airfields, then this routine will return TRUE.                     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  bool; Are all airfields full and thus no more yaks or migs are allowed?            *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/23/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::Is_No_YakMig(void) const
{
	int quantity = AQuantity[AIRCRAFT_YAK] + AQuantity[AIRCRAFT_MIG];

	/*
	**	Adjust the quantity down one if there is an aircraft in production. This will
	**	allow production to resume after being held.
	*/
	FactoryClass const * factory = Fetch_Factory(RTTI_AIRCRAFT);
	if (factory != NULL && factory->Get_Object() != NULL) {
		AircraftClass const * air = (AircraftClass const *)factory->Get_Object();
		if (*air == AIRCRAFT_MIG || *air == AIRCRAFT_YAK) {
			quantity -= 1;
		}
	}

	if (quantity >= BQuantity[STRUCT_AIRSTRIP]) {
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * HouseClass::Is_Hack_Prevented -- Is production of the specified type and id prohibted?      *
 *                                                                                             *
 *    This is a special hack check routine to see if the object type and id specified is       *
 *    prevented from being produced. The Yak and the Mig are so prevented if there would be    *
 *    insufficient airfields for them to land upon.                                            *
 *                                                                                             *
 * INPUT:   rtti  -- The RTTI type of the value specified.                                     *
 *                                                                                             *
 *          value -- The type number (according to the RTTI type specified).                   *
 *                                                                                             *
 * OUTPUT:  bool; Is production of this object prohibited?                                     *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/23/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::Is_Hack_Prevented(RTTIType rtti, int value) const
{
	if (rtti == RTTI_AIRCRAFTTYPE && (value == AIRCRAFT_MIG || value == AIRCRAFT_YAK)) {
		return(Is_No_YakMig());
	}
	return(false);
}


/***********************************************************************************************
 * HouseClass::Fire_Sale -- Cause all buildings to be sold.                                    *
 *                                                                                             *
 *    This routine will sell back all buildings owned by this house.                           *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  bool; Was a fire sale performed?                                                   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/23/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::Fire_Sale(void)
{
	if (CurBuildings > 0) {
		for (int index = 0; index < Buildings.Count(); index++) {
			BuildingClass * b = Buildings.Ptr(index);

			if (b != NULL && !b->IsInLimbo && b->House == this && b->Strength > 0) {
				b->Sell_Back(1);
			}
		}
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * HouseClass::Do_All_To_Hunt -- Send all units to hunt.                                       *
 *                                                                                             *
 *    This routine will cause all combatants of this house to go into hunt mode. The effect of *
 *    this is to throw everything this house has to muster at the enemies of this house.       *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/23/1996 JLB : Created.                                                                 *
 *   10/02/1996 JLB : Handles aircraft too.                                                    *
 *=============================================================================================*/
void HouseClass::Do_All_To_Hunt(void) const
{
	int index;

	for (index = 0; index < Units.Count(); index++) {
		UnitClass * unit = Units.Ptr(index);

		if (unit->House == this && unit->IsDown && !unit->IsInLimbo) {
			if (unit->Team) unit->Team->Remove(unit);
			unit->Assign_Mission(MISSION_HUNT);
		}
	}

	for (index = 0; index < Infantry.Count(); index++) {
		InfantryClass * infantry = Infantry.Ptr(index);

		if (infantry->House == this && infantry->IsDown && !infantry->IsInLimbo) {
			if (infantry->Team) infantry->Team->Remove(infantry);
			infantry->Assign_Mission(MISSION_HUNT);
		}
	}

	for (index = 0; index < Vessels.Count(); index++) {
		VesselClass * vessel = Vessels.Ptr(index);

		if (vessel->House == this && vessel->IsDown && !vessel->IsInLimbo) {
			if (vessel->Team) vessel->Team->Remove(vessel);
			vessel->Assign_Mission(MISSION_HUNT);
		}
	}

	for (index = 0; index < Aircraft.Count(); index++) {
		AircraftClass * aircraft = Aircraft.Ptr(index);

		if (aircraft->House == this && aircraft->IsDown && !aircraft->IsInLimbo) {
			if (aircraft->Team) aircraft->Team->Remove(aircraft);
			aircraft->Assign_Mission(MISSION_HUNT);
		}
	}
}


/***********************************************************************************************
 * HouseClass::Is_Allowed_To_Ally -- Determines if this house is allied to make allies.        *
 *                                                                                             *
 *    Use this routine to determine if this house is legally allowed to ally with the          *
 *    house specified. There are many reason why an alliance is not allowed. Typically, this   *
 *    is when there would be no more opponents left to fight or if this house has been         *
 *    defeated.                                                                                *
 *                                                                                             *
 * INPUT:   house -- The house that alliance with is desired.                                  *
 *                                                                                             *
 * OUTPUT:  bool; Is alliance with the house specified prohibited?                             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/23/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
bool HouseClass::Is_Allowed_To_Ally(HousesType house) const
{
	/*
	**	Is not allowed to ally with a house that is patently invalid, such
	**	as one that is illegally defined.
	*/
	if (house == HOUSE_NONE) {
		return(false);
	}

	/*
	**	One cannot ally twice with the same house.
	*/
	if (Is_Ally(house)) {
		return(false);
	}

	/*
	**	If the scenario is being set up, then alliances are always
	**	allowed. No further checking is required.
	*/
	if (ScenarioInit) {
		return(true);
	}

	/*
	**	Alliances (outside of scneario init time) are allowed only if
	**	this is a multiplayer game. Otherwise, they are prohibited.
	*/
	if (Session.Type == GAME_NORMAL) {
		return(false);
	}

	/*
	**	When the house is defeated, it can no longer make alliances.
	*/
	if (IsDefeated) {
		return(false);
	}

#ifdef FIXIT_VERSION_3
	// Fix to prevent ally with computer.
	if ( !HouseClass::As_Pointer(house)->IsHuman) {
		return(false);
	}
#else	//	FIXIT_VERSION_3
#ifdef FIXIT_NO_COMP_ALLY
	// Fix to prevent ally with computer.
	if (PlayingAgainstVersion > VERSION_RED_ALERT_104 && !HouseClass::As_Pointer(house)->IsHuman) {
		return(false);
	}
#endif
#endif	//	FIXIT_VERSION_3

	/*
	**	Count the number of active houses in the game as well as the
	**	number of existing allies with this house.
	*/
	int housecount = 0;
	int allycount = 0;
	for (HousesType house2 = HOUSE_MULTI1; house2 < HOUSE_COUNT; house2++) {
		HouseClass * hptr = HouseClass::As_Pointer(house2);
		if (hptr != NULL && hptr->IsActive && !hptr->IsDefeated) {
			housecount++;
			if (Is_Ally(hptr)) {
				allycount++;
			}
		}
	}

	/*
	**	Alliance is not allowed if there wouldn't be any enemies left to
	**	fight.
	*/
	if (housecount == allycount+1) {
		return(false);
	}

	return(true);
}


/***********************************************************************************************
 * HouseClass::Computer_Paranoid -- Cause the computer players to becom paranoid.              *
 *                                                                                             *
 *    This routine will cause the computer players to become suspicious of the human           *
 *    players and thus the computer players will band together in order to defeat the          *
 *    human players.                                                                           *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/23/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Computer_Paranoid(void)
{
	if (Session.Type != GAME_GLYPHX_MULTIPLAYER) {		// Re-enable this for multiplayer if we support classic team/ally mode. ST - 10/29/2019
	
		/*
		**	Loop through every computer controlled house and make allies with all other computer
		**	controlled houses and then make enemies with all other human controlled houses.
		*/
		for (HousesType house = HOUSE_MULTI1; house < HOUSE_COUNT; house++) {
			HouseClass * hptr = HouseClass::As_Pointer(house);
			if (hptr != NULL && hptr->IsActive && !hptr->IsDefeated && !hptr->IsHuman) {
				hptr->IsParanoid = true;

				/*
				**	Break alliance with every human it is allied with and make friends with
				**	any other computer players.
				*/
				for (HousesType house2 = HOUSE_MULTI1; house2 < HOUSE_COUNT; house2++) {
					HouseClass * hptr2 = HouseClass::As_Pointer(house2);
					if (hptr2 != NULL && hptr2->IsActive && !hptr2->IsDefeated) {
						if (hptr2->IsHuman) {
							hptr->Make_Enemy(house2);
						} else {
							hptr->Make_Ally(house2);
						}
					}
				}
			}
		}
	}
}


/***********************************************************************************************
 * HouseClass::Adjust_Power -- Adjust the power value of the house.                            *
 *                                                                                             *
 *    This routine will update the power output value of the house. It will cause any buildgins*
 *    that need to be redrawn to do so.                                                        *
 *                                                                                             *
 * INPUT:   adjust   -- The amount to adjust the power output value.                           *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/01/1996 BWG : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Adjust_Power(int adjust)
{
	Power += adjust;

	Update_Spied_Power_Plants();
}


/***********************************************************************************************
 * HouseClass::Adjust_Drain -- Adjust the power drain value of the house.                      *
 *                                                                                             *
 *    This routine will update the drain value of the house. It will cause any buildings that  *
 *    need to be redraw to do so.                                                              *
 *                                                                                             *
 * INPUT:   adjust   -- The amount to adjust the drain (positive means more drain).            *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/01/1996 BWG : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Adjust_Drain(int adjust)
{
	Drain += adjust;
	Update_Spied_Power_Plants();
}


/***********************************************************************************************
 * HouseClass::Update_Spied_Power_Plants -- Redraw power graphs on spied-upon power plants.    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/11/1996 BWG : Created.                                                                 *
 *=============================================================================================*/
void HouseClass::Update_Spied_Power_Plants(void)
{
	int count = CurrentObject.Count();
	if (count) {
		for (int index = 0; index < count; index++) {
			ObjectClass const * tech = CurrentObject[index];
			if (tech && tech->What_Am_I()==RTTI_BUILDING) {
				BuildingClass *bldg = (BuildingClass *)tech;
				if (!bldg->IsOwnedByPlayer && *bldg == STRUCT_POWER || *bldg == STRUCT_ADVANCED_POWER) {
					if ( bldg->Spied_By() & (1<<(PlayerPtr->Class->House)) ) {
						bldg->Mark(MARK_CHANGE);
					}
				}
			}
		}
	}
}


/***********************************************************************************************
 * HouseClass::Find_Cell_In_Zone -- Finds a legal placement cell within the zone.              *
 *                                                                                             *
 *    Use this routine to determine where the specified object should go if it were to go      *
 *    some random (but legal) location within the zone specified.                              *
 *                                                                                             *
 * INPUT:   techno   -- The object that is desirous of going into the zone specified.          *
 *                                                                                             *
 *          zone     -- The zone to find a location within.                                    *
 *                                                                                             *
 * OUTPUT:  Returns with the cell that the specified object could be placed in the zone. If    *
 *          no valid location could be found, then 0 is returned.                              *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/01/1996 JLB : Created.                                                                 *
 *   11/04/1996 JLB : Not so strict on zone requirement.                                       *
 *=============================================================================================*/
CELL HouseClass::Find_Cell_In_Zone(TechnoClass const * techno, ZoneType zone) const
{
	if (techno == NULL) return(0);

	int bestval = -1;
	int bestcell = 0;
	TechnoTypeClass const * ttype = techno->Techno_Type_Class();

	/*
	**	Split placement policy by building role:
	**	- Air defense (AA-only): cluster near valuable structures (CY, War
	**	  Factory, Refineries, tech centers) so key assets are covered.
	**	- Ground defense (anti-armor/anti-infantry): push to the outer edge
	**	  of the requested zone so they ring the base.
	*/
	bool perimeter = false;
	bool aa_cluster = false;
	bool refinery_to_ore = false;
	if (techno->What_Am_I() == RTTI_BUILDING) {
		BuildingClass const * bb = (BuildingClass const *)techno;
		int aa = bb->Anti_Air();
		int ag = bb->Anti_Armor() + bb->Anti_Infantry();
		if (aa && !ag) {
			aa_cluster = true;
		} else if (aa || ag) {
			perimeter = true;
		}
		if (*bb == STRUCT_REFINERY) {
			refinery_to_ore = true;
		}
	}

	/*
	**	Pick a random location within the zone specified.
	*/
	CELL trycell = Random_Cell_In_Zone(zone);

	short const * list = NULL;
	if (techno->What_Am_I() == RTTI_BUILDING) {
		list = techno->Occupy_List(true);
	}

	/*
	**	Require that candidate cells share the pathfinding zone of the base
	**	center. Without this, the AI will happily drop buildings on an
	**	isolated patch of map (other side of a river, tiny beach, etc.) and
	**	then have no way to get units to/from them.
	*/
	int basezone = -1;
	if (Center != 0) {
		CELL ccell = Coord_Cell(Center);
		if ((unsigned)ccell < MAP_CELL_TOTAL) {
			basezone = Map[ccell].Zones[MZONE_NORMAL];
		}
	}

	/*
	**	Constrain placement to a 25-cell box around the Construction Yard
	**	once the base has grown beyond that footprint, so the AI doesn't
	**	keep sprawling outward into indefensible distant pockets. If we
	**	have no CY (base doesn't really exist) skip the check.
	*/
	int cy_x = -1, cy_y = -1;
	int const MAX_BASE_RADIUS_CELLS = 15;   // tightened from 25
	BuildingClass * cy = Find_Building(STRUCT_CONST);
	if (cy != NULL && !cy->IsInLimbo) {
		CELL cy_cell = Coord_Cell(cy->Center_Coord());
		cy_x = Cell_X(cy_cell);
		cy_y = Cell_Y(cy_cell);
	}

	/*
	**	Find a legal placement position as close as possible to the picked location while still
	**	remaining within the zone.
	*/
	for (CELL cell = 0; cell < MAP_CELL_TOTAL; cell++) {
		// Ground defenses require the requested zone; AA defenses work in
		// any base zone (including CORE so they can snuggle up to the CY).
		bool zone_ok = perimeter ? (Which_Zone(cell) == zone)
		                         : (Which_Zone(cell) != ZONE_NONE);
		if (Map.In_Radar(cell) && zone_ok) {
			bool ok = ttype->Legal_Placement(cell);

			/*
			**	Reject cells on an isolated pathfinding island (e.g. across a
			**	river from the base). We compare MZONE_NORMAL which is what
			**	ground units use.
			*/
			if (ok && basezone >= 0 && Map[cell].Zones[MZONE_NORMAL] != basezone) {
				ok = false;
			}

			/*
			**	Hard cap: stay within MAX_BASE_RADIUS_CELLS of the CY.
			**	Once the base footprint hits that, all new buildings must
			**	land inside the box rather than sprawling further out.
			*/
			if (ok && cy_x >= 0) {
				int dx = Cell_X(cell) - cy_x;  if (dx < 0) dx = -dx;
				int dy = Cell_Y(cell) - cy_y;  if (dy < 0) dy = -dy;
				if (dx > MAX_BASE_RADIUS_CELLS || dy > MAX_BASE_RADIUS_CELLS) {
					ok = false;
				}
			}

			/*
			**	Another (adjacency) check is required for buildings.
			*/
			if (ok && list != NULL && !Map.Passes_Proximity_Check(ttype, techno->House->Class->House, list, cell)) {
				ok = false;
			}

			if (ok) {
				if (perimeter) {
					// Defenses now form a TIGHT RING around the CY at a
					// target radius of ~6 cells. Score = how close the
					// candidate cell is to that ideal ring. + spacing
					// penalty against existing defenses.
					COORDINATE anchor = Center;
					BuildingClass * cy_for_ring = Find_Building(STRUCT_CONST);
					if (cy_for_ring != NULL) anchor = cy_for_ring->Center_Coord();

					int const TARGET_RADIUS = CELL_LEPTON_W * 6;
					int dist_from_anchor = Distance(Cell_Coord(cell), anchor);
					int ring_error = dist_from_anchor - TARGET_RADIUS;
					if (ring_error < 0) ring_error = -ring_error;

					int min_def_gap = 0x7FFFFFFF;
					for (int bi = 0; bi < Buildings.Count(); bi++) {
						BuildingClass const * eb = Buildings.Ptr(bi);
						if (eb == NULL || eb->IsInLimbo || eb->Strength <= 0) continue;
						if ((HouseClass *)eb->House != this) continue;
						if (!(eb->Anti_Air() || eb->Anti_Armor() || eb->Anti_Infantry())) continue;
						int d = Distance(Cell_Coord(cell), eb->Center_Coord());
						if (d < min_def_gap) min_def_gap = d;
					}
					int const SPACING = CELL_LEPTON_W * 3;
					int spacing_penalty = 0;
					if (min_def_gap < SPACING) {
						spacing_penalty = (SPACING - min_def_gap);
					}
					int score = ring_error + spacing_penalty;
					if (bestval == -1 || score < bestval) {
						bestval = score;
						bestcell = cell;
					}
				} else if (aa_cluster) {
					// Distance to the nearest valuable friendly building.
					// Smaller == better. CY gets a 4x distance bonus so
					// AA defenses overwhelmingly cluster around it
					// instead of spreading thin across all assets.
					int best_protect = -1;
					for (int bi = 0; bi < Buildings.Count(); bi++) {
						BuildingClass const * pb = Buildings.Ptr(bi);
						if (pb == NULL || pb->IsInLimbo || pb->Strength <= 0) continue;
						if ((HouseClass *)pb->House != this) continue;
						StructType ps = *pb;
						if (ps != STRUCT_CONST && ps != STRUCT_WEAP &&
						    ps != STRUCT_REFINERY && ps != STRUCT_ADVANCED_TECH &&
						    ps != STRUCT_SOVIET_TECH && ps != STRUCT_MSLO &&
						    ps != STRUCT_CHRONOSPHERE && ps != STRUCT_IRON_CURTAIN &&
						    ps != STRUCT_AIRSTRIP && ps != STRUCT_HELIPAD) continue;
						int d = Distance(Cell_Coord(cell), pb->Center_Coord());
						if (ps == STRUCT_CONST) d /= 4;   // CY is critical -- huge bonus
						if (best_protect == -1 || d < best_protect) best_protect = d;
					}
					if (best_protect >= 0) {
						if (bestval == -1 || best_protect < bestval) {
							bestval = best_protect;
							bestcell = cell;
						}
					}
				} else if (refinery_to_ore) {
					// Refinery: prefer cells with ore nearby (shorter
					// harvest cycles). If no ore in range, fall back to
					// COMPACT placement (closest to existing buildings)
					// so we don't drop the refinery in a far corner of
					// the map waiting for ore that doesn't exist.
					int ore_dist = -1;
					int cx = Cell_X(cell);
					int cy = Cell_Y(cell);
					for (int dy = -6; dy <= 6 && ore_dist == -1; dy++) {
						for (int dx = -6; dx <= 6; dx++) {
							CELL probe = XY_Cell(cx + dx, cy + dy);
							if (!Map.In_Radar(probe)) continue;
							if (Map[probe].Land_Type() == LAND_TIBERIUM) {
								ore_dist = (dx * dx) + (dy * dy);
								break;
							}
						}
					}
					// REFINERY SPACING: reject cells within 1 clear cell
					// of an existing friendly building so harvesters /
					// docking units have room to maneuver. Refineries
					// were getting wedged tight against war factories
					// and barracks, jamming the harvester-dock approach.
					int min_neighbor_cells = 999;
					for (int bi = 0; bi < Buildings.Count(); bi++) {
						BuildingClass const * eb = Buildings.Ptr(bi);
						if (eb == NULL || eb->IsInLimbo || eb->Strength <= 0) continue;
						if ((HouseClass *)eb->House != this) continue;
						CELL ecell = Coord_Cell(eb->Center_Coord());
						int dx = Cell_X(cell) - Cell_X(ecell); if (dx < 0) dx = -dx;
						int dy = Cell_Y(cell) - Cell_Y(ecell); if (dy < 0) dy = -dy;
						int d = (dx > dy) ? dx : dy;   // Chebyshev distance
						if (d < min_neighbor_cells) min_neighbor_cells = d;
					}
					// Building footprints are typically 2-3 cells. Require
					// the refinery's pick-cell sits >= 4 cells from any
					// other building's center (= ~1 empty cell between).
					if (min_neighbor_cells < 4) continue;

					int score;
					if (ore_dist >= 0) {
						score = ore_dist;          // ore-near scoring
					} else {
						// No ore -> fall back to compact (snap to base).
						int compact = -1;
						for (int bi = 0; bi < Buildings.Count(); bi++) {
							BuildingClass const * eb = Buildings.Ptr(bi);
							if (eb == NULL || eb->IsInLimbo || eb->Strength <= 0) continue;
							if ((HouseClass *)eb->House != this) continue;
							int d = Distance(Cell_Coord(cell), eb->Center_Coord());
							if (compact == -1 || d < compact) compact = d;
						}
						score = (compact == -1) ? 1000 : (1000 + compact);
					}
					if (bestval == -1 || score < bestval) {
						bestval = score;
						bestcell = cell;
					}
				} else {
					// Default (non-defense, non-AA, non-refinery): keep
					// the base compact by preferring cells close to the
					// nearest existing friendly building. Falls back to
					// the random trycell if we have no buildings yet.
					int compact_score = -1;
					for (int bi = 0; bi < Buildings.Count(); bi++) {
						BuildingClass const * eb = Buildings.Ptr(bi);
						if (eb == NULL || eb->IsInLimbo || eb->Strength <= 0) continue;
						if ((HouseClass *)eb->House != this) continue;
						int d = Distance(Cell_Coord(cell), eb->Center_Coord());
						if (compact_score == -1 || d < compact_score) compact_score = d;
					}
					if (compact_score == -1) {
						compact_score = Distance(Cell_Coord(cell), Cell_Coord(trycell));
					}
					if (bestval == -1 || compact_score < bestval) {
						bestval = compact_score;
						bestcell = cell;
					}
				}
			}
		}
	}

	/*
	**	Return the best location to move to.
	*/
	return(bestcell);
}


/***********************************************************************************************
 * HouseClass::Random_Cell_In_Zone -- Find a (technically) legal cell in the zone specified.   *
 *                                                                                             *
 *    This routine will pick a random cell within the zone specified. The pick will be         *
 *    clipped to the map edge when necessary.                                                  *
 *                                                                                             *
 * INPUT:   zone  -- The zone to pick a cell from.                                             *
 *                                                                                             *
 * OUTPUT:  Returns with a picked cell within the zone. If the entire zone lies outside of the *
 *          map, then a cell in the core zone is returned instead.                             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/04/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
CELL HouseClass::Random_Cell_In_Zone(ZoneType zone) const
{
	COORDINATE coord = 0;
	int maxdist = 0;
	switch (zone) {
		case ZONE_CORE:
			coord = Coord_Scatter(Center, Random_Pick(0, Radius), true);
			break;

		case ZONE_NORTH:
			maxdist = min(Radius*3, (Coord_Y(Center) - Cell_To_Lepton(Map.MapCellY)) - CELL_LEPTON_H);
			if (maxdist < 0) break;
			coord = Coord_Move(Center, (DirType)(Random_Pick(DIR_N, DIR_E)-((DirType)32)), Random_Pick(min(Radius*2, maxdist), min(Radius*3, maxdist)));
			break;

		case ZONE_EAST:
			maxdist = min(Radius*3, (Cell_To_Lepton(Map.MapCellX + Map.MapCellWidth) - Coord_X(Center)) - CELL_LEPTON_W);
			if (maxdist < 0) break;
			coord = Coord_Move(Center, Random_Pick(DIR_NE, DIR_SE), Random_Pick(min(Radius*2, maxdist), min(Radius*3, maxdist)));
			break;

		case ZONE_SOUTH:
			maxdist = min(Radius*3, (Cell_To_Lepton(Map.MapCellY + Map.MapCellHeight) - Coord_Y(Center)) - CELL_LEPTON_H);
			if (maxdist < 0) break;
			coord = Coord_Move(Center, Random_Pick(DIR_SE, DIR_SW), Random_Pick(min(Radius*2, maxdist), min(Radius*3, maxdist)));
			break;

		case ZONE_WEST:
			maxdist = min(Radius*3, (Coord_X(Center) - Cell_To_Lepton(Map.MapCellX)) - CELL_LEPTON_W);
			if (maxdist < 0) break;
			coord = Coord_Move(Center, Random_Pick(DIR_SW, DIR_NW), Random_Pick(min(Radius*2, maxdist), min(Radius*3, maxdist)));
			break;
	}

	/*
	**	Double check that the location is valid and if so, convert it into a cell
	**	number.
	*/
	CELL cell;
	if (coord == 0 || !Map.In_Radar(Coord_Cell(coord))) {
		if (zone == ZONE_CORE) {

			/*
			**	Finding a cell within the core failed, so just pick the center
			**	cell. This cell is guaranteed to be valid.
			*/
			cell = Coord_Cell(Center);
		} else {

			/*
			**	If the edge fails, then try to find a cell within the core.
			*/
			cell = Random_Cell_In_Zone(ZONE_CORE);
		}
	} else {
		cell = Coord_Cell(coord);
	}

	/*
	**	If the randomly picked location is not in the legal map area, then clip it to
	**	the legal map area.
	*/
	if (!Map.In_Radar(cell)) {
		int x = Cell_X(cell);
		int y = Cell_Y(cell);

		if (x < Map.MapCellX) x = Map.MapCellX;
		if (y < Map.MapCellY) y = Map.MapCellY;
		if (x >= Map.MapCellX + Map.MapCellWidth) x = Map.MapCellX + Map.MapCellWidth -1;
		if (y >= Map.MapCellY + Map.MapCellHeight) y = Map.MapCellY + Map.MapCellHeight -1;
		cell = XY_Cell(x, y);
	}
	return(cell);
}

/***********************************************************************************************
 * HouseClass::Get_Ally_Flags --  Get the bit flags denoting the allies this house has.		  *
 *                                                                                             *
 * INPUT:   none																										  *
 *                                                                                             *
 * OUTPUT:  Returns the bit field storing which houses this house is allied with.              *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/12/2019 JAS : Created.                                                                 *
 *=============================================================================================*/
unsigned HouseClass::Get_Ally_Flags()
{
	return Allies;
}



/***********************************************************************************************
 * HouseClass::Check_Pertinent_Structures -- See if any useful structures remain               *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   1/31/2020 3:34PM ST : Created.                                                            *
 *=============================================================================================*/
void HouseClass::Check_Pertinent_Structures(void)
{
	/*
	** New default win mode to avoid griefing. ST - 1/31/2020 3:33PM
	**
	** Game is over when no pertinent structures remain
	*/

	if (!Special.IsEarlyWin) {
		return;
	}
		  
	if (IsToDie || IsToWin || IsToLose) {
		return;
	}

	// MBL 07.15.2020 - Prevention of recent issue with constant "player defeated logic" and message to client spamming
	// Per https://jaas.ea.com/browse/TDRA-7433
	//
	if (IsDefeated) {
		return;
	}

	bool any_good_buildings = false;
	
	for (int index = 0; index < Buildings.Count(); index++) {
		BuildingClass *b = Buildings.Ptr(index);

		if (b && b->IsActive && b->House == this) {
			if (!b->Class->IsWall && *b != STRUCT_APMINE && *b != STRUCT_AVMINE) {
				if (!Special.ModernBalance || (*b != STRUCT_SHIP_YARD && *b != STRUCT_FAKE_YARD && *b != STRUCT_SUB_PEN && *b != STRUCT_FAKE_PEN)) {
					if (!b->IsInLimbo && b->Strength > 0) {
						any_good_buildings = true;
						break;
					}
				}
			}
		}
	}
	
	if (!any_good_buildings) {
		for (int index = 0; index < Units.Count(); index++) {
			UnitClass * unit = Units.Ptr(index);

			if (unit && unit->IsActive && *unit == UNIT_MCV && unit->House == this) {
				if (!unit->IsInLimbo && unit->Strength > 0) {
					any_good_buildings = true;
					break;
				}
			}
		}
	}

	if (!any_good_buildings) {
		Flag_To_Die();
	}
}





/***********************************************************************************************
 * HouseClass::Init_Unit_Trackers -- Allocate the unit trackers for the house                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   4/23/2020 11:06PM ST : Created.                                                           *
 *=============================================================================================*/
void HouseClass::Init_Unit_Trackers(void)
{		
	if (Session.Type == GAME_INTERNET || Session.Type == GAME_GLYPHX_MULTIPLAYER) {
		AircraftTotals = new UnitTrackerClass( (int) AIRCRAFT_COUNT);
		InfantryTotals = new UnitTrackerClass( (int) INFANTRY_COUNT);
		UnitTotals = new UnitTrackerClass ( (int) UNIT_COUNT);
		BuildingTotals = new UnitTrackerClass ( (int) STRUCT_COUNT);
		VesselTotals = new UnitTrackerClass ( (int) VESSEL_COUNT);

		DestroyedAircraft = new UnitTrackerClass ( (int) AIRCRAFT_COUNT);
		DestroyedInfantry = new UnitTrackerClass( (int) INFANTRY_COUNT);
		DestroyedUnits = new UnitTrackerClass ( (int) UNIT_COUNT);
		DestroyedBuildings = new UnitTrackerClass ( (int) STRUCT_COUNT);
		DestroyedVessels = new UnitTrackerClass ( (int) VESSEL_COUNT);

		CapturedBuildings = new UnitTrackerClass ( (int) STRUCT_COUNT);
		TotalCrates = new UnitTrackerClass ( CRATE_COUNT );
	} else {
		
		AircraftTotals = NULL;
		InfantryTotals = NULL;
		UnitTotals = NULL;
		BuildingTotals = NULL;
		VesselTotals = NULL;

		DestroyedAircraft = NULL;
		DestroyedInfantry = NULL;
		DestroyedUnits = NULL;
		DestroyedBuildings = NULL;
		DestroyedVessels = NULL;

		CapturedBuildings = NULL;
		TotalCrates = NULL;
	}	
}



/***********************************************************************************************
 * HouseClass::Free_Unit_Trackers -- Free the unit trackers for the house                      *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   4/23/2020 11:06PM ST : Created.                                                           *
 *=============================================================================================*/
void HouseClass::Free_Unit_Trackers(void)
{		
	if (AircraftTotals) {
		delete AircraftTotals;
		AircraftTotals = NULL;
	}

	if (InfantryTotals) {
		delete InfantryTotals;
		InfantryTotals = NULL;
	}

	if (UnitTotals) {
		delete UnitTotals;
		UnitTotals = NULL;
	}

	if (BuildingTotals) {
		delete BuildingTotals;
		BuildingTotals = NULL;
	}

	if (VesselTotals) {
		delete VesselTotals;
		VesselTotals = NULL;
	}

	if (DestroyedAircraft) {
		delete DestroyedAircraft;
		DestroyedAircraft = NULL;
	}

	if (DestroyedInfantry) {
		delete DestroyedInfantry;
		DestroyedInfantry = NULL;
	}

	if (DestroyedUnits) {
		delete DestroyedUnits;
		DestroyedUnits = NULL;
	}

	if (DestroyedBuildings) {
		delete DestroyedBuildings;
		DestroyedBuildings = NULL;
	}

	if (DestroyedVessels) {
		delete DestroyedVessels;
		DestroyedVessels = NULL;
	}

	if (CapturedBuildings) {
		delete CapturedBuildings;
		CapturedBuildings = NULL;
	}

	if (TotalCrates) {
		delete TotalCrates;
		TotalCrates = NULL;
	}
}