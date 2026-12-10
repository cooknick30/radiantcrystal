#include "global.h"
#include "bug_catching_contest.h"
#include "day_night.h"
#include "wild_encounter.h"
#include "pokemon.h"
#include "metatile_behavior.h"
#include "fieldmap.h"
#include "fldeff.h"
#include "random.h"
#include "field_player_avatar.h"
#include "event_data.h"
#include "safari_zone.h"
#include "overworld.h"
#include "pokeblock.h"
#include "battle_setup.h"
#include "roamer.h"
#include "rtc.h"
#include "sound.h"
#include "tv.h"
#include "link.h"
#include "script.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/day_night.h"
#include "constants/game_stat.h"
#include "constants/items.h"
#include "constants/layouts.h"
#include "constants/maps.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/weather.h"
#include "clock.h"
#include "crystal_water_fishing.h"
#include "crystal_headbutt_rules.h"
#include "crystal_phone.h"
#include "item.h"
#include "string_util.h"

extern const u8 EventScript_RepelWoreOff[];

#define NUM_FEEBAS_SPOTS    6

// this file's functions
static u16 FeebasRandom(void);
static void FeebasSeedRng(u16 seed);
static bool8 IsWildLevelAllowedByRepel(u8 level);
static u16 FindRepelToOffer(u16 kind);
static void ApplyFluteEncounterRateMod(u32 *encRate);
static void ApplyCleanseTagEncounterRateMod(u32 *encRate);
static void ApplyLongGrassEncounterRateMod(u32 *encRate);
static void ApplyMusicEncounterRateMod(u32 *encRate);
static bool8 TryGetAbilityInfluencedWildMonIndex(const struct WildPokemon *wildMon, u8 type, u8 ability, u8 *monIndex);
static bool8 IsAbilityAllowingEncounter(u8 level);
static u32 GenerateUnownPersonality(u32 otId, bool8 forceShiny);
static u8 CrystalApplyRateModifiers(u8 threshold);
static void CreateWildMon(u16 species, u8 level, bool8 forceShiny);

/* ROUTE29_CANONICAL_RULES_BEGIN */
/*
 * Original Crystal: data/wild/probabilities.asm and macros/data.asm.
 * These pure rules are also compiled by the host-side exhaustive fixtures.
 * The GBA Random() state generator itself is not replaced here.
 */
#define CRYSTAL_ROUTE29_GRASS_RATE (10 * 255 / 100)
#define CRYSTAL_ROUTE29_REJECTED_SLOT 0xFF
#define CRYSTAL_ROUTE29_MUSIC_NORMAL 0
#define CRYSTAL_ROUTE29_MUSIC_DOUBLE 1
#define CRYSTAL_ROUTE29_MUSIC_HALF 2

static const u8 sCrystalRoute29CumulativeSlots[] = {30, 60, 80, 90, 95, 99, 100};
// Matching entries in the existing twelve-slot MORNING/DAY/NIGHT tables.
static const u8 sCrystalRoute29GbaSlots[] = {0, 1, 4, 6, 8, 9, 11};

static u8 CrystalRoute29SlotForByte(u8 sample)
{
    u8 slot;

    if (sample >= 100)
        return CRYSTAL_ROUTE29_REJECTED_SLOT;
    for (slot = 0; slot < 7; slot++)
    {
        if (sample < sCrystalRoute29CumulativeSlots[slot])
            return sCrystalRoute29GbaSlots[slot];
    }
    return CRYSTAL_ROUTE29_REJECTED_SLOT;
}

static u8 CrystalRoute29RateThreshold(u8 musicMode, bool8 cleanseTag)
{
    u8 threshold = CRYSTAL_ROUTE29_GRASS_RATE;

    if (musicMode == CRYSTAL_ROUTE29_MUSIC_DOUBLE)
        threshold <<= 1;
    else if (musicMode == CRYSTAL_ROUTE29_MUSIC_HALF)
        threshold >>= 1;
    // Crystal applies music first, then halves once for any party-held tag.
    if (cleanseTag)
        threshold >>= 1;
    return threshold;
}

static bool8 CrystalRoute29BytePassesRate(u8 sample, u8 threshold)
{
    return sample < threshold;
}

static u8 CrystalRoute29TimeOfDay(u8 hour)
{
    // Original Crystal's encounter periods, independent of visual tinting.
    if (hour < 4 || hour >= 18)
        return TIME_NIGHT;
    if (hour < 10)
        return TIME_MORNING;
    return TIME_DAY;
}
/* ROUTE29_CANONICAL_RULES_END */

static bool8 IsCrystalRoute29Map(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(ROUTE29)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(ROUTE29);
}

// crystal_wild_data.h (generated from pokecrystal) arrives via crystal_water_fishing.h.

static const struct CrystalGrassMap *CrystalFindGrassMap(const struct CrystalGrassMap *table, u8 group, u8 number)
{
    u16 i;
    for (i = 0; table[i].group != 0xFF; i++)
    {
        if (table[i].group == group && table[i].number == number)
            return &table[i];
    }
    return NULL;
}

static bool8 CrystalSwarmActive(const struct CrystalGrassMap *swarm)
{
    switch (swarm->swarm)
    {
    case CRYSTAL_SWARM_DUNSPARCE:
        return CrystalPhoneDunsparceSwarmActive(swarm->group, swarm->number);
    case CRYSTAL_SWARM_YANMA:
        return CrystalPhoneYanmaSwarmActive();
    }
    return FALSE;
}

// _GrassWildmonLookup: an active swarm replaces the whole table, rates included.
static const struct CrystalGrassMap *CrystalCurrentGrassMap(void)
{
    u8 group = gSaveBlock1Ptr->location.mapGroup;
    u8 number = gSaveBlock1Ptr->location.mapNum;
    const struct CrystalGrassMap *swarm = CrystalFindGrassMap(sCrystalSwarmGrassMaps, group, number);

    if (swarm != NULL && CrystalSwarmActive(swarm))
        return swarm;
    return CrystalFindGrassMap(sCrystalGrassMaps, group, number);
}

static bool8 IsCrystalChapterLandMap(void)
{
    return CrystalCurrentGrassMap() != NULL;
}

// FindNest: a map is a nest if the species is in its grass table at any time
// of day or in its surf table. Swarm tables don't count, as in Crystal.
bool8 CrystalMapIsNest(u8 group, u8 number, u16 species)
{
    const struct CrystalGrassMap *grass = CrystalFindGrassMap(sCrystalGrassMaps, group, number);
    const struct CrystalWaterMap *water = CrystalWaterMapData(group, number);
    u8 i, j;

    if (grass != NULL)
    {
        for (i = 0; i < 3; i++)
            for (j = 0; j < CRYSTAL_GRASS_SLOTS; j++)
                if (grass->mons[i][j].species == species)
                    return TRUE;
    }
    if (water != NULL && water->surfRate != 0)
    {
        for (i = 0; i < 3; i++)
            if (water->surfMons[i].species == species)
                return TRUE;
    }
    return FALSE;
}

// Calls mark() for every Crystal map that is a nest of species.
void CrystalForEachNest(u16 species, void (*mark)(u16 group, u16 number))
{
    u16 i;

    for (i = 0; sCrystalWaterMaps[i].group != 0xFF; i++)
    {
        if (CrystalMapIsNest(sCrystalWaterMaps[i].group, sCrystalWaterMaps[i].number, species))
            mark(sCrystalWaterMaps[i].group, sCrystalWaterMaps[i].number);
    }
    // Grass maps with no water entry (Crystal maps without a fishing group).
    for (i = 0; sCrystalGrassMaps[i].group != 0xFF; i++)
    {
        if (CrystalWaterMapData(sCrystalGrassMaps[i].group, sCrystalGrassMaps[i].number) == NULL
         && CrystalMapIsNest(sCrystalGrassMaps[i].group, sCrystalGrassMaps[i].number, species))
            mark(sCrystalGrassMaps[i].group, sCrystalGrassMaps[i].number);
    }
}

// TRUE for maps whose encounters come from Crystal's tables, not the JSON.
bool8 CrystalMapHasEncounterData(u8 group, u8 number)
{
    return CrystalFindGrassMap(sCrystalGrassMaps, group, number) != NULL
        || CrystalWaterMapData(group, number) != NULL;
}

bool8 CrystalIsWhitneyLandMap(void)
{
    return (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(ILEX_FOREST)
         && gSaveBlock1Ptr->location.mapNum == MAP_NUM(ILEX_FOREST))
        || (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(ROUTE34)
         && gSaveBlock1Ptr->location.mapNum == MAP_NUM(ROUTE34));
}

static bool8 CrystalLandTileHasEncounters(u8 behavior)
{
    const struct CrystalGrassMap *grass = CrystalCurrentGrassMap();

    // CanEncounterWildMon: CAVE and DUNGEON maps (Ilex Forest included) roll on
    // every walkable non-ice tile; other maps only in grass.
    // Warps/coordinate scripts take precedence in the field input dispatcher.
    if (grass != NULL && (grass->flags & CRYSTAL_GRASS_CAVE))
        return !MetatileBehavior_IsSurfableWaterOrUnderwater(behavior)
            && !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING)
            && !MetatileBehavior_IsIce(behavior);
    return MetatileBehavior_IsLandWildEncounter(behavior);
}

static u8 CrystalChapterAdjustedLandThreshold(u8 threshold, u8 musicMode, bool8 cleanseTag)
{
    if (musicMode == CRYSTAL_ROUTE29_MUSIC_DOUBLE)
        threshold <<= 1;
    else if (musicMode == CRYSTAL_ROUTE29_MUSIC_HALF)
        threshold >>= 1;
    if (cleanseTag)
        threshold >>= 1;
    return threshold;
}

// GrassMonProbTable: 30/30/20/10/5/4/1, rejecting bytes 100..255.
static u8 ChooseCrystalGrassSlot(void)
{
    u8 sample, slot;

    do
    {
        sample = Random();
    } while (sample >= 100);
    for (slot = 0; slot < CRYSTAL_GRASS_SLOTS - 1; slot++)
    {
        if (sample < sCrystalRoute29CumulativeSlots[slot])
            break;
    }
    return slot;
}

static bool8 CrystalRoute29EncounterRateTest(void)
{
    u8 i;
    u8 musicMode = CRYSTAL_ROUTE29_MUSIC_NORMAL;
    bool8 cleanseTag = FALSE;

    switch (GetCurrentMapMusic())
    {
    case MUS_POKEMON_MARCH:
    case MUS_UNOWN_RADIO:
        musicMode = CRYSTAL_ROUTE29_MUSIC_DOUBLE;
        break;
    case MUS_POKEMON_LULLABY:
        musicMode = CRYSTAL_ROUTE29_MUSIC_HALF;
        break;
    }
    for (i = 0; i < gPlayerPartyCount; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM) == ITEM_CLEANSE_TAG)
        {
            cleanseTag = TRUE;
            break;
        }
    }
    return CrystalRoute29BytePassesRate((u8)Random(), CrystalRoute29RateThreshold(musicMode, cleanseTag));
}

static bool8 CrystalChapterLandRateTest(void)
{
    const struct CrystalGrassMap *grass = CrystalCurrentGrassMap();
    u8 threshold;

    if (IsCrystalRoute29Map() && grass != NULL && grass->swarm == CRYSTAL_SWARM_NONE)
        return CrystalRoute29EncounterRateTest();
    if (grass == NULL)
        return FALSE;
    RtcCalcLocalTime();
    threshold = grass->rates[CrystalRoute29TimeOfDay(gLocalTime.hours)];
    threshold = CrystalApplyRateModifiers(threshold);
    return (u8)Random() < threshold;
}

/* ROUTE29_REPEL_RULE_BEGIN */
static bool8 CrystalRoute29LevelAllowedByRepel(u8 wildLevel)
{
    u8 i;

    if (!VarGet(VAR_REPEL_STEP_COUNT))
        return TRUE;
    // Crystal uses the first party entry with HP, without a separate egg test.
    for (i = 0; i < gPlayerPartyCount; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_HP))
            return wildLevel >= GetMonData(&gPlayerParty[i], MON_DATA_LEVEL);
    }
    // No conscious party is not a legal walking state; do not read past it.
    return FALSE;
}
/* ROUTE29_REPEL_RULE_END */

static u8 CrystalApplyRateModifiers(u8 threshold)
{
    u8 i, musicMode = CRYSTAL_ROUTE29_MUSIC_NORMAL;
    bool8 cleanseTag = FALSE;

    switch (GetCurrentMapMusic())
    {
    case MUS_POKEMON_MARCH:
    case MUS_UNOWN_RADIO:
        musicMode = CRYSTAL_ROUTE29_MUSIC_DOUBLE;
        break;
    case MUS_POKEMON_LULLABY:
        musicMode = CRYSTAL_ROUTE29_MUSIC_HALF;
        break;
    }
    for (i = 0; i < gPlayerPartyCount; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM) == ITEM_CLEANSE_TAG)
        {
            cleanseTag = TRUE;
            break;
        }
    }
    return CrystalChapterAdjustedLandThreshold(threshold, musicMode, cleanseTag);
}

/* BUG_CONTEST_RULES_BEGIN: engine/overworld/events.asm */
// TryWildEncounter_BugContest: 40% in super tall grass, 20% elsewhere.
static bool8 CrystalBugContestRateTest(u8 behavior)
{
    u8 threshold = MetatileBehavior_IsLongGrass(behavior) ? (40 * 255 / 100) : (20 * 255 / 100);
    return (u8)Random() < CrystalApplyRateModifiers(threshold);
}

// ChooseWildEncounter_BugContest: weights out of 100 from ContestMons, then a
// level from min to max inclusive.
static void CrystalBugContestChooseMon(u16 *species, u8 *level)
{
    const struct CrystalContestMon *mon = sCrystalContestMons;
    u8 roll, range;

    do
    {
        roll = Random();
    } while (roll >= 200);
    roll >>= 1;
    while (mon->weight != 0xFF && roll >= mon->weight)
    {
        roll -= mon->weight;
        mon++;
    }
    *species = mon->species;
    range = mon->maxLevel - mon->minLevel;
    if (range == 0)
        *level = mon->minLevel;
    else
        *level = mon->minLevel + Random() % (range + 1);
}
/* BUG_CONTEST_RULES_END */

static bool8 CrystalBugContestEncounter(u8 behavior, bool8 sweetScent)
{
    u16 species;
    u8 level;

    if (!sweetScent && !CrystalBugContestRateTest(behavior))
        return FALSE;
    CrystalBugContestChooseMon(&species, &level);
    if (!sweetScent && !CrystalRoute29LevelAllowedByRepel(level))
        return FALSE;
    CreateWildMon(species, level, FALSE);
    BattleSetup_StartWildBattle(0); // routes to the contest battle while it runs
    return TRUE;
}

static bool8 CrystalIsRockSmashMap(void)
{
    u8 i;
    for (i = 0; sCrystalRockSmashMaps[i].group != 0xFF; i++)
    {
        if (sCrystalRockSmashMaps[i].group == gSaveBlock1Ptr->location.mapGroup
         && sCrystalRockSmashMaps[i].number == gSaveBlock1Ptr->location.mapNum)
            return TRUE;
    }
    return FALSE;
}

// EWRAM vars
EWRAM_DATA static u8 sWildEncountersDisabled = 0;
EWRAM_DATA static struct CrystalWaterMon sCrystalPreparedFish = {0};
EWRAM_DATA static bool8 sCrystalFishReady = FALSE;

bool8 CrystalFishingMapIsScoped(void)
{
    return CrystalWaterMapData(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum) != NULL;
}

u8 CrystalPrepareFishingEncounter(u8 rod)
{
    const struct CrystalWaterMap *map = CrystalWaterMapData(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
    u8 result;
    sCrystalFishReady = FALSE;
    if (map == NULL)
        return CRYSTAL_FISH_UNSUPPORTED;
    DoTimeBasedEvents();
    RtcCalcLocalTime();
    result = CrystalSelectFishingEncounter(map, rod, gLocalTime.hours, TRUE,
                    CrystalPhoneGetFishingSwarm(), Random, &sCrystalPreparedFish);
    sCrystalFishReady = result == CRYSTAL_FISH_BITE;
    return result;
}

static bool8 CrystalSurfEncounterRateTest(const struct CrystalWaterMap *map)
{
    u8 i, musicMode = 0;
    bool8 cleanseTag = FALSE;
    switch (GetCurrentMapMusic())
    {
    case MUS_POKEMON_MARCH:
    case MUS_UNOWN_RADIO:
        musicMode = 1;
        break;
    case MUS_POKEMON_LULLABY:
        musicMode = 2;
        break;
    }
    for (i = 0; i < gPlayerPartyCount; i++)
        if (GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM) == ITEM_CLEANSE_TAG)
            cleanseTag = TRUE;
    return CrystalSurfRatePasses(map, (u8)Random(), musicMode, cleanseTag);
}
EWRAM_DATA static u32 sFeebasRngValue = 0;

#include "data/wild_encounters.h"

//Special Feebas-related data.
const struct WildPokemon gWildFeebasRoute119Data = {20, 25, SPECIES_FEEBAS};

const u16 gRoute119WaterTileData[] =
{
    0, 0x2D, 0,
    0x2E, 0x5B, 0x83,
    0x5C, 0x8B, 0x12A,
};

// code
void DisableWildEncounters(bool8 disabled)
{
    sWildEncountersDisabled = disabled;
}

static u16 GetRoute119WaterTileNum(s16 x, s16 y, u8 section)
{
    u16 xCur;
    u16 yCur;
    u16 yMin = gRoute119WaterTileData[section * 3 + 0];
    u16 yMax = gRoute119WaterTileData[section * 3 + 1];
    u16 tileNum = gRoute119WaterTileData[section * 3 + 2];

    for (yCur = yMin; yCur <= yMax; yCur++)
    {
        for (xCur = 0; xCur < gMapHeader.mapLayout->width; xCur++)
        {
            u8 tileBehaviorId = MapGridGetMetatileBehaviorAt(xCur + 7, yCur + 7);
            if (MetatileBehavior_IsSurfableAndNotWaterfall(tileBehaviorId) == TRUE)
            {
                tileNum++;
                if (x == xCur && y == yCur)
                    return tileNum;
            }
        }
    }
    return tileNum + 1;
}

static bool8 CheckFeebas(void)
{
    u8 i;
    u16 feebasSpots[NUM_FEEBAS_SPOTS];
    s16 x;
    s16 y;
    u8 route119Section = 0;
    u16 waterTileNum;

    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(ROUTE119)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(ROUTE119))
    {
        GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
        x -= 7;
        y -= 7;

        if (y >= gRoute119WaterTileData[3 * 0 + 0] && y <= gRoute119WaterTileData[3 * 0 + 1])
            route119Section = 0;
        if (y >= gRoute119WaterTileData[3 * 1 + 0] && y <= gRoute119WaterTileData[3 * 1 + 1])
            route119Section = 1;
        if (y >= gRoute119WaterTileData[3 * 2 + 0] && y <= gRoute119WaterTileData[3 * 2 + 1])
            route119Section = 2;

        if (Random() % 100 > 49) // 50% chance of encountering Feebas
            return FALSE;

        FeebasSeedRng(gSaveBlock1Ptr->easyChatPairs[0].unk2);
        for (i = 0; i != NUM_FEEBAS_SPOTS;)
        {
            feebasSpots[i] = FeebasRandom() % 447;
            if (feebasSpots[i] == 0)
                feebasSpots[i] = 447;
            if (feebasSpots[i] < 1 || feebasSpots[i] >= 4)
                i++;
        }
        waterTileNum = GetRoute119WaterTileNum(x, y, route119Section);
        for (i = 0; i < NUM_FEEBAS_SPOTS; i++)
        {
            if (waterTileNum == feebasSpots[i])
                return TRUE;
        }
    }
    return FALSE;
}

static u16 FeebasRandom(void)
{
    sFeebasRngValue = ISO_RANDOMIZE2(sFeebasRngValue);
    return sFeebasRngValue >> 16;
}

static void FeebasSeedRng(u16 seed)
{
    sFeebasRngValue = seed;
}

u8 ChooseWildMonIndex_Land(void)
{
    u8 rand = Random() % ENCOUNTER_CHANCE_LAND_MONS_TOTAL;

    if (rand < ENCOUNTER_CHANCE_LAND_MONS_SLOT_0)
        return 0;
    else if (rand >= ENCOUNTER_CHANCE_LAND_MONS_SLOT_0 && rand < ENCOUNTER_CHANCE_LAND_MONS_SLOT_1)
        return 1;
    else if (rand >= ENCOUNTER_CHANCE_LAND_MONS_SLOT_1 && rand < ENCOUNTER_CHANCE_LAND_MONS_SLOT_2)
        return 2;
    else if (rand >= ENCOUNTER_CHANCE_LAND_MONS_SLOT_2 && rand < ENCOUNTER_CHANCE_LAND_MONS_SLOT_3)
        return 3;
    else if (rand >= ENCOUNTER_CHANCE_LAND_MONS_SLOT_3 && rand < ENCOUNTER_CHANCE_LAND_MONS_SLOT_4)
        return 4;
    else if (rand >= ENCOUNTER_CHANCE_LAND_MONS_SLOT_4 && rand < ENCOUNTER_CHANCE_LAND_MONS_SLOT_5)
        return 5;
    else if (rand >= ENCOUNTER_CHANCE_LAND_MONS_SLOT_5 && rand < ENCOUNTER_CHANCE_LAND_MONS_SLOT_6)
        return 6;
    else if (rand >= ENCOUNTER_CHANCE_LAND_MONS_SLOT_6 && rand < ENCOUNTER_CHANCE_LAND_MONS_SLOT_7)
        return 7;
    else if (rand >= ENCOUNTER_CHANCE_LAND_MONS_SLOT_7 && rand < ENCOUNTER_CHANCE_LAND_MONS_SLOT_8)
        return 8;
    else if (rand >= ENCOUNTER_CHANCE_LAND_MONS_SLOT_8 && rand < ENCOUNTER_CHANCE_LAND_MONS_SLOT_9)
        return 9;
    else if (rand == ENCOUNTER_CHANCE_LAND_MONS_SLOT_9)
        return 10;
    else
        return 11;
}

static u8 ChooseWildMonIndex_WaterRock(void)
{
    u8 rand = Random() % ENCOUNTER_CHANCE_WATER_MONS_TOTAL;

    if (rand < ENCOUNTER_CHANCE_WATER_MONS_SLOT_0)
        return 0;
    else if (rand >= ENCOUNTER_CHANCE_WATER_MONS_SLOT_0 && rand < ENCOUNTER_CHANCE_WATER_MONS_SLOT_1)
        return 1;
    else if (rand >= ENCOUNTER_CHANCE_WATER_MONS_SLOT_1 && rand < ENCOUNTER_CHANCE_WATER_MONS_SLOT_2)
        return 2;
    else if (rand >= ENCOUNTER_CHANCE_WATER_MONS_SLOT_2 && rand < ENCOUNTER_CHANCE_WATER_MONS_SLOT_3)
        return 3;
    else
        return 4;
}

static u8 ChooseWildMonIndex_Fishing(u8 rod)
{
    u8 wildMonIndex = 0;
    u8 rand = Random() % max(max(ENCOUNTER_CHANCE_FISHING_MONS_OLD_ROD_TOTAL, ENCOUNTER_CHANCE_FISHING_MONS_GOOD_ROD_TOTAL),
                             ENCOUNTER_CHANCE_FISHING_MONS_SUPER_ROD_TOTAL);

    switch (rod)
    {
    case OLD_ROD:
        if (rand < ENCOUNTER_CHANCE_FISHING_MONS_OLD_ROD_SLOT_0)
            wildMonIndex = 0;
        else
            wildMonIndex = 1;
        break;
    case GOOD_ROD:
        if (rand < ENCOUNTER_CHANCE_FISHING_MONS_GOOD_ROD_SLOT_2)
            wildMonIndex = 2;
        if (rand >= ENCOUNTER_CHANCE_FISHING_MONS_GOOD_ROD_SLOT_2 && rand < ENCOUNTER_CHANCE_FISHING_MONS_GOOD_ROD_SLOT_3)
            wildMonIndex = 3;
        if (rand >= ENCOUNTER_CHANCE_FISHING_MONS_GOOD_ROD_SLOT_3 && rand < ENCOUNTER_CHANCE_FISHING_MONS_GOOD_ROD_SLOT_4)
            wildMonIndex = 4;
        break;
    case SUPER_ROD:
        if (rand < ENCOUNTER_CHANCE_FISHING_MONS_SUPER_ROD_SLOT_5)
            wildMonIndex = 5;
        if (rand >= ENCOUNTER_CHANCE_FISHING_MONS_SUPER_ROD_SLOT_5 && rand < ENCOUNTER_CHANCE_FISHING_MONS_SUPER_ROD_SLOT_6)
            wildMonIndex = 6;
        if (rand >= ENCOUNTER_CHANCE_FISHING_MONS_SUPER_ROD_SLOT_6 && rand < ENCOUNTER_CHANCE_FISHING_MONS_SUPER_ROD_SLOT_7)
            wildMonIndex = 7;
        if (rand >= ENCOUNTER_CHANCE_FISHING_MONS_SUPER_ROD_SLOT_7 && rand < ENCOUNTER_CHANCE_FISHING_MONS_SUPER_ROD_SLOT_8)
            wildMonIndex = 8;
        if (rand == ENCOUNTER_CHANCE_FISHING_MONS_SUPER_ROD_SLOT_8)
            wildMonIndex = 9;
        break;
    }
    return wildMonIndex;
}

static u8 ChooseWildMonIndex_Tree(bool32 isRare)
{
    u8 wildMonIndex = 0;
    u8 rand = Random() % ENCOUNTER_CHANCE_HEADBUTT_MONS_COMMON_TOTAL;

    if (rand < ENCOUNTER_CHANCE_HEADBUTT_MONS_COMMON_SLOT_0)
        wildMonIndex = 0;
    else if (rand >= ENCOUNTER_CHANCE_HEADBUTT_MONS_COMMON_SLOT_0 && rand < ENCOUNTER_CHANCE_HEADBUTT_MONS_COMMON_SLOT_1)
        wildMonIndex = 1;
    else if (rand >= ENCOUNTER_CHANCE_HEADBUTT_MONS_COMMON_SLOT_1 && rand < ENCOUNTER_CHANCE_HEADBUTT_MONS_COMMON_SLOT_2)
        wildMonIndex = 2;
    else if (rand >= ENCOUNTER_CHANCE_HEADBUTT_MONS_COMMON_SLOT_2 && rand < ENCOUNTER_CHANCE_HEADBUTT_MONS_COMMON_SLOT_3)
        wildMonIndex = 3;
    else if (rand >= ENCOUNTER_CHANCE_HEADBUTT_MONS_COMMON_SLOT_3 && rand < ENCOUNTER_CHANCE_HEADBUTT_MONS_COMMON_SLOT_4)
        wildMonIndex = 4;
    else
        wildMonIndex = 5;
    
    if (isRare)
    {
        wildMonIndex += 6;
    }
    
    return wildMonIndex;
}

static u8 ChooseWildMonLevel(const struct WildPokemon *wildPokemon)
{
    return ChooseWildMonLevelWithAbility(wildPokemon, TRUE);
}

u8 ChooseWildMonLevelWithAbility(const struct WildPokemon *wildPokemon, bool8 useAbility)
{
    u8 min;
    u8 max;
    u8 range;
    u8 rand;

    // Make sure minimum level is less than maximum level
    if (wildPokemon->maxLevel >= wildPokemon->minLevel)
    {
        min = wildPokemon->minLevel;
        max = wildPokemon->maxLevel;
    }
    else
    {
        min = wildPokemon->maxLevel;
        max = wildPokemon->minLevel;
    }
    range = max - min + 1;
    rand = Random() % range;

    // check ability for max level mon
    if (useAbility && !GetMonData(&gPlayerParty[0], MON_DATA_SANITY_IS_EGG))
    {
        u8 ability = GetMonAbility(&gPlayerParty[0]);
        if (ability == ABILITY_HUSTLE || ability == ABILITY_VITAL_SPIRIT || ability == ABILITY_PRESSURE)
        {
            if (Random() % 2 == 0)
                return max;

            if (rand != 0)
                rand--;
        }
    }

    return min + rand;
}

static u16 GetCurrentMapWildMonHeaderId(void)
{
    u16 i;

    for (i = 0; ; i++)
    {
        const struct WildPokemonHeader *wildHeader = &gWildMonHeaders[i];
        if (wildHeader->mapGroup == 0xFF)
            break;

        if (gWildMonHeaders[i].mapGroup == gSaveBlock1Ptr->location.mapGroup &&
            gWildMonHeaders[i].mapNum == gSaveBlock1Ptr->location.mapNum)
        {
            if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(ALTERING_CAVE) &&
                gSaveBlock1Ptr->location.mapNum == MAP_NUM(ALTERING_CAVE))
            {
                u16 alteringCaveId = VarGet(VAR_ALTERING_CAVE_WILD_SET);
                if (alteringCaveId > 8)
                    alteringCaveId = 0;

                i += alteringCaveId;
            }

            return i;
        }
    }

    return -1;
}

static u8 PickWildMonNature(void)
{
    u8 i;
    u8 j;
    struct Pokeblock *safariPokeblock;
    u8 natures[NUM_NATURES];

    if (GetSafariZoneFlag() == TRUE && Random() % 100 < 80)
    {
        safariPokeblock = SafariZoneGetActivePokeblock();
        if (safariPokeblock != NULL)
        {
            for (i = 0; i < NUM_NATURES; i++)
                natures[i] = i;
            for (i = 0; i < NUM_NATURES - 1; i++)
            {
                for (j = i + 1; j < NUM_NATURES; j++)
                {
                    if (Random() & 1)
                    {
                        u8 temp;
                        SWAP(natures[i], natures[j], temp);
                    }
                }
            }
            for (i = 0; i < NUM_NATURES; i++)
            {
                if (PokeblockGetGain(natures[i], safariPokeblock) > 0)
                    return natures[i];
            }
        }
    }
    // check synchronize for a pokemon with the same ability
    if (!GetMonData(&gPlayerParty[0], MON_DATA_SANITY_IS_EGG)
        && GetMonAbility(&gPlayerParty[0]) == ABILITY_SYNCHRONIZE
        && Random() % 2 == 0)
    {
        return GetMonData(&gPlayerParty[0], MON_DATA_PERSONALITY) % NUM_NATURES;
    }

    // random nature
    return Random() % NUM_NATURES;
}

static void CreateWildMon(u16 species, u8 level, bool8 forceShiny)
{
    u32 personality;
    bool32 checkCuteCharm;

    ZeroEnemyPartyMons();
    checkCuteCharm = TRUE;

    switch (gBaseStats[species].genderRatio)
    {
    case MON_MALE:
    case MON_FEMALE:
    case MON_GENDERLESS:
        checkCuteCharm = FALSE;
        break;
    }

    if (species != SPECIES_UNOWN)
    {
        if (checkCuteCharm
            && !GetMonData(&gPlayerParty[0], MON_DATA_SANITY_IS_EGG)
            && GetMonAbility(&gPlayerParty[0]) == ABILITY_CUTE_CHARM
            && Random() % 3 != 0)
        {
            u16 leadingMonSpecies = GetMonData(&gPlayerParty[0], MON_DATA_SPECIES);
            u32 leadingMonPersonality = GetMonData(&gPlayerParty[0], MON_DATA_PERSONALITY);
            u8 gender = GetGenderFromSpeciesAndPersonality(leadingMonSpecies, leadingMonPersonality);

            // misses mon is genderless check, although no genderless mon can have cute charm as ability
            if (gender == MON_FEMALE)
                gender = MON_MALE;
            else
                gender = MON_FEMALE;

            CreateMonWithGenderNatureLetter(&gEnemyParty[0], species, level, 32, gender, PickWildMonNature(), 0, forceShiny);
            // This path creates with a fixed personality, which skips the
            // shiny roll in CreateBoxMon: roll here instead.
            if (forceShiny || RollEncounterShiny())
                MakeMonCrystalShiny(&gEnemyParty[0]);
            return;
        }
        
        CreateMonWithNature(&gEnemyParty[0], species, level, 32, PickWildMonNature(), forceShiny);
    }
    else
    {
        // Decide shininess before the letter: a personality that is already
        // shiny keeps its letter when the shiny DVs are written.
        if (!forceShiny && RollEncounterShiny())
            forceShiny = TRUE;
        personality = GenerateUnownPersonality(T1_READ_32(gSaveBlock2Ptr->playerTrainerId), forceShiny);
        CreateMon(&gEnemyParty[0], species, level, 32, TRUE, personality, OT_ID_PLAYER_ID, 0);
        if (!forceShiny && IsMonShiny(&gEnemyParty[0]))
        {
            // Crystal's own 1-in-8192 DV roll came up shiny, which rewrote the
            // personality and with it the letter: make it again around a
            // personality that is already shiny.
            forceShiny = TRUE;
            personality = GenerateUnownPersonality(T1_READ_32(gSaveBlock2Ptr->playerTrainerId), TRUE);
            CreateMon(&gEnemyParty[0], species, level, 32, TRUE, personality, OT_ID_PLAYER_ID, 0);
        }
        if (forceShiny)
            MakeMonCrystalShiny(&gEnemyParty[0]);
    }
}

static u32 GenerateUnownPersonality(u32 otId, bool8 forceShiny)
{
    u8 letter;
    u32 personality;
    bool8 allowedUnownLetters[28] = {FALSE};

    if (FlagGet(FLAG_SOLVED_KABUTO_PUZZLE) || FlagGet(FLAG_ENGINE_UNLOCKED_UNOWNS_A_TO_K))
    {
        // Allow A-K
        memset(&allowedUnownLetters[0], TRUE, 11);
    }

    if (FlagGet(FLAG_SOLVED_OMANYTE_PUZZLE) || FlagGet(FLAG_ENGINE_UNLOCKED_UNOWNS_L_TO_R))
    {
        // Allow L-R
        memset(&allowedUnownLetters[11], TRUE, 7);
    }

    if (FlagGet(FLAG_SOLVED_AERODACTYL_PUZZLE) || FlagGet(FLAG_ENGINE_UNLOCKED_UNOWNS_S_TO_W))
    {
        // Allow S-W
        memset(&allowedUnownLetters[18], TRUE, 5);
    }

    if (FlagGet(FLAG_SOLVED_HOOH_PUZZLE) || FlagGet(FLAG_ENGINE_UNLOCKED_UNOWNS_X_TO_Z))
    {
        // Allow X-Z
        memset(&allowedUnownLetters[23], TRUE, 3);
    }
    // TODO: ? and !
    // Crystal's puzzles set the ENGINE_UNLOCKED_UNOWNS_* flags; never loop forever.
    for (letter = 0; letter < 26 && !allowedUnownLetters[letter]; letter++)
        ;
    if (letter == 26)
        allowedUnownLetters[0] = TRUE;

    do
    {
        personality = GenerateMonPersonality(otId, forceShiny);
        letter = GetUnownLetterByPersonalityLoByte(personality);
    } while (!allowedUnownLetters[letter]);
    return personality;
}

u8 GetUnownLetterByPersonalityLoByte(u32 personality)
{
    return (((personality & 0x3000000) >> 18) | ((personality & 0x30000) >> 12) | ((personality & 0x300) >> 6) | (personality & 0x3)) % 0x1C;
}

enum
{
    WILD_AREA_LAND,
    WILD_AREA_WATER,
    WILD_AREA_ROCKS,
    WILD_AREA_FISHING,
    WILD_AREA_TREE,
};

#define WILD_CHECK_REPEL    0x1
#define WILD_CHECK_KEEN_EYE 0x2

static bool8 TryGenerateWildMon(const struct WildPokemonInfo *wildMonInfo, u8 area, u8 flags)
{
    u8 timeOfDay;
    u8 wildMonIndex = 0;
    u8 level;
    u16 species;

    if (area == WILD_AREA_WATER && CrystalFishingMapIsScoped())
    {
        struct CrystalWaterMon mon;
        const struct CrystalWaterMap *map = CrystalWaterMapData(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
        if (!CrystalSelectSurfEncounter(map, Random, &mon))
            return FALSE;
        if ((flags & WILD_CHECK_REPEL) && !CrystalRoute29LevelAllowedByRepel(mon.level))
            return FALSE;
        CreateWildMon(mon.species, mon.level, FALSE);
        return TRUE;
    }

    RtcCalcLocalTime();
    timeOfDay = GetCurrentTimeOfDay();

    if (area == WILD_AREA_LAND && IsCrystalChapterLandMap())
    {
        const struct CrystalGrassMap *grass = CrystalCurrentGrassMap();
        u8 slot;
        timeOfDay = CrystalRoute29TimeOfDay(gLocalTime.hours);
        slot = ChooseCrystalGrassSlot();
        // Crystal grass levels are fixed; do not consume an extra level roll.
        level = grass->mons[timeOfDay][slot].level;
        species = grass->mons[timeOfDay][slot].species;
        if (flags & WILD_CHECK_REPEL && !CrystalRoute29LevelAllowedByRepel(level))
            return FALSE;
        // ChooseWildEncounter: no Unown until a Ruins puzzle is solved.
        if (species == SPECIES_UNOWN && !FlagGet(FLAG_MADE_UNOWN_APPEAR_IN_RUINS))
            return FALSE;
        CreateWildMon(species, level, FALSE);
        return TRUE;
    }

    switch (area)
    {
    case WILD_AREA_LAND:
        if (TryGetAbilityInfluencedWildMonIndex(wildMonInfo->wildPokemon[timeOfDay], TYPE_STEEL, ABILITY_MAGNET_PULL, &wildMonIndex))
            break;
        if (TryGetAbilityInfluencedWildMonIndex(wildMonInfo->wildPokemon[timeOfDay], TYPE_ELECTRIC, ABILITY_STATIC, &wildMonIndex))
            break;

        wildMonIndex = ChooseWildMonIndex_Land();
        break;
    case WILD_AREA_WATER:
        if (TryGetAbilityInfluencedWildMonIndex(wildMonInfo->wildPokemon[timeOfDay], TYPE_ELECTRIC, ABILITY_STATIC, &wildMonIndex))
            break;

        wildMonIndex = ChooseWildMonIndex_WaterRock();
        break;
    case WILD_AREA_ROCKS:
        wildMonIndex = ChooseWildMonIndex_WaterRock();
        break;
    }

    level = ChooseWildMonLevel(&wildMonInfo->wildPokemon[timeOfDay][wildMonIndex]);
    if (flags & WILD_CHECK_REPEL && !IsWildLevelAllowedByRepel(level))
        return FALSE;
    
    if (gMapHeader.mapLayoutId != LAYOUT_BATTLE_FRONTIER_BATTLE_PIKE_ROOM_WILD_MONS && flags & WILD_CHECK_KEEN_EYE && !IsAbilityAllowingEncounter(level))
        return FALSE;
    
    species = wildMonInfo->wildPokemon[timeOfDay][wildMonIndex].species;
    if (species == SPECIES_UNOWN && !FlagGet(FLAG_MADE_UNOWN_APPEAR_IN_RUINS))
        return FALSE;

    CreateWildMon(species, level, FALSE);
    return TRUE;
}

static u16 GenerateFishingWildMon(const struct WildPokemonInfo *wildMonInfo, u8 rod)
{
    u8 timeOfDay;
    u8 wildMonIndex;
    u8 level;

    RtcCalcLocalTime();
    timeOfDay = GetCurrentTimeOfDay();

    wildMonIndex = ChooseWildMonIndex_Fishing(rod);
    level = ChooseWildMonLevel(&wildMonInfo->wildPokemon[timeOfDay][wildMonIndex]);

    CreateWildMon(wildMonInfo->wildPokemon[timeOfDay][wildMonIndex].species, level, FALSE);
    return wildMonInfo->wildPokemon[timeOfDay][wildMonIndex].species;
}

static void GenerateHeadbuttWildMon(const struct WildPokemonInfo *wildMonInfo, bool32 isRare)
{
    const u16 asleepSpeciesDay[] = {
        SPECIES_VENONAT,
        SPECIES_HOOTHOOT,
        SPECIES_NOCTOWL,
        SPECIES_SPINARAK,
        SPECIES_HERACROSS,
        SPECIES_NONE
    };

    const u16 asleepSpeciesNight[] = {
        SPECIES_CATERPIE,
        SPECIES_METAPOD,
        SPECIES_BUTTERFREE,
        SPECIES_WEEDLE,
        SPECIES_KAKUNA,
        SPECIES_BEEDRILL,
        SPECIES_SPEAROW,
        SPECIES_EKANS,
        SPECIES_EXEGGCUTE,
        SPECIES_LEDYBA,
        SPECIES_AIPOM,
        SPECIES_NONE
    };

    u8 timeOfDay;
    u8 wildMonIndex;
    u8 level;
    const struct WildPokemon *mon;
    const u16 *asleepSpeciesList;

    RtcCalcLocalTime();
    timeOfDay = GetCurrentTimeOfDay();

    wildMonIndex = ChooseWildMonIndex_Tree(isRare);
    mon = &wildMonInfo->wildPokemon[timeOfDay][wildMonIndex];
    level = ChooseWildMonLevel(mon);

    CreateWildMon(mon->species, level, FALSE);

    switch (timeOfDay)
    {
    case TIME_NIGHT:
        asleepSpeciesList = asleepSpeciesNight;
        break;
    default:
        asleepSpeciesList = asleepSpeciesDay;
        break;
    }

    for (; *asleepSpeciesList != SPECIES_NONE; asleepSpeciesList++)
    {
        if (*asleepSpeciesList == mon->species)
        {
            u32 status = STATUS1_SLEEP;
            SetMonData(&gEnemyParty[0], MON_DATA_STATUS, &status);
            break;
        }
    }
}

static bool8 SetUpMassOutbreakEncounter(u8 flags)
{
    u16 i;

    if (flags & WILD_CHECK_REPEL && !IsWildLevelAllowedByRepel(gSaveBlock1Ptr->outbreakPokemonLevel))
        return FALSE;

    CreateWildMon(gSaveBlock1Ptr->outbreakPokemonSpecies, gSaveBlock1Ptr->outbreakPokemonLevel, FALSE);
    for (i = 0; i < 4; i++)
        SetMonMoveSlot(&gEnemyParty[0], gSaveBlock1Ptr->outbreakPokemonMoves[i], i);

    return TRUE;
}

static bool8 DoMassOutbreakEncounterTest(void)
{
    if (gSaveBlock1Ptr->outbreakPokemonSpecies != 0
     && gSaveBlock1Ptr->location.mapNum == gSaveBlock1Ptr->outbreakLocationMapNum
     && gSaveBlock1Ptr->location.mapGroup == gSaveBlock1Ptr->outbreakLocationMapGroup)
    {
        if (Random() % 100 < gSaveBlock1Ptr->outbreakPokemonProbability)
            return TRUE;
    }
    return FALSE;
}

static bool8 DoWildEncounterRateDiceRoll(u16 encounterRate)
{
    if (Random() % 2880 < encounterRate)
        return TRUE;
    else
        return FALSE;
}

// encounter rates here are out of 180
static bool8 DoWildEncounterRateTest(u32 encounterRate, bool8 ignoreAbility)
{
    encounterRate *= 16;
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_BIKE))
        encounterRate = encounterRate * 80 / 100;
    ApplyFluteEncounterRateMod(&encounterRate);
    ApplyCleanseTagEncounterRateMod(&encounterRate);
    ApplyLongGrassEncounterRateMod(&encounterRate);
    ApplyMusicEncounterRateMod(&encounterRate);
    if (!ignoreAbility && !GetMonData(&gPlayerParty[0], MON_DATA_SANITY_IS_EGG))
    {
        u32 ability = GetMonAbility(&gPlayerParty[0]);

        if (ability == ABILITY_STENCH && gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR)
            encounterRate = encounterRate * 3 / 4;
        else if (ability == ABILITY_STENCH)
            encounterRate /= 2;
        else if (ability == ABILITY_ILLUMINATE)
            encounterRate *= 2;
        else if (ability == ABILITY_WHITE_SMOKE)
            encounterRate /= 2;
        else if (ability == ABILITY_ARENA_TRAP)
            encounterRate *= 2;
        else if (ability == ABILITY_SAND_VEIL && gSaveBlock1Ptr->weather == WEATHER_SANDSTORM)
            encounterRate /= 2;
    }
    if (encounterRate > 2880)
        encounterRate = 2880;
    return DoWildEncounterRateDiceRoll(encounterRate);
}

static bool8 DoGlobalWildEncounterDiceRoll(void)
{
    if (Random() % 100 >= 60)
        return FALSE;
    else
        return TRUE;
}

static bool8 AreLegendariesInSootopolisPreventingEncounters(void)
{
    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(SOOTOPOLIS_CITY)
     || gSaveBlock1Ptr->location.mapNum != MAP_NUM(SOOTOPOLIS_CITY))
    {
        return FALSE;
    }

    return FlagGet(FLAG_ELM_CALLED_ABOUT_STOLEN_MON);
}

bool8 StandardWildEncounter(u16 currMetaTileBehavior, u16 previousMetaTileBehavior)
{
    u16 headerId;
    struct Roamer *roamer;

    if (sWildEncountersDisabled == TRUE)
        return FALSE;

    if (CrystalFishingMapIsScoped()
     && (MetatileBehavior_IsWaterWildEncounter(currMetaTileBehavior)
      || (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING) && MetatileBehavior_IsBridge(currMetaTileBehavior))))
    {
        const struct CrystalWaterMap *map = CrystalWaterMapData(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
        if (map->surfRate == 0 || !CrystalSurfEncounterRateTest(map))
            return FALSE;
        if (!TryGenerateWildMon(NULL, WILD_AREA_WATER, WILD_CHECK_REPEL))
            return FALSE;
        BattleSetup_StartWildBattle(0);
        return TRUE;
    }

    // RandomEncounter: the contest timer swaps in the contest table everywhere.
    if (InBugCatchingContest())
    {
        if (!CrystalLandTileHasEncounters(currMetaTileBehavior))
            return FALSE;
        return CrystalBugContestEncounter(currMetaTileBehavior, FALSE);
    }

    // Crystal grass/cave tables (generated), independent of wild_encounters.json.
    if (IsCrystalChapterLandMap() && CrystalLandTileHasEncounters(currMetaTileBehavior))
    {
        // Crystal has no extra 60% roll when entering a grass tile.
        if (!CrystalChapterLandRateTest())
            return FALSE;
        if (TryStartRoamerEncounter() == TRUE)
        {
            roamer = &gSaveBlock1Ptr->roamer;
            if (!IsWildLevelAllowedByRepel(roamer->level))
                return FALSE;
            BattleSetup_StartRoamerBattle();
            return TRUE;
        }
        if (TryGenerateWildMon(NULL, WILD_AREA_LAND, WILD_CHECK_REPEL) != TRUE)
            return FALSE;
        BattleSetup_StartWildBattle(0);
        return TRUE;
    }

    headerId = GetCurrentMapWildMonHeaderId();
    if (headerId == 0xFFFF)
    {
        if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PIKE_ROOM_WILD_MONS)
        {
            headerId = GetBattlePikeWildMonHeaderId();
            if (previousMetaTileBehavior != currMetaTileBehavior && !DoGlobalWildEncounterDiceRoll())
                return FALSE;
            else if (DoWildEncounterRateTest(gBattlePikeWildMonHeaders[headerId].landMonsInfo->encounterRate, FALSE) != TRUE)
                return FALSE;
            else if (TryGenerateWildMon(gBattlePikeWildMonHeaders[headerId].landMonsInfo, WILD_AREA_LAND, WILD_CHECK_KEEN_EYE) != TRUE)
                return FALSE;
            else if (!TryGenerateBattlePikeWildMon(TRUE))
                return FALSE;

            BattleSetup_StartBattlePikeWildBattle();
            return TRUE;
        }
        if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR)
        {
            headerId = gSaveBlock2Ptr->frontier.curChallengeBattleNum;
            if (previousMetaTileBehavior != currMetaTileBehavior && !DoGlobalWildEncounterDiceRoll())
                return FALSE;
            else if (DoWildEncounterRateTest(gBattlePyramidWildMonHeaders[headerId].landMonsInfo->encounterRate, FALSE) != TRUE)
                return FALSE;
            else if (TryGenerateWildMon(gBattlePyramidWildMonHeaders[headerId].landMonsInfo, WILD_AREA_LAND, WILD_CHECK_KEEN_EYE) != TRUE)
                return FALSE;

            GenerateBattlePyramidWildMon();
            BattleSetup_StartWildBattle(0);
            return TRUE;
        }
    }
    else if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(RUINS_OF_ALPH_INNER_CHAMBER)
          && gSaveBlock1Ptr->location.mapNum == MAP_NUM(RUINS_OF_ALPH_INNER_CHAMBER)
          && !FlagGet(FLAG_MADE_UNOWN_APPEAR_IN_RUINS))
    {
        return FALSE;
    }
    else
    {
        if (CrystalLandTileHasEncounters(currMetaTileBehavior))
        {
            if (gWildMonHeaders[headerId].landMonsInfo == NULL)
                return FALSE;
            if (IsCrystalChapterLandMap())
            {
                // Crystal has no extra 60% roll when entering a grass tile.
                if (!CrystalChapterLandRateTest())
                    return FALSE;
            }
            else
            {
                if (previousMetaTileBehavior != currMetaTileBehavior && !DoGlobalWildEncounterDiceRoll())
                    return FALSE;
                if (DoWildEncounterRateTest(gWildMonHeaders[headerId].landMonsInfo->encounterRate, FALSE) != TRUE)
                    return FALSE;
            }

            if (TryStartRoamerEncounter() == TRUE)
            {
                roamer = &gSaveBlock1Ptr->roamer;
                if (!IsWildLevelAllowedByRepel(roamer->level))
                    return FALSE;

                BattleSetup_StartRoamerBattle();
                return TRUE;
            }
            else
            {
                if (!IsCrystalChapterLandMap() && DoMassOutbreakEncounterTest() == TRUE && SetUpMassOutbreakEncounter(WILD_CHECK_REPEL | WILD_CHECK_KEEN_EYE) == TRUE)
                {
                    BattleSetup_StartWildBattle(0);
                    return TRUE;
                }

                // try a regular wild land encounter
                if (TryGenerateWildMon(gWildMonHeaders[headerId].landMonsInfo, WILD_AREA_LAND, WILD_CHECK_REPEL | WILD_CHECK_KEEN_EYE) == TRUE)
                {
                    BattleSetup_StartWildBattle(0);
                    return TRUE;
                }

                return FALSE;
            }
        }
        else if (MetatileBehavior_IsWaterWildEncounter(currMetaTileBehavior) == TRUE
                 || (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING) && MetatileBehavior_IsBridge(currMetaTileBehavior) == TRUE))
        {
            if (AreLegendariesInSootopolisPreventingEncounters() == TRUE)
                return FALSE;
            else if (gWildMonHeaders[headerId].waterMonsInfo == NULL)
                return FALSE;
            else if (previousMetaTileBehavior != currMetaTileBehavior && !DoGlobalWildEncounterDiceRoll())
                return FALSE;
            else if (DoWildEncounterRateTest(gWildMonHeaders[headerId].waterMonsInfo->encounterRate, FALSE) != TRUE)
                return FALSE;

            if (TryStartRoamerEncounter() == TRUE)
            {
                roamer = &gSaveBlock1Ptr->roamer;
                if (!IsWildLevelAllowedByRepel(roamer->level))
                    return FALSE;

                BattleSetup_StartRoamerBattle();
                return TRUE;
            }
            else // try a regular surfing encounter
            {
                if (TryGenerateWildMon(gWildMonHeaders[headerId].waterMonsInfo, WILD_AREA_WATER, WILD_CHECK_REPEL | WILD_CHECK_KEEN_EYE) == TRUE)
                {
                    BattleSetup_StartWildBattle(0);
                    return TRUE;
                }

                return FALSE;
            }
        }
    }

    return FALSE;
}

void RockSmashWildEncounter(void)
{
    u16 headerId;

    // RockMonEncounter: only Crystal's RockMonMaps have rock encounters.
    if (CrystalIsRockSmashMap())
    {
        struct CrystalHeadbuttMon mon;
        u8 roll;

        gSpecialVar_Result = FALSE;
        do { roll = CrystalHeadbuttRangeForByte((u8)Random(), 10); }
        while (roll == CRYSTAL_HEADBUTT_REJECTED);
        if (roll >= 4) // 40% chance of an encounter
            return;
        do { roll = CrystalHeadbuttRangeForByte((u8)Random(), 100); }
        while (roll == CRYSTAL_HEADBUTT_REJECTED);
        if (!CrystalHeadbuttSelect(CRYSTAL_HEADBUTT_SET_ROCK, FALSE, roll, &mon))
            return;
        CreateWildMon(mon.species, mon.level, FALSE);
        BattleSetup_StartWildBattle(0);
        gSpecialVar_Result = TRUE;
        return;
    }
    if (CrystalFishingMapIsScoped())
    {
        // Any other map from Crystal: smashing a rock never starts a battle.
        gSpecialVar_Result = FALSE;
        return;
    }

    headerId = GetCurrentMapWildMonHeaderId();

    if (headerId != 0xFFFF)
    {
        const struct WildPokemonInfo *wildPokemonInfo = gWildMonHeaders[headerId].rockSmashMonsInfo;

        if (wildPokemonInfo == NULL)
        {
            gSpecialVar_Result = FALSE;
        }
        else if (DoWildEncounterRateTest(wildPokemonInfo->encounterRate, 1) == TRUE
         && TryGenerateWildMon(wildPokemonInfo, 2, WILD_CHECK_REPEL | WILD_CHECK_KEEN_EYE) == TRUE)
        {
            BattleSetup_StartWildBattle(0);
            gSpecialVar_Result = TRUE;
        }
        else
        {
            gSpecialVar_Result = FALSE;
        }
    }
    else
    {
        gSpecialVar_Result = FALSE;
    }
}

void HeadbuttTreeWildEncounter(void)
{
    u32 treeScore;
    u16 headerId;

    if (CrystalIsOpeningHeadbuttMap())
    {
        struct CrystalHeadbuttMon mon;
        u8 set, score, roll;
        u32 status;
        gSpecialVar_Result = FALSE;
        if (!CrystalGetOpeningHeadbuttInfo(&set, &score))
            return;
        do { roll = CrystalHeadbuttRangeForByte((u8)Random(), 10); }
        while (roll == CRYSTAL_HEADBUTT_REJECTED);
        if (!CrystalHeadbuttEncounterForRoll(score, roll))
            return;
        do { roll = CrystalHeadbuttRangeForByte((u8)Random(), 100); }
        while (roll == CRYSTAL_HEADBUTT_REJECTED);
        if (!CrystalHeadbuttSelect(set, score == CRYSTAL_HEADBUTT_SCORE_RARE, roll, &mon))
            return;
        RtcCalcLocalTime();
        CreateWildMon(mon.species, mon.level, FALSE);
        status = CrystalHeadbuttSleepStatus(mon.species, CrystalRoute29TimeOfDay(gLocalTime.hours));
        SetMonData(&gEnemyParty[0], MON_DATA_STATUS, &status);
        BattleSetup_StartWildBattle(BATTLE_TYPE_TREE);
        gSpecialVar_Result = TRUE;
        return;
    }
    treeScore = HeadbuttTreeScoreCalc();
    headerId = GetCurrentMapWildMonHeaderId();

    if (headerId != 0xFFFF)
    {
        const struct WildPokemonInfo *wildPokemonInfo = gWildMonHeaders[headerId].headbuttMonsInfo;
        u32 encounterRate;

        if (wildPokemonInfo == NULL)
        {
            gSpecialVar_Result = FALSE;
            return;
        }
        encounterRate = wildPokemonInfo->encounterRate;

        switch (treeScore)
        {
        case TREEMON_SCORE_RARE:
            encounterRate = encounterRate * 80 / 100;
            break;
        case TREEMON_SCORE_GOOD:
            encounterRate = encounterRate * 50 / 100;
            break;
        default:
            encounterRate = encounterRate * 10 / 100;
            break;
        }

        if (wildPokemonInfo == NULL)
        {
            gSpecialVar_Result = FALSE;
        }
        else if (DoWildEncounterRateTest(encounterRate, TRUE) == TRUE)
        {
            GenerateHeadbuttWildMon(wildPokemonInfo, treeScore == TREEMON_SCORE_RARE);
            BattleSetup_StartWildBattle(BATTLE_TYPE_TREE);
            gSpecialVar_Result = TRUE;
        }
        else
        {
            gSpecialVar_Result = FALSE;
        }
    }
    else
    {
        gSpecialVar_Result = FALSE;
    }
}

bool8 SweetScentWildEncounter(void)
{
    s16 x, y;
    u16 headerId;

    if (CrystalFishingMapIsScoped() && sWildEncountersDisabled)
        return FALSE;

    PlayerGetDestCoords(&x, &y);
    if (CrystalFishingMapIsScoped() && MetatileBehavior_IsWaterWildEncounter(MapGridGetMetatileBehaviorAt(x, y)))
    {
        if (!TryGenerateWildMon(NULL, WILD_AREA_WATER, 0))
            return FALSE;
        BattleSetup_StartWildBattle(0);
        return TRUE;
    }
    if (InBugCatchingContest())
    {
        if (!CrystalLandTileHasEncounters(MapGridGetMetatileBehaviorAt(x, y)))
            return FALSE;
        return CrystalBugContestEncounter(MapGridGetMetatileBehaviorAt(x, y), TRUE);
    }
    if (IsCrystalChapterLandMap() && CrystalLandTileHasEncounters(MapGridGetMetatileBehaviorAt(x, y)))
    {
        // SweetScentEncounter: nothing if this period's rate is zero; no rate roll.
        RtcCalcLocalTime();
        if (CrystalCurrentGrassMap()->rates[CrystalRoute29TimeOfDay(gLocalTime.hours)] == 0)
            return FALSE;
        if (TryStartRoamerEncounter() == TRUE)
        {
            BattleSetup_StartRoamerBattle();
            return TRUE;
        }
        if (TryGenerateWildMon(NULL, WILD_AREA_LAND, 0) != TRUE)
            return FALSE;
        BattleSetup_StartWildBattle(0);
        return TRUE;
    }

    headerId = GetCurrentMapWildMonHeaderId();
    if (headerId == 0xFFFF)
    {
        if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PIKE_ROOM_WILD_MONS)
        {
            headerId = GetBattlePikeWildMonHeaderId();
            if (TryGenerateWildMon(gBattlePikeWildMonHeaders[headerId].landMonsInfo, WILD_AREA_LAND, 0) != TRUE)
                return FALSE;

            TryGenerateBattlePikeWildMon(FALSE);
            BattleSetup_StartBattlePikeWildBattle();
            return TRUE;
        }
        if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR)
        {
            headerId = gSaveBlock2Ptr->frontier.curChallengeBattleNum;
            if (TryGenerateWildMon(gBattlePyramidWildMonHeaders[headerId].landMonsInfo, WILD_AREA_LAND, 0) != TRUE)
                return FALSE;

            GenerateBattlePyramidWildMon();
            BattleSetup_StartWildBattle(0);
            return TRUE;
        }
    }
    else
    {
        if (CrystalLandTileHasEncounters(MapGridGetMetatileBehaviorAt(x, y)))
        {
            if (gWildMonHeaders[headerId].landMonsInfo == NULL)
                return FALSE;

            if (TryStartRoamerEncounter() == TRUE)
            {
                BattleSetup_StartRoamerBattle();
                return TRUE;
            }

            if (!IsCrystalChapterLandMap() && DoMassOutbreakEncounterTest() == TRUE)
                SetUpMassOutbreakEncounter(0);
            else
                TryGenerateWildMon(gWildMonHeaders[headerId].landMonsInfo, WILD_AREA_LAND, 0);

            BattleSetup_StartWildBattle(0);
            return TRUE;
        }
        else if (MetatileBehavior_IsWaterWildEncounter(MapGridGetMetatileBehaviorAt(x, y)) == TRUE)
        {
            if (AreLegendariesInSootopolisPreventingEncounters() == TRUE)
                return FALSE;
            if (gWildMonHeaders[headerId].waterMonsInfo == NULL)
                return FALSE;

            if (TryStartRoamerEncounter() == TRUE)
            {
                BattleSetup_StartRoamerBattle();
                return TRUE;
            }

            TryGenerateWildMon(gWildMonHeaders[headerId].waterMonsInfo, WILD_AREA_WATER, 0);
            BattleSetup_StartWildBattle(0);
            return TRUE;
        }
    }

    return FALSE;
}

bool8 DoesCurrentMapHaveFishingMons(void)
{
    u16 headerId = GetCurrentMapWildMonHeaderId();

    if (CrystalFishingMapIsScoped())
        return TRUE;

    if (headerId != 0xFFFF && gWildMonHeaders[headerId].fishingMonsInfo != NULL)
        return TRUE;
    else
        return FALSE;
}

void FishingWildEncounter(u8 rod)
{
    u16 species;

    if (CrystalFishingMapIsScoped())
    {
        if (!sCrystalFishReady)
            return;
        sCrystalFishReady = FALSE;
        CreateWildMon(sCrystalPreparedFish.species, sCrystalPreparedFish.level, FALSE);
        BattleSetup_StartWildBattle(BATTLE_TYPE_FISHING);
        return;
    }

    if (CheckFeebas() == TRUE)
    {
        u8 level = ChooseWildMonLevel(&gWildFeebasRoute119Data);

        species = gWildFeebasRoute119Data.species;
        CreateWildMon(species, level, FALSE);
    }
    else
    {
        species = GenerateFishingWildMon(gWildMonHeaders[GetCurrentMapWildMonHeaderId()].fishingMonsInfo, rod);
    }
    IncrementGameStat(GAME_STAT_FISHING_CAPTURES);
    SetPokemonAnglerSpecies(species);
    BattleSetup_StartWildBattle(BATTLE_TYPE_FISHING);
}

u16 GetLocalWildMon(bool8 *isWaterMon)
{
    u16 headerId;
    u8 timeOfDay;
    u16 species;

    const struct WildPokemonInfo *landMonsInfo;
    const struct WildPokemonInfo *waterMonsInfo;

    RtcCalcLocalTime();
    timeOfDay = GetCurrentTimeOfDay();

    *isWaterMon = FALSE;
    headerId = GetCurrentMapWildMonHeaderId();
    if (headerId == 0xFFFF)
    {
        species = SPECIES_NONE;
    }
    else
    {
        landMonsInfo = gWildMonHeaders[headerId].landMonsInfo;
        waterMonsInfo = gWildMonHeaders[headerId].waterMonsInfo;
        // Neither
        if (landMonsInfo == NULL && waterMonsInfo == NULL)
        {
            species = SPECIES_NONE;
        }
        // Land Pokemon
        else if (landMonsInfo != NULL && waterMonsInfo == NULL)
        {
            species = landMonsInfo->wildPokemon[timeOfDay][ChooseWildMonIndex_Land()].species;
        }
        // Water Pokemon
        else if (landMonsInfo == NULL && waterMonsInfo != NULL)
        {
            *isWaterMon = TRUE;
            species = waterMonsInfo->wildPokemon[timeOfDay][ChooseWildMonIndex_WaterRock()].species;
        }
        // Either land or water Pokemon (without the "else" a map with only
        // water Pokémon read its land table through a null pointer)
        else if ((Random() % 100) < 80)
        {
            species = landMonsInfo->wildPokemon[timeOfDay][ChooseWildMonIndex_Land()].species;
        }
        else
        {
            *isWaterMon = TRUE;
            species = waterMonsInfo->wildPokemon[timeOfDay][ChooseWildMonIndex_WaterRock()].species;
        }
    }

    if (species == SPECIES_UNOWN && !FlagGet(FLAG_MADE_UNOWN_APPEAR_IN_RUINS))
        species = SPECIES_NONE;
    
    return species;
}

u16 GetLocalWaterMon(void)
{
    u16 headerId = GetCurrentMapWildMonHeaderId();
    u8 timeOfDay;
    
    RtcCalcLocalTime();
    timeOfDay = GetCurrentTimeOfDay();

    if (headerId != 0xFFFF)
    {
        const struct WildPokemonInfo *waterMonsInfo = gWildMonHeaders[headerId].waterMonsInfo;

        if (waterMonsInfo)
            return waterMonsInfo->wildPokemon[timeOfDay][ChooseWildMonIndex_WaterRock()].species;
    }
    return SPECIES_NONE;
}

bool8 UpdateRepelCounter(void)
{
    u16 steps;

    if (InBattlePike() || InBattlePyramid())
        return FALSE;
    if (InUnionRoom() == TRUE)
        return FALSE;

    steps = REPEL_STEPS(VarGet(VAR_REPEL_STEP_COUNT));

    if (steps != 0)
    {
        u16 kind = REPEL_KIND(VarGet(VAR_REPEL_STEP_COUNT));

        steps--;
        if (steps == 0)
        {
            // Clear the whole var (kind too) so "is a Repel active" checks,
            // which test the var for zero, see it as worn off.
            VarSet(VAR_REPEL_STEP_COUNT, 0);
            gSpecialVar_0x8004 = FindRepelToOffer(kind);
            ScriptContext1_SetupScript(EventScript_RepelWoreOff);
            return TRUE;
        }
        VarSet(VAR_REPEL_STEP_COUNT, REPEL_VAR(kind, steps));
    }
    return FALSE;
}

// Repel, Super Repel and Max Repel, in the order the wore-off prompt
// falls back to when the bag holds none of the kind that just ran out.
static const u16 sRepelItems[] = {ITEM_REPEL, ITEM_SUPER_REPEL, ITEM_MAX_REPEL};

u16 RepelKindFromItem(u16 itemId)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(sRepelItems); i++)
    {
        if (sRepelItems[i] == itemId)
            return i + 1;
    }
    return 0;
}

static u16 FindRepelToOffer(u16 kind)
{
    u16 i;

    if (kind != 0 && kind <= ARRAY_COUNT(sRepelItems) && CheckBagHasItem(sRepelItems[kind - 1], 1))
        return sRepelItems[kind - 1];
    for (i = 0; i < ARRAY_COUNT(sRepelItems); i++)
    {
        if (CheckBagHasItem(sRepelItems[i], 1))
            return sRepelItems[i];
    }
    return ITEM_NONE;
}

// special UseRepelFromField: uses the Repel in VAR_0x8004 from the bag.
void UseRepelFromField(void)
{
    u16 itemId = gSpecialVar_0x8004;

    if (!RepelKindFromItem(itemId) || !CheckBagHasItem(itemId, 1))
        return;
    RemoveBagItem(itemId, 1);
    VarSet(VAR_REPEL_STEP_COUNT, REPEL_VAR(RepelKindFromItem(itemId), ItemId_GetHoldEffectParam(itemId)));
    CopyItemName(itemId, gStringVar1);
}

static bool8 IsWildLevelAllowedByRepel(u8 wildLevel)
{
    u8 i;

    if (!VarGet(VAR_REPEL_STEP_COUNT))
        return TRUE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_HP) && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            u8 ourLevel = GetMonData(&gPlayerParty[i], MON_DATA_LEVEL);

            if (wildLevel < ourLevel)
                return FALSE;
            else
                return TRUE;
        }
    }

    return FALSE;
}

static bool8 IsAbilityAllowingEncounter(u8 level)
{
    u8 ability;

    if (GetMonData(&gPlayerParty[0], MON_DATA_SANITY_IS_EGG))
        return TRUE;

    ability = GetMonAbility(&gPlayerParty[0]);
    if (ability == ABILITY_KEEN_EYE || ability == ABILITY_INTIMIDATE)
    {
        u8 playerMonLevel = GetMonData(&gPlayerParty[0], MON_DATA_LEVEL);
        if (playerMonLevel > 5 && level <= playerMonLevel - 5 && !(Random() % 2))
            return FALSE;
    }

    return TRUE;
}

static bool8 TryGetRandomWildMonIndexByType(const struct WildPokemon *wildMon, u8 type, u8 numMon, u8 *monIndex)
{
    u8 validIndexes[numMon]; // variable length array, an interesting feature
    u8 i, validMonCount;

    for (i = 0; i < numMon; i++)
        validIndexes[i] = 0;

    for (validMonCount = 0, i = 0; i < numMon; i++)
    {
        if (gBaseStats[wildMon[i].species].type1 == type || gBaseStats[wildMon[i].species].type2 == type)
            validIndexes[validMonCount++] = i;
    }

    if (validMonCount == 0 || validMonCount == numMon)
        return FALSE;

    *monIndex = validIndexes[Random() % validMonCount];
    return TRUE;
}

static bool8 TryGetAbilityInfluencedWildMonIndex(const struct WildPokemon *wildMon, u8 type, u8 ability, u8 *monIndex)
{
    if (GetMonData(&gPlayerParty[0], MON_DATA_SANITY_IS_EGG))
        return FALSE;
    else if (GetMonAbility(&gPlayerParty[0]) != ability)
        return FALSE;
    else if (Random() % 2 != 0)
        return FALSE;

    return TryGetRandomWildMonIndexByType(wildMon, type, LAND_WILD_COUNT, monIndex);
}

static void ApplyFluteEncounterRateMod(u32 *encRate)
{
    if (FlagGet(FLAG_SYS_ENC_UP_ITEM) == TRUE)
        *encRate += *encRate / 2;
    else if (FlagGet(FLAG_SYS_ENC_DOWN_ITEM) == TRUE)
        *encRate = *encRate / 2;
}

static void ApplyCleanseTagEncounterRateMod(u32 *encRate)
{
    if (GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM) == ITEM_CLEANSE_TAG)
        *encRate = *encRate * 2 / 3;
}

// double encounter rate in long grass
static void ApplyLongGrassEncounterRateMod(u32 *encRate)
{
    u16 tileBehavior;
    s16 x, y;

    PlayerGetDestCoords(&x, &y);
    tileBehavior = MapGridGetMetatileBehaviorAt(x, y);

    if (MetatileBehavior_IsAnyLongGrass(tileBehavior))
        *encRate *= 2;
}

// change encounter rate when listening to music from the radio
static void ApplyMusicEncounterRateMod(u32 *encRate)
{
    switch (GetCurrentMapMusic())
    {
        case MUS_POKEMON_MARCH:
        case MUS_UNOWN_RADIO:
            *encRate *= 2;
            break;
        case MUS_POKEMON_LULLABY:
            *encRate /= 2;
            break;
    }
}

u16 GetMapWildMonFromIndex(u8 mapGroup, u8 mapNum, u8 index)
{
    u16 i = 0xFFFF;
    u8 timeOfDay;

    RtcCalcLocalTime();
    timeOfDay = GetCurrentTimeOfDay();

    for (i = 0; ; i++)
    {
        const struct WildPokemonHeader *wildHeader = &gWildMonHeaders[i];
        if (wildHeader->mapGroup == 0xFF)
            break;

        if (gWildMonHeaders[i].mapGroup == mapGroup &&
            gWildMonHeaders[i].mapNum == mapNum)
        {
            if (mapGroup == MAP_GROUP(ALTERING_CAVE) &&
                mapNum == MAP_NUM(ALTERING_CAVE))
            {
                u16 alteringCaveId = VarGet(VAR_ALTERING_CAVE_WILD_SET);
                if (alteringCaveId > 8)
                    alteringCaveId = 0;

                i += alteringCaveId;
            }

            break;
        }
    }

	if (i != 0xFFFF)
	{
        if (gWildMonHeaders[i].landMonsInfo)
		    i = gWildMonHeaders[i].landMonsInfo->wildPokemon[timeOfDay][index].species;
        else
            i = 0;
	}

	return i;
}

#if DEBUG
void Debug_StartWildBattle(u16 species, u8 level, u32 flags, bool8 forceShiny)
{
    CreateWildMon(species, level, forceShiny);
    BattleSetup_StartWildBattle(flags);
}

void Debug_StartWildBattleWithMoves(u16 species, u8 level, u32 flags, bool8 forceShiny, u16 move1, u16 move2, u16 move3, u16 move4)
{
    CreateWildMon(species, level, forceShiny);
    SetMonMoveSlot(&gEnemyParty[0], move1, 0);
    SetMonMoveSlot(&gEnemyParty[0], move2, 1);
    SetMonMoveSlot(&gEnemyParty[0], move3, 2);
    SetMonMoveSlot(&gEnemyParty[0], move4, 3);
    BattleSetup_StartWildBattle(flags);
}
#endif
