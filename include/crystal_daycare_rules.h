#ifndef GUARD_CRYSTAL_DAYCARE_RULES_H
#define GUARD_CRYSTAL_DAYCARE_RULES_H

#include "gba/types.h"
#include "constants/pokemon.h"

struct CrystalBreedParent
{
    u16 species, trainerId;
    u8 defense, special, gender, group1, group2;
};

/* Original GetGender uses the packed Attack/Speed byte and inclusive compare. */
static inline u8 CrystalBreedingGender(u8 ratio, u8 attack, u8 speed)
{
    if (ratio == 255) return 255;
    if (ratio == 254) return 1;
    if (ratio == 0) return 0;
    return ((attack << 4) | speed) <= ratio;
}

/* Literal CheckBreedmonCompatibility; codes are not percentages. */
static inline u8 CrystalBreedingCompatibility(const struct CrystalBreedParent *a,
                                             const struct CrystalBreedParent *b,
                                             u16 ditto, u8 noEggGroup)
{
    u8 score;
    if ((a->group1 == noEggGroup && a->group2 == noEggGroup)
     || (b->group1 == noEggGroup && b->group2 == noEggGroup)) return 0;
    if (a->species == ditto && b->species == ditto) return 0;
    if (a->species != ditto && b->species != ditto)
    {
        if (a->gender == 255 || b->gender == 255 || a->gender == b->gender) return 0;
        if (a->group1 != b->group1 && a->group1 != b->group2
         && a->group2 != b->group1 && a->group2 != b->group2) return 0;
    }
    if (a->defense == b->defense && (a->special & 7) == (b->special & 7)) return 255;
    score = a->species == b->species ? 254 : 128;
    if (a->trainerId == b->trainerId) score -= 77;
    return score;
}

static inline u8 CrystalBreedingThreshold(u8 score)
{
    return score >= 230 ? 80 : score >= 170 ? 40 : score >= 110 ? 30 : 10;
}

/* The $50 high-byte cap is applied only on lower16 carry, not every step. */
static inline u32 CrystalDaycareExperienceStep(u32 experience, u8 depositLevel)
{
    u32 next;
    if (depositLevel >= 100) return experience;
    next = (experience + 1) & 0xFFFFFF;
    if ((next & 0xFFFF) == 0 && (next >> 16) >= 0x50)
        next = 0x500000;
    return next;
}

static inline u32 CrystalDaycareLevelExperience(u8 growth, u8 level)
{
    s32 cube = level * level * level;
    s32 result = cube;
    if (growth == GROWTH_FAST) result = cube * 4 / 5;
    else if (growth == GROWTH_SLOW) result = cube * 5 / 4;
    else if (growth == GROWTH_MEDIUM_SLOW)
        result = cube * 6 / 5 - 15 * level * level + 100 * level - 140;
    return result & 0xFFFFFF; /* Preserve Medium Slow level1 underflow. */
}

static inline u8 CrystalDaycareLevelFromExperience(u8 growth, u32 experience)
{
    u8 level;
    for (level = 2; level <= 100; level++)
        if (experience < CrystalDaycareLevelExperience(growth, level))
            return level - 1;
    return 100;
}

#endif
