#include "crystal_rules.h"

/* Arithmetic port of reference/pokecrystal/engine/pokemon/move_mon.asm,
 * CalcMonStatC, and engine/math/get_square_root.asm, GetSquareRoot.
 * Original battle_constants.asm supplies +5 / +level+10 and the 999 cap.
 * This module deliberately has no RNG, nature, ability or storage behavior. */

u8 CrystalNormalizeDV(u8 value)
{
    return value & 0x0F;
}

u8 CrystalHpDV(u8 attackDV, u8 defenseDV, u8 speedDV, u8 specialDV)
{
    return ((attackDV & 1) << 3)
         | ((defenseDV & 1) << 2)
         | ((speedDV & 1) << 1)
         | (specialDV & 1);
}

u8 CrystalStatExperienceRoot(u16 statExp)
{
    u16 root = 1;

    /* Crystal starts its table search at 1 and returns 255 before reading
     * past the table. Thus 0 maps to 1 and values above 255^2 map to 255.
     * The subsequent integer /4 makes the zero-input quirk harmless. */
    while (root < 255 && (u32)root * root < statExp)
        root++;
    return (u8)root;
}

u16 CrystalCalcStat(u8 base, u8 dv, u16 statExp, u8 level, bool8 isHP, bool8 useStatExp)
{
    u32 value;

    value = ((u32)base + CrystalNormalizeDV(dv)) * 2;
    if (useStatExp)
        value += CrystalStatExperienceRoot(statExp) / 4;
    value = value * level / 100;
    if (isHP)
        value += level + 10;
    else
        value += 5;
    if (value > 999)
        value = 999;
    return (u16)value;
}

void CrystalCalculateStats(const struct CrystalStatInputs *input, struct CrystalStats *output)
{
    u8 hpDV = CrystalHpDV(input->attackDV, input->defenseDV, input->speedDV, input->specialDV);

    output->hp = CrystalCalcStat(input->baseHP, hpDV, input->hpExp, input->level, 1, input->useStatExp);
    output->attack = CrystalCalcStat(input->baseAttack, input->attackDV, input->attackExp, input->level, 0, input->useStatExp);
    output->defense = CrystalCalcStat(input->baseDefense, input->defenseDV, input->defenseExp, input->level, 0, input->useStatExp);
    output->speed = CrystalCalcStat(input->baseSpeed, input->speedDV, input->speedExp, input->level, 0, input->useStatExp);
    output->spAttack = CrystalCalcStat(input->baseSpAttack, input->specialDV, input->specialExp, input->level, 0, input->useStatExp);
    output->spDefense = CrystalCalcStat(input->baseSpDefense, input->specialDV, input->specialExp, input->level, 0, input->useStatExp);
}
