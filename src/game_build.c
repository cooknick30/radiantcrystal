#include "global.h"
#include "roamer.h"
#include "game_build.h"
#include "string_util.h"
#include "text.h"
#include "item.h"
#include "event_data.h"
#include "crystal_phone.h"
#include "phone_contact.h"
#include "pokemon_storage_system.h"
#include "load_save.h"
#include "overworld.h"
#include "pokemon.h"
#include "constants/species.h"
#include "constants/items.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/vars.h"

// Saves written by every earlier release depend on these. If one of these
// lines stops compiling, a change moved or resized saved data: put it back and
// use a filler field instead (see the save format notes in game_build.h).
#define SAVE_ASSERT(name, cond) typedef char SaveLayout_##name[(cond) ? 1 : -1]
#define SAVE_OFFSET(type, field) ((u32)&((type *)0)->field)
SAVE_ASSERT(SaveBlock1Size, sizeof(struct SaveBlock1) == 0x3D9C);
SAVE_ASSERT(SaveBlock2Size, sizeof(struct SaveBlock2) == 0xF2C);
SAVE_ASSERT(PokemonStorageSize, sizeof(struct PokemonStorage) == 0x83D0);
SAVE_ASSERT(Flags, SAVE_OFFSET(struct SaveBlock1, flags) == 0x1270);
SAVE_ASSERT(Vars, SAVE_OFFSET(struct SaveBlock1, vars) == 0x139C);
SAVE_ASSERT(CrystalFlags, SAVE_OFFSET(struct SaveBlock1, crystalFlags) == 0x3598);
SAVE_ASSERT(CrystalVars, SAVE_OFFSET(struct SaveBlock1, crystalVars) == 0x3648);
SAVE_ASSERT(SaveFormat, SAVE_OFFSET(struct SaveBlock1, saveFormat) == 0x3D5A);
SAVE_ASSERT(GameBuild, SAVE_OFFSET(struct SaveBlock1, gameBuild) == 0x3D94);
SAVE_ASSERT(Magic, SAVE_OFFSET(struct SaveBlock1, saveBlockMagic) == 0x3D98);
// The PC's extra item slots fit in the secret bases after the player's own.
SAVE_ASSERT(ExtraPCItems, PC_ITEMS_EXTRA_COUNT * sizeof(struct ItemSlot) <= (SECRET_BASES_COUNT - 1) * sizeof(struct SecretBase));
SAVE_ASSERT(PCHoldsEveryItem, PC_ITEMS_TOTAL_COUNT >= ITEMS_COUNT);

void SetBuildNumber(void)
{
    gSaveBlock1Ptr->gameBuild = GAME_BUILD;
    gSaveBlock1Ptr->saveBlockMagic = SAVE_BLOCK_MAGIC;
    gSaveBlock1Ptr->saveFormat = SAVE_FORMAT_VERSION;
    CrystalTryMigrateBag();
}

// A save loads if this build knows its format: every older format is
// migrated on CONTINUE. Only a save from a newer build (which may hold data
// this one would misread) is refused. The version number itself does not
// matter, so bumping GAME_VER_* never locks players out of their saves.
bool32 CheckBuildNumber(void)
{
    return gSaveBlock1Ptr->saveFormat <= SAVE_FORMAT_VERSION;
}

// Format 0 -> 1. Three settings had been given flags 0x20-0x22, which are
// also the phone registration flags of Joey, Wade and Ralph, so each bit
// could mean either. The phone list (vars) is the record of who is
// registered, so it decides the phone flags; each setting is recovered
// from the old bit where the phone cannot have set it.
static void SetFlagTo(u16 flag, bool8 on)
{
    if (on)
        FlagSet(flag);
    else
        FlagClear(flag);
}

#define OLD_FLAG_JOEY_OR_ELM_CALL   0x20
#define OLD_FLAG_WADE_OR_AUTO_RUN   0x21
#define OLD_FLAG_RALPH_OR_DECO_INIT 0x22
static void MigrateFromFormat0(void)
{
    static const u16 sDecoVars[] = {
        VAR_CRYSTAL_DECO_BED, VAR_CRYSTAL_DECO_CARPET, VAR_CRYSTAL_DECO_PLANT,
        VAR_CRYSTAL_DECO_POSTER, VAR_CRYSTAL_DECO_CONSOLE, VAR_CRYSTAL_DECO_LEFT_ORNAMENT,
        VAR_CRYSTAL_DECO_RIGHT_ORNAMENT, VAR_CRYSTAL_DECO_BIG_DOLL,
    };
    bool8 joey = CrystalPhoneListHasContact(PHONE_CONTACT_JOEY);
    bool8 wade = CrystalPhoneListHasContact(PHONE_CONTACT_WADE);
    bool8 ralph = CrystalPhoneListHasContact(PHONE_CONTACT_RALPH);
    bool8 elmCall = FlagGet(OLD_FLAG_JOEY_OR_ELM_CALL);
    bool8 autoRun = FlagGet(OLD_FLAG_WADE_OR_AUTO_RUN) && !wade;
    bool8 decoInit = FlagGet(OLD_FLAG_RALPH_OR_DECO_INIT) && !ralph;
    u8 i;

    // Elm's call is only due between the Hall of Fame and getting the ticket.
    elmCall = elmCall && FlagGet(FLAG_BEAT_ELITE_FOUR) && !FlagGet(FLAG_GOT_SS_TICKET_FROM_ELM);
    for (i = 0; i < ARRAY_COUNT(sDecoVars); i++)
        if (VarGet(sDecoVars[i]) != 0)
            decoInit = TRUE;

    SetFlagTo(OLD_FLAG_JOEY_OR_ELM_CALL, joey);
    SetFlagTo(OLD_FLAG_WADE_OR_AUTO_RUN, wade);
    SetFlagTo(OLD_FLAG_RALPH_OR_DECO_INIT, ralph);
    SetFlagTo(FLAG_FORCED_CALL_ELM_SS_TICKET, elmCall);
    SetFlagTo(FLAG_AUTO_RUN, autoRun);
    SetFlagTo(FLAG_CRYSTAL_DECO_INITIALIZED, decoInit);

}

// Format 1 -> 2. The Celadon Mansion now uses FireRed's floor plans, so a
// position saved inside it names another square (maybe a wall, maybe in a
// room cut off from the stairs) and its people's saved places are stale.
// CONTINUE enters the floor afresh by one of its warps instead.
static void MigrateFromFormat1(void)
{
    static const struct { u16 map; s8 warpId; } sRebuilt[] = {
        {MAP_CELADON_MANSION_1F, 0},            // the front door mat
        {MAP_CELADON_MANSION_2F, 3},            // by the right-hand staircases
        {MAP_CELADON_MANSION_3F, 2},
        {MAP_CELADON_MANSION_ROOF, 1},
        {MAP_CELADON_MANSION_ROOF_HOUSE, 0},    // the doormat
    };
    u16 here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sRebuilt); i++)
    {
        if (sRebuilt[i].map == here)
        {
            SetContinueGameWarp(sRebuilt[i].map >> 8, sRebuilt[i].map & 0xFF, sRebuilt[i].warpId, -1, -1);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 2 -> 3. The 21 Pokémon Centers that shared Crystal's 10x8 room, the
// floor upstairs they share and the Indigo Plateau's Center were rebuilt on
// FireRed's floor plans (porting/crystal_art/frlg_pokecenter.py). A position saved in the old room
// does not name the same square of the new one (some are inside the new
// counter), and the people saved with it would stand where they stood in the
// old room. A save made inside one of these rooms therefore continues at its
// warp 0 (the entrance mat; upstairs, the top of the escalator), loaded as a
// fresh walk in: CB2_ContinueSavedGame takes the continue-game warp, which
// builds the map and everyone in it from the ROM. The way back down from
// upstairs (the dynamic warp) is saved separately and stays as it was.
static void MigrateFromFormat2(void)
{
    static const u16 sRebuiltCenters[] = {
        MAP_POKECENTER_2F, MAP_INDIGO_PLATEAU_POKECENTER_1F,
        MAP_AZALEA_TOWN_POKEMON_CENTER_1F, MAP_BLACKTHORN_POKECENTER_1F, MAP_CELADON_POKECENTER_1F,
        MAP_CERULEAN_POKECENTER_1F, MAP_CHERRYGROVE_CITY_POKEMON_CENTER_1F, MAP_CIANWOOD_POKECENTER_1F,
        MAP_CINNABAR_POKECENTER_1F, MAP_ECRUTEAK_POKECENTER_1F, MAP_FUCHSIA_POKECENTER_1F,
        MAP_GOLDENROD_CITY_POKEMON_CENTER_1F, MAP_LAVENDER_POKECENTER_1F, MAP_MAHOGANY_POKECENTER_1F,
        MAP_OLIVINE_POKECENTER_1F, MAP_PEWTER_POKECENTER_1F, MAP_ROUTE_10_POKECENTER_1F,
        MAP_ROUTE32_POKEMON_CENTER_1F, MAP_SAFFRON_POKECENTER_1F, MAP_SILVER_CAVE_POKECENTER_1F,
        MAP_VERMILION_POKECENTER_1F, MAP_VIOLET_CITY_POKEMON_CENTER_1F, MAP_VIRIDIAN_POKECENTER_1F,
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sRebuiltCenters); i++)
    {
        if (sRebuiltCenters[i] == map)
        {
            SetContinueGameWarp(mapGroup, mapNum, 0, -1, -1);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 3 -> 4. The 13 Poké Marts that shared Crystal's 12x8 room were
// rebuilt on FireRed's Mart (porting/crystal_art/frlg_mart.py). As in format
// 3, a save made inside one continues on the entrance mat as a fresh walk in:
// warp 1, the mat's middle square, where every town's door leads.
static void MigrateFromFormat3(void)
{
    static const u16 sRebuiltMarts[] = {
        MAP_AZALEA_TOWN_MART, MAP_BLACKTHORN_MART, MAP_CERULEAN_MART, MAP_CHERRYGROVE_CITY_MART,
        MAP_ECRUTEAK_MART, MAP_FUCHSIA_MART, MAP_LAVENDER_MART, MAP_OLIVINE_MART, MAP_PEWTER_MART,
        MAP_SAFFRON_MART, MAP_VERMILION_MART, MAP_VIOLET_CITY_MART, MAP_VIRIDIAN_MART,
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sRebuiltMarts); i++)
    {
        if (sRebuiltMarts[i] == map)
        {
            SetContinueGameWarp(mapGroup, mapNum, 1, -1, -1);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 4 -> 5. The Dept Stores' floors and elevators were rebuilt on
// FireRed's Department Store (porting/crystal_art/frlg_deptstore.py). A save
// made inside one continues at its warp 0, as a fresh walk in.
static void MigrateFromFormat4(void)
{
    static const u16 sRebuiltFloors[] = {
        MAP_GOLDENROD_CITY_DEPT_STORE_1F, MAP_GOLDENROD_CITY_DEPT_STORE_2F, MAP_GOLDENROD_CITY_DEPT_STORE_3F,
        MAP_GOLDENROD_CITY_DEPT_STORE_4F, MAP_GOLDENROD_CITY_DEPT_STORE_5F, MAP_GOLDENROD_CITY_DEPT_STORE_6F,
        MAP_GOLDENROD_CITY_DEPT_STORE_ELEVATOR,
        MAP_CELADON_DEPT_STORE_1F, MAP_CELADON_DEPT_STORE_2F, MAP_CELADON_DEPT_STORE_3F,
        MAP_CELADON_DEPT_STORE_4F, MAP_CELADON_DEPT_STORE_5F, MAP_CELADON_DEPT_STORE_6F,
        MAP_CELADON_DEPT_STORE_ELEVATOR,
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sRebuiltFloors); i++)
    {
        if (sRebuiltFloors[i] == map)
        {
            SetContinueGameWarp(mapGroup, mapNum, 0, -1, -1);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 5 -> 6. 25 route gates were rebuilt on FireRed's gates
// (porting/crystal_art/frlg_gate.py). As in formats 3 to 5, a save made
// inside one continues on a mat as a fresh walk in. A gate has two sides and
// some keep the player on one of them (the bicycle checks, the black belts in
// the Victory Road gate), so the mat is the one on the side of Crystal's room
// the player stood on: left or right of the guard in a gate crossed east to
// west (x < 5), above or below him in one crossed north to south (y < 4).
enum { GATE_EAST_WEST, GATE_NORTH_SOUTH, GATE_ONE_MAT, GATE_VICTORY_ROAD };

static void MigrateFromFormat5(void)
{
    static const struct { u16 map; u8 kind; s8 lowWarp; s8 highWarp; } sRebuiltGates[] = {
        {MAP_ROUTE_15_FUCHSIA_GATE, GATE_EAST_WEST, 0, 2},
        {MAP_ROUTE_16_GATE, GATE_EAST_WEST, 0, 2},
        {MAP_ROUTE_17_ROUTE_18_GATE, GATE_EAST_WEST, 0, 2},
        {MAP_ROUTE31_GATEHOUSE, GATE_EAST_WEST, 0, 2},
        {MAP_ROUTE32_GATEHOUSE, GATE_EAST_WEST, 0, 2},
        {MAP_ROUTE34_ILEX_EAST_GATEHOUSE, GATE_EAST_WEST, 0, 2},
        {MAP_ROUTE_38_ECRUTEAK_GATE, GATE_EAST_WEST, 0, 2},
        {MAP_ROUTE_42_ECRUTEAK_GATE, GATE_EAST_WEST, 0, 2},
        {MAP_ROUTE_7_SAFFRON_GATE, GATE_EAST_WEST, 0, 2},
        {MAP_ROUTE_8_SAFFRON_GATE, GATE_EAST_WEST, 0, 2},
        {MAP_ROUTE_19_FUCHSIA_GATE, GATE_NORTH_SOUTH, 0, 2},
        {MAP_ROUTE_29_ROUTE_46_GATE, GATE_NORTH_SOUTH, 0, 2},
        {MAP_ROUTE_2_GATE, GATE_NORTH_SOUTH, 0, 2},
        // always the Route 34 side: the woman who keeps the player out of a
        // restless Ilex Forest stops him on the forest side's mat
        {MAP_ROUTE34_ILEX_NORTH_GATEHOUSE, GATE_ONE_MAT, 0, 0},
        {MAP_ROUTE35_GOLDENROD_GATEHOUSE, GATE_NORTH_SOUTH, 0, 2},
        {MAP_ROUTE36_RUINS_OF_ALPH_GATEHOUSE, GATE_NORTH_SOUTH, 0, 2},
        {MAP_ROUTE_40_BATTLE_TOWER_GATE, GATE_NORTH_SOUTH, 2, 0},
        {MAP_ROUTE_43_GATE, GATE_NORTH_SOUTH, 0, 2},
        {MAP_ROUTE_43_MAHOGANY_GATE, GATE_NORTH_SOUTH, 0, 2},
        {MAP_ROUTE_5_SAFFRON_GATE, GATE_NORTH_SOUTH, 0, 2},
        {MAP_ROUTE_6_SAFFRON_GATE, GATE_NORTH_SOUTH, 0, 2},
        {MAP_SAFARI_ZONE_FUCHSIA_GATE_BETA, GATE_NORTH_SOUTH, 0, 2},
        {MAP_ROUTE_5_UNDERGROUND_PATH_ENTRANCE, GATE_ONE_MAT, 0, 0},
        {MAP_ROUTE_6_UNDERGROUND_PATH_ENTRANCE, GATE_ONE_MAT, 0, 0},
        {MAP_VICTORY_ROAD_GATE, GATE_VICTORY_ROAD, 0, 0},
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    s16 x = gSaveBlock1Ptr->pos.x;
    s16 y = gSaveBlock1Ptr->pos.y;
    s8 warpId;
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sRebuiltGates); i++)
    {
        if (sRebuiltGates[i].map != map)
            continue;
        switch (sRebuiltGates[i].kind)
        {
        case GATE_EAST_WEST:
            warpId = x < 5 ? sRebuiltGates[i].lowWarp : sRebuiltGates[i].highWarp;
            break;
        case GATE_NORTH_SOUTH:
            warpId = y < 4 ? sRebuiltGates[i].lowWarp : sRebuiltGates[i].highWarp;
            break;
        case GATE_VICTORY_ROAD:
            // Crystal's cross: the west arm (Route 28, warp 6), the east arm
            // (Route 22, warp 0), the way north past the badge check (Victory
            // Road, warp 4), the south arm (Route 26, warp 2)
            if (x <= 6)
                warpId = 6;
            else if (x >= 13)
                warpId = 0;
            else if (y <= 10)
                warpId = 4;
            else
                warpId = 2;
            break;
        default:
            warpId = sRebuiltGates[i].lowWarp;
            break;
        }
        SetContinueGameWarp(mapGroup, mapNum, warpId, -1, -1);
        SetContinueGameWarpStatus();
        return;
    }
}

// Brings a loaded save up to SAVE_FORMAT_VERSION, one format at a time. Runs
// on CONTINUE before the game uses any saved data; the result is written the
// next time the player saves.
// Format 6 -> 7. Kanto's gyms and the Fighting Dojo were rebuilt on FireRed's
// gyms (porting/crystal_art/frlg_gym.py). A save made inside one continues
// on its entrance mat (warp 0), as a fresh walk in. That holds for Saffron's
// too: wherever its warp panels had taken the player, the way back in is the
// same panels.
static void MigrateFromFormat6(void)
{
    static const u16 sRebuiltGyms[] = {
        MAP_PEWTER_GYM, MAP_CERULEAN_GYM, MAP_VERMILION_GYM, MAP_CELADON_GYM, MAP_FUCHSIA_GYM,
        MAP_SAFFRON_GYM, MAP_VIRIDIAN_GYM, MAP_FIGHTING_DOJO,
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sRebuiltGyms); i++)
    {
        if (sRebuiltGyms[i] == map)
        {
            SetContinueGameWarp(mapGroup, mapNum, 0, -1, -1);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 7 -> 8. The Elite Four's rooms and Lance's were rebuilt on FireRed's
// League rooms (porting/crystal_art/frlg_league.py). A save made inside one
// was made with its entry shut behind the player (the walk in runs the moment
// he arrives), so it continues inside, where that walk ends: in front of the
// shut entry. The room's own flags then draw its doors as they were.
// Professor Elm's and Professor Oak's labs moved to FireRed's lab
// (frlg_lab.py): a save made inside one continues just inside its door.
static void MigrateFromFormat7(void)
{
    static const struct { u16 map; s8 x; s8 y; } sRebuiltRooms[] = {
        {MAP_WILLS_ROOM, 6, 8},
        {MAP_KOGAS_ROOM, 6, 8},
        {MAP_BRUNOS_ROOM, 6, 8},
        {MAP_KARENS_ROOM, 6, 8},
        {MAP_LANCES_ROOM, 6, 11},
        {MAP_NEW_BARK_TOWN_PROFESSOR_ELMS_LAB, 6, 11},
        {MAP_OAKS_LAB, 6, 11},
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sRebuiltRooms); i++)
    {
        if (sRebuiltRooms[i].map == map)
        {
            SetContinueGameWarp(mapGroup, mapNum, -1, sRebuiltRooms[i].x, sRebuiltRooms[i].y);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 8 -> 9. Both Game Corners, Celadon's prize room, the two cafés,
// Goldenrod's Bike Shop and the Safari Zone's main office were rebuilt on
// FireRed's rooms (porting/crystal_art/frlg_town.py). A save made inside one
// continues on its entrance mat (warp 0), as a fresh walk in.
static void MigrateFromFormat8(void)
{
    static const u16 sRebuiltRooms[] = {
        MAP_CELADON_GAME_CORNER, MAP_GOLDENROD_CITY_GAME_CORNER, MAP_CELADON_GAME_CORNER_PRIZE_ROOM,
        MAP_CELADON_CAFE, MAP_OLIVINE_CAFE, MAP_GOLDENROD_CITY_BIKE_SHOP, MAP_SAFARI_ZONE_MAIN_OFFICE,
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sRebuiltRooms); i++)
    {
        if (sRebuiltRooms[i] == map)
        {
            SetContinueGameWarp(mapGroup, mapNum, 0, -1, -1);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 9 -> 10. The Battle Tower's four rooms were rebuilt on Emerald's
// Battle Tower (porting/crystal_art/emerald_battle_tower.py). A save made in
// the lobby (the only room that can be saved in; a challenge put on hold is
// saved there too, in front of the receptionist) continues in front of the
// receptionist, where the lobby's scene picks a held challenge up again.
static void MigrateFromFormat9(void)
{
    static const u16 sRebuiltRooms[] = {
        MAP_BATTLE_TOWER_1F, MAP_BATTLE_TOWER_ELEVATOR, MAP_BATTLE_TOWER_HALLWAY, MAP_BATTLE_TOWER_BATTLE_ROOM,
    };
    u16 map = (u8)gSaveBlock1Ptr->location.mapNum | ((u8)gSaveBlock1Ptr->location.mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sRebuiltRooms); i++)
    {
        if (sRebuiltRooms[i] == map)
        {
            SetContinueGameWarp(MAP_GROUP(BATTLE_TOWER_1F), MAP_NUM(BATTLE_TOWER_1F), -1, 6, 6);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 10 -> 11. Seven work rooms were rebuilt on FireRed's and Emerald's
// rooms (porting/crystal_art/frlg_facility.py). A save made inside one
// continues just inside its way in; in the Underground Path, beside the
// stairs of the half it was made in.
static void MigrateFromFormat10(void)
{
    static const struct { u16 map; s8 x; s8 y; } sFacilityRooms[] = {
        {MAP_ROUTE30_MR_POKEMONS_HOUSE, 7, 9},
        {MAP_RUINS_OF_ALPH_RESEARCH_CENTER, 7, 9},
        {MAP_VIOLET_CITY_EARLS_ACADEMY, 5, 10},
        {MAP_TRAINER_HOUSE_B1F, 3, 2},
        {MAP_SILPH_CO_1F, 8, 20},
        {MAP_POWER_PLANT, 7, 9},
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    if (map == MAP_UNDERGROUND_PATH)
    {
        // Crystal's tunnel: 28 rows, the stairs at its two ends
        if (gSaveBlock1Ptr->pos.y < 14)
            SetContinueGameWarp(mapGroup, mapNum, -1, 3, 3);
        else
            SetContinueGameWarp(mapGroup, mapNum, -1, 4, 25);
        SetContinueGameWarpStatus();
        return;
    }
    for (i = 0; i < ARRAY_COUNT(sFacilityRooms); i++)
    {
        if (sFacilityRooms[i].map == map)
        {
            SetContinueGameWarp(mapGroup, mapNum, -1, sFacilityRooms[i].x, sFacilityRooms[i].y);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 11 -> 12: nine old Johto rooms took Emerald's and FireRed's rooms
// (porting/crystal_art/johto_house.py). A save made inside one of them
// continues on its door mat.
static void MigrateFromFormat11(void)
{
    static const struct { u16 map; s8 x; s8 y; } sJohtoHouses[] = {
        {MAP_VIOLET_CITY_HOUSE1, 4, 8},
        {MAP_VIOLET_CITY_HOUSE2, 4, 8},
        {MAP_ECRUTEAK_ITEMFINDER_HOUSE, 4, 8},
        {MAP_ECRUTEAK_LUGIA_SPEECH_HOUSE, 4, 8},
        {MAP_AZALEA_TOWN_KURTS_HOUSE, 7, 7},
        {MAP_MAHOGANY_MART_1F, 3, 7},
        {MAP_MOUNT_MOON_GIFT_SHOP, 3, 7},
        {MAP_ROUTE_39_BARN, 4, 7},
        {MAP_DANCE_THEATER, 7, 13},
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sJohtoHouses); i++)
    {
        if (sJohtoHouses[i].map == map)
        {
            SetContinueGameWarp(mapGroup, mapNum, -1, sJohtoHouses[i].x, sJohtoHouses[i].y);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 12 -> 13: Ecruteak's Tin Tower entrance, the Wise Trio's room and
// the Dragon Shrine took the rooms of Emerald's Battle Arena
// (porting/crystal_art/johto_house.py). A save made inside one of them
// continues just inside its way in.
static void MigrateFromFormat12(void)
{
    static const struct { u16 map; s8 x; s8 y; } sArenaRooms[] = {
        {MAP_ECRUTEAK_TIN_TOWER_ENTRANCE, 9, 13},
        {MAP_WISE_TRIOS_ROOM, 0, 6},
        {MAP_DRAGON_SHRINE, 7, 12},
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sArenaRooms); i++)
    {
        if (sArenaRooms[i].map == map)
        {
            SetContinueGameWarp(mapGroup, mapNum, -1, sArenaRooms[i].x, sArenaRooms[i].y);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 13 -> 14. The player's house was rebuilt on FireRed's house
// (porting/crystal_art/frlg_house.py). A save made inside it continues at
// the floor's warp 0, as a fresh walk in: downstairs the door mat, in the
// bedroom the top of the stairs (as if just come up them). The bedroom's
// decorations are drawn from their vars on every load, wherever they are.
static void MigrateFromFormat13(void)
{
    static const u16 sRebuiltRooms[] = {
        MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_1F, MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_2F,
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sRebuiltRooms); i++)
    {
        if (sRebuiltRooms[i] == map)
        {
            SetContinueGameWarp(mapGroup, mapNum, 0, -1, -1);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 14 -> 15. The Fast Ship (both decks, the cabins) was rebuilt from
// FireRed's S.S. Anne (porting/crystal_art/frlg_ship.py) and both Magnet
// Train stations moved to Emerald's Cable Car station (emerald_station.py).
// A save made inside one continues in the same part of it: the first row
// whose corner the saved square is at or beyond (x >= fromX, y >= fromY).
// - 1F: the main deck below the sailor at the gangway door; the captain's
//   corridor (Crystal's bottom left corner, reached through B1F only) below
//   the captain's door.
// - B1F: the right leg below the sailor on duty, where a player who has not
//   found his lazy mate yet is kept, beside the right stairs above him; the
//   left leg beside the left stairs; the rest in the corridor.
// - The cabins, three to a map one above the other: just inside the door or
//   on the mat of the cabin the player stood in.
// - The stations: in the hall, above the mat.
static void MigrateFromFormat14(void)
{
    static const struct { u16 map; s8 fromX; s8 fromY; s8 x; s8 y; } sRebuiltShip[] = {
        {MAP_FAST_SHIP_1F, 8, 0, 27, 3},
        {MAP_FAST_SHIP_1F, 0, 10, 3, 18},
        {MAP_FAST_SHIP_1F, 0, 0, 27, 3},
        {MAP_FAST_SHIP_B1F, 30, 7, 35, 5},
        {MAP_FAST_SHIP_B1F, 6, 0, 20, 14},
        {MAP_FAST_SHIP_B1F, 0, 0, 4, 14},
        {MAP_FAST_SHIP_CABINS_NNW_NNE_NE, 0, 22, 2, 28},
        {MAP_FAST_SHIP_CABINS_NNW_NNE_NE, 0, 10, 2, 15},
        {MAP_FAST_SHIP_CABINS_NNW_NNE_NE, 0, 0, 2, 2},
        {MAP_FAST_SHIP_CABINS_SW_SSW_NW, 0, 22, 4, 34},
        {MAP_FAST_SHIP_CABINS_SW_SSW_NW, 0, 10, 4, 20},
        {MAP_FAST_SHIP_CABINS_SW_SSW_NW, 0, 0, 2, 2},
        {MAP_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN, 0, 22, 4, 36},
        {MAP_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN, 0, 10, 4, 21},
        {MAP_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN, 0, 0, 4, 7},
        {MAP_GOLDENROD_CITY_MAGNET_TRAIN_STATION, 0, 0, 8, 10},
        {MAP_SAFFRON_MAGNET_TRAIN_STATION, 0, 0, 8, 10},
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    s16 x = gSaveBlock1Ptr->pos.x;
    s16 y = gSaveBlock1Ptr->pos.y;
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sRebuiltShip); i++)
    {
        if (sRebuiltShip[i].map == map && x >= sRebuiltShip[i].fromX && y >= sRebuiltShip[i].fromY)
        {
            SetContinueGameWarp(mapGroup, mapNum, -1, sRebuiltShip[i].x, sRebuiltShip[i].y);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 15 -> 16. Goldenrod's Radio Tower (1F to 5F) and Lavender's were
// rebuilt with Emerald's Weather Institute
// (porting/crystal_art/emerald_radio_tower.py). The plans are Crystal's, one
// row further down (the back wall is two squares high now), so a save made
// inside continues on the same square one row down. The few squares where
// something solid stands now move one step aside:
// - both receptions: the row above Crystal's counter is the wall behind the
//   clerks now, so that row continues one row up, behind the wall;
// - Goldenrod 1F: a bookshelf in the top left corner;
// - 2F and 4F: the pillar at the studio booth's doorway;
// - 3F: the partition that the card key barrier stands in.
static void MigrateFromFormat15(void)
{
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    s16 x = gSaveBlock1Ptr->pos.x;
    s16 y = gSaveBlock1Ptr->pos.y + 1;

    switch (map)
    {
    case MAP_RADIO_TOWER_1F:
        if (x >= 4 && x <= 13 && y >= 5)
            y = 4;
        if (x <= 1 && y == 2)
            x = 2;
        break;
    case MAP_LAV_RADIO_TOWER_1F:
        if (x >= 4 && x <= 9 && y >= 5)
            y = 4;
        break;
    case MAP_RADIO_TOWER_2F:
    case MAP_RADIO_TOWER_4F:
        if (x == 13 && (y == 4 || y == 5))
            x = 12;
        break;
    case MAP_RADIO_TOWER_3F:
        if (x == 14 && y >= 4 && y <= 6)
            x = 13;
        break;
    case MAP_RADIO_TOWER_5F:
        break;
    default:
        return;
    }
    SetContinueGameWarp(mapGroup, mapNum, -1, x, y);
    SetContinueGameWarpStatus();
}

// Format 16 -> 17: Johto's gyms were redrawn. Mahogany, Ecruteak, Cianwood
// and Blackthorn keep Crystal's floor plan inside Emerald's or FireRed's gym
// walls, which moved every square of the room (porting/crystal_art/
// johto_gym.py); Violet, Azalea and Goldenrod use CrystalDust's rooms
// (crystaldust_gym.py). A save made inside one continues on its entrance
// mat (Blackthorn's upper floor: at the top of its first ladder). Olivine's
// room kept its squares and needs nothing.
static void MigrateFromFormat16(void)
{
    static const u16 sJohtoGyms[] = {
        MAP_VIOLET_CITY_GYM, MAP_AZALEA_TOWN_GYM, MAP_GOLDENROD_CITY_GYM, MAP_ECRUTEAK_GYM,
        MAP_CIANWOOD_GYM, MAP_MAHOGANY_GYM, MAP_BLACKTHORN_GYM_1F, MAP_BLACKTHORN_GYM_2F,
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sJohtoGyms); i++)
    {
        if (sJohtoGyms[i] == map)
        {
            SetContinueGameWarp(mapGroup, mapNum, 0, -1, -1);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 17 -> 18: the National Park's two gates took FireRed's gate rooms
// (porting/crystal_art/frlg_gate.py). A save made inside one continues on its
// mat to the route.
static void MigrateFromFormat17(void)
{
    static const struct { u16 map; s8 x; s8 y; } sParkGates[] = {
        {MAP_ROUTE35_NATIONAL_PARK_GATEHOUSE, 4, 9},
        {MAP_ROUTE36_NATIONAL_PARK_GATEHOUSE, 11, 5},
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sParkGates); i++)
    {
        if (sParkGates[i].map == map)
        {
            SetContinueGameWarp(mapGroup, mapNum, -1, sParkGates[i].x, sParkGates[i].y);
            SetContinueGameWarpStatus();
            return;
        }
    }
}


// Format 18 -> 19: Sprout Tower's three floors took CrystalDust's rooms
// (porting/crystal_art/johto_tower.py). A save made inside continues on the
// same floor, beside the way down.
static void MigrateFromFormat18(void)
{
    static const struct { u16 map; s8 x; s8 y; } sSproutTower[] = {
        {MAP_SPROUT_TOWER_1F, 9, 16},
        {MAP_SPROUT_TOWER_2F, 16, 4},
        {MAP_SPROUT_TOWER_3F, 9, 16},
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sSproutTower); i++)
    {
        if (sSproutTower[i].map == map)
        {
            SetContinueGameWarp(mapGroup, mapNum, -1, sSproutTower[i].x, sSproutTower[i].y);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 19 -> 20: the last small rooms moved to FireRed's rooms
// (porting/crystal_art/small_rooms.py). The Seafoam Gym kept Crystal's floor
// plan inside FireRed's cave wall, one square further right and down: a save
// continues on the same square. The two port passages are FireRed's
// Underground Path rooms: a save continues under the city's door, or beside
// the stairs of the half of the corridor it was made in. The PokéCom
// Center's admin room is FireRed's Cinnabar lab room: a save continues just
// inside its door.
static void MigrateFromFormat19(void)
{
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);
    s16 x = gSaveBlock1Ptr->pos.x;
    s16 y = gSaveBlock1Ptr->pos.y;

    if (map == MAP_SEAFOAM_GYM)
    {
        x += 1;
        y += 1;
    }
    else if (map == MAP_OLIVINE_PORT_PASSAGE || map == MAP_VERMILION_PORT_PASSAGE)
    {
        // Crystal's map: the room on the right (x 13..18), the corridor on
        // the left (x 1..4, y 1..15) with its stairs at (3,2) and (3,14)
        if (x >= 12)
            x = 22, y = 2;
        else if (y < 9)
            x = 3, y = 3;
        else
            x = 4, y = 15;
    }
    else if (map == MAP_GOLDENROD_CITY_POKECOM_CENTER_ADMIN_ROOM)
    {
        x = 7;
        y = 8;
    }
    else
    {
        return;
    }
    SetContinueGameWarp(mapGroup, mapNum, -1, x, y);
    SetContinueGameWarpStatus();
}

// Format 20 -> 21. A gift egg (Elm's Togepi egg) kept its Japanese text marker
// when it hatched, so the Pokemon's name was cut to five letters and drawn in
// the Japanese font ("TOGEP"). The stored name is whole; only the marker is
// wrong. Nothing in this game makes a hatched Pokemon with Japanese text, so
// every one found (party, boxes, Day-Care) gets the game's own language back.
static void FixHatchedLanguage(struct BoxPokemon *boxMon)
{
    u8 language = GAME_LANGUAGE;

    if (GetBoxMonData(boxMon, MON_DATA_SPECIES) == SPECIES_NONE
     || GetBoxMonData(boxMon, MON_DATA_SANITY_IS_BAD_EGG)
     || GetBoxMonData(boxMon, MON_DATA_IS_EGG)
     || GetBoxMonData(boxMon, MON_DATA_LANGUAGE) != LANGUAGE_JAPANESE)
        return;
    SetBoxMonData(boxMon, MON_DATA_LANGUAGE, &language);
}

static void MigrateFromFormat20(void)
{
    u32 i, j;

    for (i = 0; i < PARTY_SIZE; i++)
        FixHatchedLanguage(&gPlayerParty[i].box);
    for (i = 0; i < DAYCARE_MON_COUNT; i++)
        FixHatchedLanguage(&gSaveBlock1Ptr->daycare.mons[i].mon);
    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
        for (j = 0; j < IN_BOX_COUNT; j++)
            FixHatchedLanguage(&gPokemonStoragePtr->boxes[i][j]);
}

// Format 21 -> 22. The Goldenrod Dept. Store's rooftop was rebuilt on
// FireRed's roof (porting/crystal_art/frlg_deptstore.py). A save made on it
// continues at the top of its stairs (warp 0), as a fresh walk up.
static void MigrateFromFormat21(void)
{
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;

    if (((u8)mapNum | ((u8)mapGroup << 8)) == MAP_GOLDENROD_CITY_DEPT_STORE_ROOFTOP)
    {
        SetContinueGameWarp(mapGroup, mapNum, 0, -1, -1);
        SetContinueGameWarpStatus();
    }
}

// Format 22 -> 23. After the boss on the Radio Tower's 5F the director walked
// out by the stairs and, having no hide flag, came back standing on them the
// moment the player took a step: nobody could leave the studio. The script
// now sends him back to his office. A save made with him on the stairs
// continues at the top of those stairs (warp 1), as a fresh walk up, which
// also puts everybody on the floor back where the map has them.
static void MigrateFromFormat22(void)
{
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    const struct ObjectEventTemplate *director = &gSaveBlock1Ptr->objectEventTemplates[0];

    if (((u8)mapNum | ((u8)mapGroup << 8)) == MAP_RADIO_TOWER_5F
     && director->localId == 1 && director->x == 12 && director->y == 1)
    {
        SetContinueGameWarp(mapGroup, mapNum, 1, -1, -1);
        SetContinueGameWarpStatus();
    }
}

// Format 23 -> 24. Raikou and Entei never roamed: the Burned Tower scene set
// Emerald's single roamer loose instead (a Latias on Hoenn's route numbers),
// and nothing listed the two in the Pokédex. The saved roamer now holds the
// two of them, each with the route it is on. A save made after the scene
// gets both set loose as the scene now does, and all three listed as seen.
static void MigrateFromFormat23(void)
{
    ClearRoamerData();
    if (FlagGet(FLAG_RELEASED_THE_BEASTS))
    {
        ReleaseRoamers();
        SetLegendaryBeastsSeen();
    }
}

// Format 24 -> 25. The PC's item storage grew from 50 slots to
// PC_ITEMS_TOTAL_COUNT. The new slots lie in the space of the other players'
// secret bases (item.c GetPCItemSlot), which an older save holds as 19 empty
// bases (zeroes and a name of 0xFF bytes): cleared here so they read as empty
// slots. The 50 slots every save already has stay where they are.
static void MigrateFromFormat24(void)
{
    ClearExtraPCItemSlots();
}

// Format 25 -> 26. Red's house and Copycat's house, both floors of each, use
// the player's house's rooms (porting/crystal_art/kanto_house.py): the old
// small rooms drew their stairs, PC and tables cut off. A position saved in
// an old room names another square of the new one, so a save made inside
// continues at the room's way in: the door mat downstairs (warp 0), the top
// of the stairs upstairs (warp 0).
static void MigrateFromFormat25(void)
{
    static const u16 sRebuilt[] = {
        MAP_REDS_HOUSE_1F, MAP_REDS_HOUSE_2F, MAP_COPYCATS_HOUSE_1F, MAP_COPYCATS_HOUSE_2F,
    };
    s8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u16 here = (u8)mapNum | ((u8)mapGroup << 8);
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sRebuilt); i++)
    {
        if (sRebuilt[i] == here)
        {
            SetContinueGameWarp(mapGroup, mapNum, 0, -1, -1);
            SetContinueGameWarpStatus();
            return;
        }
    }
}

// Format 26 -> 27. The bag grew: see item.c MigrateBagToLargePockets.
static void MigrateFromFormat26(void)
{
    MigrateBagToLargePockets();
}

void MigrateSaveData(void)
{
    if (!CheckSaveBlockMagic())
        return;
    while (gSaveBlock1Ptr->saveFormat < SAVE_FORMAT_VERSION)
    {
        switch (gSaveBlock1Ptr->saveFormat)
        {
        case 0:
            MigrateFromFormat0();
            break;
        case 1:
            MigrateFromFormat1();
            break;
        case 2:
            MigrateFromFormat2();
            break;
        case 3:
            MigrateFromFormat3();
            break;
        case 4:
            MigrateFromFormat4();
            break;
        case 5:
            MigrateFromFormat5();
            break;
        case 6:
            MigrateFromFormat6();
            break;
        case 7:
            MigrateFromFormat7();
            break;
        case 8:
            MigrateFromFormat8();
            break;
        case 9:
            MigrateFromFormat9();
            break;
        case 10:
            MigrateFromFormat10();
            break;
        case 11:
            MigrateFromFormat11();
            break;
        case 12:
            MigrateFromFormat12();
            break;
        case 13:
            MigrateFromFormat13();
            break;
        case 14:
            MigrateFromFormat14();
            break;
        case 15:
            MigrateFromFormat15();
            break;
        case 16:
            MigrateFromFormat16();
            break;
        case 17:
            MigrateFromFormat17();
            break;
        case 18:
            MigrateFromFormat18();
            break;
        case 19:
            MigrateFromFormat19();
            break;
        case 20:
            MigrateFromFormat20();
            break;
        case 21:
            MigrateFromFormat21();
            break;
        case 22:
            MigrateFromFormat22();
            break;
        case 23:
            MigrateFromFormat23();
            break;
        case 24:
            MigrateFromFormat24();
            break;
        case 25:
            MigrateFromFormat25();
            break;
        case 26:
            MigrateFromFormat26();
            break;
        }
        gSaveBlock1Ptr->saveFormat++;
    }
    gSaveBlock1Ptr->gameBuild = GAME_BUILD;
}

bool32 CheckSaveBlockMagic(void)
{
    return gSaveBlock1Ptr->saveBlockMagic == SAVE_BLOCK_MAGIC;
}

static u8 *GetVersionString(u8 *str, u32 version)
{
    u8 major = GET_VER_MAJOR(version);
    u8 minor = GET_VER_MINOR(version);
    u16 patch = GET_VER_PATCH(version);

    *(str++) = CHAR_v;
    str = ConvertIntToDecimalStringN(str, major, STR_CONV_MODE_LEFT_ALIGN, 3);
    *(str++) = CHAR_PERIOD;
    str = ConvertIntToDecimalStringN(str, minor, STR_CONV_MODE_LEFT_ALIGN, 3);
    *(str++) = CHAR_PERIOD;
    str = ConvertIntToDecimalStringN(str, patch, STR_CONV_MODE_LEFT_ALIGN, 4);

    return str;
}

u8 *GetGameVersionString(u8 *str)
{
    return GetVersionString(str, GAME_BUILD);
}

u8 *GetSaveVersionString(u8 *str)
{
    return GetVersionString(str, gSaveBlock1Ptr->gameBuild);
}
