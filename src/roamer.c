#include "global.h"
#include "event_data.h"
#include "field_player_avatar.h"
#include "global.fieldmap.h"
#include "pokedex.h"
#include "pokemon.h"
#include "random.h"
#include "roamer.h"
#include "constants/maps.h"
#include "constants/species.h"

// Raikou and Entei roam Johto's routes as in Crystal
// (pokecrystal engine/overworld/wildmons.asm: InitRoamMons, UpdateRoamMons,
// JumpRoamMons, CheckEncounterRoamMon; data/wild/roammon_maps.asm).
// Unlike Emerald's single roamer, where each one stands is saved.

enum
{
    MAP_GRP = 0, // map group
    MAP_NUM = 1, // map number
};

#define R(map) { MAP_GROUP(map), MAP_NUM(map) }
#define NO_MAP { 0xFF, 0xFF }
#define MAX_ROAM_EXITS 4

struct RoamMap
{
    u8 map[2];
    u8 numExits;
    u8 exits[MAX_ROAM_EXITS][2];
};

// The route a roamer is on, and the routes it can run to from there.
// Routes 40 and 41 are water and are left out, as in Crystal.
static const struct RoamMap sRoamMaps[] =
{
    { R(ROUTE29),  2, { R(ROUTE30),  R(ROUTE46),  NO_MAP,      NO_MAP      } },
    { R(ROUTE30),  2, { R(ROUTE29),  R(ROUTE31),  NO_MAP,      NO_MAP      } },
    { R(ROUTE31),  3, { R(ROUTE30),  R(ROUTE32),  R(ROUTE36),  NO_MAP      } },
    { R(ROUTE32),  3, { R(ROUTE36),  R(ROUTE31),  R(ROUTE33),  NO_MAP      } },
    { R(ROUTE33),  2, { R(ROUTE32),  R(ROUTE34),  NO_MAP,      NO_MAP      } },
    { R(ROUTE34),  2, { R(ROUTE33),  R(ROUTE35),  NO_MAP,      NO_MAP      } },
    { R(ROUTE35),  2, { R(ROUTE34),  R(ROUTE36),  NO_MAP,      NO_MAP      } },
    { R(ROUTE36),  4, { R(ROUTE35),  R(ROUTE31),  R(ROUTE32),  R(ROUTE_37) } },
    { R(ROUTE_37), 3, { R(ROUTE36),  R(ROUTE_38), R(ROUTE_42), NO_MAP      } },
    { R(ROUTE_38), 3, { R(ROUTE_37), R(ROUTE_39), R(ROUTE_42), NO_MAP      } },
    { R(ROUTE_39), 1, { R(ROUTE_38), NO_MAP,      NO_MAP,      NO_MAP      } },
    { R(ROUTE_42), 4, { R(ROUTE_43), R(ROUTE_44), R(ROUTE_37), R(ROUTE_38) } },
    { R(ROUTE_43), 2, { R(ROUTE_42), R(ROUTE_44), NO_MAP,      NO_MAP      } },
    { R(ROUTE_44), 3, { R(ROUTE_42), R(ROUTE_43), R(ROUTE45),  NO_MAP      } },
    { R(ROUTE45),  2, { R(ROUTE_44), R(ROUTE46),  NO_MAP,      NO_MAP      } },
    { R(ROUTE46),  2, { R(ROUTE45),  R(ROUTE29),  NO_MAP,      NO_MAP      } },
};

static const u16 sRoamerSpecies[NUM_ROAMERS] = { SPECIES_RAIKOU, SPECIES_ENTEI };

// Where the two start when they run out of the Burned Tower.
static const u8 sRoamerStartMaps[NUM_ROAMERS][2] = { R(ROUTE_42), R(ROUTE_37) };

// The maps the player has been on: [0] now, [1] before that, [2] before that.
EWRAM_DATA static u8 sLocationHistory[3][2] = {0};
// The roamer in the battle that is starting or running.
EWRAM_DATA static u8 sBattleRoamer = 0;

void ClearRoamerData(void)
{
    memset(&gSaveBlock1Ptr->roamer, 0, sizeof(struct Roamer));
}

void ClearRoamerLocationData(void)
{
    u8 i;

    for (i = 0; i < 3; i++)
    {
        sLocationHistory[i][MAP_GRP] = 0;
        sLocationHistory[i][MAP_NUM] = 0;
    }
}

static bool8 IsRoamerActive(u8 id)
{
    return (gSaveBlock1Ptr->roamer.active >> id) & 1;
}

// Sets both loose. Their stats are made the first time each is met.
void ReleaseRoamers(void)
{
    u8 i;
    struct Roamer *roamer = &gSaveBlock1Ptr->roamer;

    ClearRoamerData();
    for (i = 0; i < NUM_ROAMERS; i++)
    {
        roamer->mons[i].mapGroup = sRoamerStartMaps[i][MAP_GRP];
        roamer->mons[i].mapNum = sRoamerStartMaps[i][MAP_NUM];
        roamer->active |= 1 << i;
    }
}

// The player watched all three run out of the Burned Tower, so the Pokédex
// lists them as seen and its AREA page can follow the two that roam. Crystal
// itself only lists them after the first battle.
void SetLegendaryBeastsSeen(void)
{
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_RAIKOU), FLAG_SET_SEEN);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_ENTEI), FLAG_SET_SEEN);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_SUICUNE), FLAG_SET_SEEN);
}

// special InitRoamer: the Burned Tower scene.
void InitRoamer(void)
{
    ReleaseRoamers();
    SetLegendaryBeastsSeen();
}

void UpdateLocationHistoryForRoamer(void)
{
    sLocationHistory[2][MAP_GRP] = sLocationHistory[1][MAP_GRP];
    sLocationHistory[2][MAP_NUM] = sLocationHistory[1][MAP_NUM];

    sLocationHistory[1][MAP_GRP] = sLocationHistory[0][MAP_GRP];
    sLocationHistory[1][MAP_NUM] = sLocationHistory[0][MAP_NUM];

    sLocationHistory[0][MAP_GRP] = gSaveBlock1Ptr->location.mapGroup;
    sLocationHistory[0][MAP_NUM] = gSaveBlock1Ptr->location.mapNum;
}

// JumpRoamMon: any of the 16 routes.
static void JumpRoamer(struct RoamerMon *mon)
{
    const struct RoamMap *dest = &sRoamMaps[Random() % ARRAY_COUNT(sRoamMaps)];

    mon->mapGroup = dest->map[MAP_GRP];
    mon->mapNum = dest->map[MAP_NUM];
}

// JumpRoamMons: after Fly and on CONTINUE each goes to a route picked at random.
void RoamerMoveToOtherLocationSet(void)
{
    u8 i;

    for (i = 0; i < NUM_ROAMERS; i++)
    {
        if (IsRoamerActive(i))
            JumpRoamer(&gSaveBlock1Ptr->roamer.mons[i]);
    }
}

// UpdateRoamMons .Update: on to a neighbouring route, but never onto the map
// the player was on two maps ago; 1 time in 32 a jump to any route instead.
static void MoveRoamer(struct RoamerMon *mon)
{
    u8 i;
    const struct RoamMap *here = NULL;

    for (i = 0; i < ARRAY_COUNT(sRoamMaps); i++)
    {
        if (sRoamMaps[i].map[MAP_GRP] == mon->mapGroup && sRoamMaps[i].map[MAP_NUM] == mon->mapNum)
        {
            here = &sRoamMaps[i];
            break;
        }
    }
    if (here == NULL)
        return;

    while (1)
    {
        u8 r = Random() & 0x1F;
        const u8 *exit;

        if (r == 0)
        {
            JumpRoamer(mon);
            return;
        }
        r &= 3;
        if (r >= here->numExits)
            continue;
        exit = here->exits[r];
        if (exit[MAP_GRP] == sLocationHistory[2][MAP_GRP] && exit[MAP_NUM] == sLocationHistory[2][MAP_NUM])
            continue;
        mon->mapGroup = exit[MAP_GRP];
        mon->mapNum = exit[MAP_NUM];
        return;
    }
}

// UpdateRoamMons: every time the player walks onto another map or through a
// door, and now and then after a battle.
void RoamerMove(void)
{
    u8 i;

    for (i = 0; i < NUM_ROAMERS; i++)
    {
        if (IsRoamerActive(i))
            MoveRoamer(&gSaveBlock1Ptr->roamer.mons[i]);
    }
}

// BattleEnd_HandleRoamMons, .not_roaming: 1 battle in 16 moves them on.
void RoamerMoveAfterBattle(void)
{
    if ((Random() & 0xF) == 0)
    {
        UpdateLocationHistoryForRoamer();
        RoamerMove();
    }
}

static void CreateRoamerMonInstance(u8 id)
{
    struct Pokemon *mon = &gEnemyParty[0];
    struct Roamer *roamer = &gSaveBlock1Ptr->roamer;
    struct RoamerMon *saved = &roamer->mons[id];

    ZeroEnemyPartyMons();
    if (!((roamer->generated >> id) & 1))
    {
        // First meeting: a wild Pokémon like any other (32: random IVs),
        // remembered from now on.
        CreateMon(mon, sRoamerSpecies[id], ROAMER_LEVEL, 32, FALSE, 0, OT_ID_PLAYER_ID, 0);
        saved->ivs = GetMonData(mon, MON_DATA_IVS);
        saved->personality = GetMonData(mon, MON_DATA_PERSONALITY);
        saved->hp = GetMonData(mon, MON_DATA_MAX_HP);
        roamer->generated |= 1 << id;
    }
    else
    {
        CreateMonWithIVsPersonality(mon, sRoamerSpecies[id], ROAMER_LEVEL, saved->ivs, saved->personality);
        SetMonData(mon, MON_DATA_HP, &saved->hp);
    }
}

// CheckEncounterRoamMon, run once a wild battle has been rolled on land:
// 25 times in 256 it is Raikou's turn and 25 in 256 Entei's, and the battle
// is with that one if it is on this route.
bool8 TryStartRoamerEncounter(void)
{
    u8 r, id;
    const struct RoamerMon *mon;

    if (gSaveBlock1Ptr->roamer.active == 0)
        return FALSE;
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        return FALSE;

    r = Random() & 0xFF;
    if (r >= 100)
        return FALSE;
    r &= 3;
    if (r == 0 || r > NUM_ROAMERS)
        return FALSE;
    id = r - 1;
    if (!IsRoamerActive(id))
        return FALSE;
    mon = &gSaveBlock1Ptr->roamer.mons[id];
    if (mon->mapGroup != (u8)gSaveBlock1Ptr->location.mapGroup || mon->mapNum != (u8)gSaveBlock1Ptr->location.mapNum)
        return FALSE;

    sBattleRoamer = id;
    CreateRoamerMonInstance(id);
    return TRUE;
}

// The roamer keeps the HP it ran away with (not its status, as in Crystal)
// and moves on.
void UpdateRoamerHPStatus(struct Pokemon *mon)
{
    gSaveBlock1Ptr->roamer.mons[sBattleRoamer].hp = GetMonData(mon, MON_DATA_HP);

    UpdateLocationHistoryForRoamer();
    RoamerMove();
}

// Caught or knocked out: gone for good.
void SetRoamerInactive(void)
{
    gSaveBlock1Ptr->roamer.active &= ~(1 << sBattleRoamer);
}

bool8 IsRoamerSpecies(u16 species)
{
    u8 i;

    for (i = 0; i < NUM_ROAMERS; i++)
    {
        if (sRoamerSpecies[i] == species)
            return TRUE;
    }
    return FALSE;
}

// For the Pokédex AREA page. FALSE if this species is not roaming (any more).
bool8 GetRoamerLocation(u16 species, u8 *mapGroup, u8 *mapNum)
{
    u8 i;

    for (i = 0; i < NUM_ROAMERS; i++)
    {
        if (sRoamerSpecies[i] == species && IsRoamerActive(i))
        {
            *mapGroup = gSaveBlock1Ptr->roamer.mons[i].mapGroup;
            *mapNum = gSaveBlock1Ptr->roamer.mons[i].mapNum;
            return TRUE;
        }
    }
    return FALSE;
}
