#ifndef GUARD_CRYSTAL_HEADBUTT_RULES_H
#define GUARD_CRYSTAL_HEADBUTT_RULES_H

#include "gba/types.h"
#include "constants/maps.h"
#include "constants/species.h"

// Original Crystal: engine/events/treemons.asm, home/random.asm,
// home/map.asm, engine/battle/core.asm and data/wild/treemons*.asm.
//126 usable identities use approved GBA design relocations and original scores.
//24 buried original addresses stay unusable; world topology parity is not claimed.
#define CRYSTAL_HEADBUTT_REJECTED 0xFF
#define CRYSTAL_HEADBUTT_SCORE_BAD 0
#define CRYSTAL_HEADBUTT_SCORE_GOOD 1
#define CRYSTAL_HEADBUTT_SCORE_RARE 2
// Same values as Crystal's TREEMON_SET_* constants.
#define CRYSTAL_HEADBUTT_SET_NONE 0
#define CRYSTAL_HEADBUTT_SET_CANYON 1
#define CRYSTAL_HEADBUTT_SET_TOWN 2
#define CRYSTAL_HEADBUTT_SET_ROUTE 3
#define CRYSTAL_HEADBUTT_SET_KANTO 4
#define CRYSTAL_HEADBUTT_SET_LAKE 5
#define CRYSTAL_HEADBUTT_SET_FOREST 6
#define CRYSTAL_HEADBUTT_SET_ROCK 7
#define CRYSTAL_HEADBUTT_SET_COUNT 8
#define CRYSTAL_HEADBUTT_SLEEP_TURNS 7

struct CrystalHeadbuttMon
{
    u8 weight;
    u16 species;
    u8 level;
};

struct CrystalHeadbuttRoute
{
    u8 group, number, set;
};

struct CrystalHeadbuttTreeMapping
{
    u8 group, number;
    u8 gbaX, gbaY;
    u8 originalX, originalY; // Zero-based source map coordinates, before +4.
};

// Generated from pokecrystal: include/crystal_treemon_data.h.
extern const struct CrystalHeadbuttMon gCrystalTreeMonSets[CRYSTAL_HEADBUTT_SET_COUNT][2][6];
extern const struct CrystalHeadbuttRoute gCrystalTreeMonMaps[]; // ends with group 0xFF
extern const u16 gCrystalHeadbuttAsleepSpecies[3][12];
extern const struct CrystalHeadbuttTreeMapping gCrystalHeadbuttTreeMappings[];
extern const u16 gCrystalHeadbuttTreeMappingCount;

static inline u8 CrystalHeadbuttScore(u8 originalInternalX, u8 originalInternalY, u16 trainerId)
{
    u16 sum = (u16)originalInternalX * originalInternalY + originalInternalX + originalInternalY;
    u8 coordinateScore = (sum / 5) % 10;
    u8 difference = (coordinateScore + 10 - trainerId % 10) % 10;

    if (difference == 0)
        return CRYSTAL_HEADBUTT_SCORE_RARE;
    if (difference < 5)
        return CRYSTAL_HEADBUTT_SCORE_GOOD;
    return CRYSTAL_HEADBUTT_SCORE_BAD;
}

// RandomRange rejects the high incomplete multiple BEFORE SimpleDivide.
// For 10 this rejects 250..255; for 100 it rejects 200..255.
// It reads hRandomAdd in Crystal. GBA PRNG identity/timing is not ported here.
static inline u8 CrystalHeadbuttRangeForByte(u8 sample, u8 range)
{
    u16 limit;
    if (range == 0)
        return CRYSTAL_HEADBUTT_REJECTED;
    limit = 256 - 256 % range;
    if (sample >= limit)
        return CRYSTAL_HEADBUTT_REJECTED;
    return sample % range;
}

static inline bool8 CrystalHeadbuttEncounterForRoll(u8 score, u8 roll)
{
    if (roll >= 10)
        return 0;
    if (score == CRYSTAL_HEADBUTT_SCORE_RARE)
        return roll < 8;
    if (score == CRYSTAL_HEADBUTT_SCORE_GOOD)
        return roll < 5;
    if (score == CRYSTAL_HEADBUTT_SCORE_BAD)
        return roll == 0;
    return 0;
}

static inline bool8 CrystalHeadbuttSelect(u8 set, bool8 rare, u8 roll, struct CrystalHeadbuttMon *mon)
{
    u8 slot;
    const struct CrystalHeadbuttMon *table;
    // SelectTreeMon. Rock Smash uses this with set ROCK and rare FALSE.
    if (set == CRYSTAL_HEADBUTT_SET_NONE || set >= CRYSTAL_HEADBUTT_SET_COUNT || roll >= 100 || mon == 0)
        return 0;
    table = gCrystalTreeMonSets[set][rare != 0];
    for (slot = 0; slot < 6; slot++)
    {
        if (roll < table[slot].weight)
        {
            *mon = table[slot];
            return 1;
        }
        roll -= table[slot].weight;
    }
    return 0;
}

static inline u8 CrystalHeadbuttTimeOfDay(u8 hour)
{
    if (hour < 4 || hour >= 18)
        return 2;
    if (hour < 10)
        return 0;
    return 1;
}

static inline u8 CrystalHeadbuttSleepStatus(u16 species, u8 timeOfDay)
{
    u8 i;
    if (timeOfDay >= 3 || species == 0)
        return 0;
    for (i = 0; i < 12 && gCrystalHeadbuttAsleepSpecies[timeOfDay][i] != 0; i++)
        if (gCrystalHeadbuttAsleepSpecies[timeOfDay][i] == species)
            return CRYSTAL_HEADBUTT_SLEEP_TURNS;
    return 0;
}

static inline u8 CrystalHeadbuttMapSet(u8 group, u8 number)
{
    // GetTreeMonSet on TreeMonMaps. Maps listed with TREEMON_SET_NONE stay NONE.
    u16 i;
    for (i = 0; gCrystalTreeMonMaps[i].group != 0xFF; i++)
        if (gCrystalTreeMonMaps[i].group == group && gCrystalTreeMonMaps[i].number == number)
            return gCrystalTreeMonMaps[i].set;
    return CRYSTAL_HEADBUTT_SET_NONE;
}

// Legacy CrystalDust maps have hand-reviewed tree relocations. Maps converted
// 1:1 from Crystal have none, and score trees at their real coordinates.
static inline bool8 CrystalHeadbuttMapHasRelocations(u8 group, u8 number)
{
    u16 i;
    for (i = 0; i < gCrystalHeadbuttTreeMappingCount; i++)
        if (gCrystalHeadbuttTreeMappings[i].group == group && gCrystalHeadbuttTreeMappings[i].number == number)
            return 1;
    return 0;
}

static inline bool8 CrystalHeadbuttMapCoordinate(u8 group, u8 number, s16 gbaX, s16 gbaY, u8 *originalInternalX, u8 *originalInternalY)
{
    u16 i;
    for (i = 0; i < gCrystalHeadbuttTreeMappingCount; i++)
    {
        const struct CrystalHeadbuttTreeMapping *mapping = &gCrystalHeadbuttTreeMappings[i];
        if (mapping->group == group && mapping->number == number && mapping->gbaX == gbaX && mapping->gbaY == gbaY)
        {
            if (originalInternalX != 0)
                *originalInternalX = mapping->originalX + 4;
            if (originalInternalY != 0)
                *originalInternalY = mapping->originalY + 4;
            return 1;
        }
    }
    return 0;
}

// Field queries implemented by fldeff_headbutt.c. No RNG is consumed.
bool8 CrystalIsOpeningHeadbuttMap(void);
bool8 CrystalGetOpeningHeadbuttInfo(u8 *set, u8 *score);

#endif // GUARD_CRYSTAL_HEADBUTT_RULES_H
