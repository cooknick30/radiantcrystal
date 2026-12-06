// Crystal surf and fishing rules. Data: crystal_wild_data.h (generated from pokecrystal).
#ifndef GUARD_CRYSTAL_WATER_FISHING_H
#define GUARD_CRYSTAL_WATER_FISHING_H
#include "constants/maps.h"
#include "constants/species.h"

#include "crystal_wild_data.h"

#define CRYSTAL_WATER_REJECT_SLOT 255
#ifndef CRYSTAL_FISHSWARM_QWILFISH
#define CRYSTAL_FISHSWARM_QWILFISH 1
#endif
#ifndef CRYSTAL_FISHSWARM_REMORAID
#define CRYSTAL_FISHSWARM_REMORAID 2
#endif
#define CRYSTAL_FISH_UNSUPPORTED 0
#define CRYSTAL_FISH_NO_BITE 1
#define CRYSTAL_FISH_BITE 2

/* Caller supplies existing Random; only its low byte is used. */
typedef u16 (*CrystalWaterRandomFunc)(void);

static inline const struct CrystalWaterMap *CrystalWaterMapData(u8 group, u8 number)
{
    u16 i;
    for (i = 0; sCrystalWaterMaps[i].group != 0xFF; i++)
        if (sCrystalWaterMaps[i].group == group && sCrystalWaterMaps[i].number == number)
            return &sCrystalWaterMaps[i];
    return NULL;
}

/* Modes:0 normal,1 March/Alph signal,2 Lullaby; match the original 8-bit SLA. */
static inline u8 CrystalWaterAdjustedThreshold(u8 base, u8 musicMode, bool8 cleanseTag)
{
    if (musicMode == 1)
        base = (u8)(base << 1);
    else if (musicMode == 2)
        base >>= 1;
    if (cleanseTag)
        base >>= 1;
    return base;
}

static inline bool8 CrystalSurfRatePasses(const struct CrystalWaterMap *map, u8 sample, u8 musicMode, bool8 cleanseTag)
{
    return map != NULL && map->surfRate != 0
        && sample < CrystalWaterAdjustedThreshold(map->surfRate, musicMode, cleanseTag);
}

static inline u8 CrystalSurfSlotForByte(u8 sample)
{
    if (sample < 60)
        return 0;
    if (sample < 90)
        return 1;
    if (sample < 100)
        return 2;
    return CRYSTAL_WATER_REJECT_SLOT;
}

static inline u8 CrystalSurfLevelForByte(u8 base, u8 sample)
{
    if (sample < 89) /* 35 percent */
        return base;
    if (sample < 165) /* 65 percent */
        return base + 1;
    if (sample < 216) /* 85 percent */
        return base + 2;
    if (sample < 242) /* 95 percent */
        return base + 3;
    return base + 4;
}

/* Call only after the single rate roll passes. Repel runs after this function. */
static inline bool8 CrystalSelectSurfEncounter(const struct CrystalWaterMap *map, CrystalWaterRandomFunc random, struct CrystalWaterMon *out)
{
    u8 slot;
    out->species = SPECIES_NONE;
    out->level = 0;
    if (map == NULL || map->surfRate == 0)
        return FALSE;
    do {
        slot = CrystalSurfSlotForByte((u8)random());
    } while (slot == CRYSTAL_WATER_REJECT_SLOT);
    *out = map->surfMons[slot];
    out->level = CrystalSurfLevelForByte(out->level, (u8)random());
    return TRUE;
}

static inline u8 CrystalFishingGroupForState(const struct CrystalWaterMap *map, bool8 dailyActive, u8 selector)
{
    if (map == NULL)
        return 0;
    /* engine/events/fish.asm GetFishGroupIndex */
    if (dailyActive && selector == CRYSTAL_FISHSWARM_QWILFISH && map->fishGroup == CRYSTAL_FISHGROUP_QWILFISH)
        return CRYSTAL_FISHGROUP_QWILFISH_SWARM;
    if (dailyActive && selector == CRYSTAL_FISHSWARM_REMORAID && map->fishGroup == CRYSTAL_FISHGROUP_REMORAID)
        return CRYSTAL_FISHGROUP_REMORAID_SWARM;
    return map->fishGroup;
}

static inline const struct CrystalFishingGroup *CrystalFishingGroupData(u8 id)
{
    u8 i;
    for (i = 0; i < sizeof(sCrystalFishingGroups) / sizeof(sCrystalFishingGroups[0]); i++)
        if (sCrystalFishingGroups[i].id == id)
            return &sCrystalFishingGroups[i];
    return NULL;
}

static inline bool8 CrystalFishingBites(u8 sample)
{
    return sample < 128; /* Every Crystal group: 50 percent + 1; CP/JR NC. */
}

static inline bool8 CrystalFishingMonForByte(u8 id, u8 rod, u8 hour, u8 sample, struct CrystalWaterMon *out)
{
    const struct CrystalFishingGroup *group = CrystalFishingGroupData(id);
    u8 slot, night = hour < 4 || hour >= 18;
    out->species = SPECIES_NONE;
    out->level = 0;
    if (group == NULL || rod > 2)
        return FALSE;
    for (slot = 0; slot < group->rods[rod].count; slot++)
    {
        /* Unlike Surf, Fish accepts equality and does not reject any byte. */
        if (sample <= group->rods[rod].slots[slot].threshold)
        {
            *out = group->rods[rod].slots[slot].periods[night];
            return TRUE;
        }
    }
    return FALSE;
}

/* Resolve before cast animation. No GBA reaction, reroll, ability or Repel gate. */
static inline u8 CrystalSelectFishingEncounter(const struct CrystalWaterMap *map, u8 rod, u8 hour, bool8 dailyActive, u8 selector, CrystalWaterRandomFunc random, struct CrystalWaterMon *out)
{
    u8 id = CrystalFishingGroupForState(map, dailyActive, selector);
    const struct CrystalFishingGroup *group = CrystalFishingGroupData(id);
    out->species = SPECIES_NONE;
    out->level = 0;
    if (group == NULL || rod > 2)
        return CRYSTAL_FISH_UNSUPPORTED;
    if ((u8)random() >= group->biteThreshold)
        return CRYSTAL_FISH_NO_BITE;
    CrystalFishingMonForByte(id, rod, hour, (u8)random(), out);
    return CRYSTAL_FISH_BITE;
}

#endif /* GUARD_CRYSTAL_WATER_FISHING_H */
