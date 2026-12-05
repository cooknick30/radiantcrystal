#ifndef GUARD_CRYSTAL_RULES_H
#define GUARD_CRYSTAL_RULES_H

#include "gba/types.h"

/* Original Crystal has four stored DVs and five stat-experience values.
 * Special Attack and Special Defense share the Special DV/experience.
 * These structures are calculation inputs, not a replacement save format. */
struct CrystalStatInputs
{
    u8 baseHP;
    u8 baseAttack;
    u8 baseDefense;
    u8 baseSpeed;
    u8 baseSpAttack;
    u8 baseSpDefense;
    u8 attackDV;
    u8 defenseDV;
    u8 speedDV;
    u8 specialDV;
    u16 hpExp;
    u16 attackExp;
    u16 defenseExp;
    u16 speedExp;
    u16 specialExp;
    u8 level;
    bool8 useStatExp;
};

struct CrystalStats
{
    u16 hp;
    u16 attack;
    u16 defense;
    u16 speed;
    u16 spAttack;
    u16 spDefense;
};

u8 CrystalNormalizeDV(u8 value);
u8 CrystalHpDV(u8 attackDV, u8 defenseDV, u8 speedDV, u8 specialDV);
u8 CrystalStatExperienceRoot(u16 statExp);
u16 CrystalCalcStat(u8 base, u8 dv, u16 statExp, u8 level, bool8 isHP, bool8 useStatExp);
void CrystalCalculateStats(const struct CrystalStatInputs *input, struct CrystalStats *output);

#endif /* GUARD_CRYSTAL_RULES_H */
