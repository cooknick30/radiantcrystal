#ifndef GUARD_CRYSTAL_WHITNEY_BATTLE_H
#define GUARD_CRYSTAL_WHITNEY_BATTLE_H

#include "gba/types.h"
#include "constants/moves.h"

// RolloutPower doubles the completed typed damage, saturating on 16-bit carry.
// Stomp's DoubleMinimizeDamage uses the same operation AFTER variation.
static inline u16 CrystalWhitneyDoubleDamage(u16 damage)
{
    return damage > 32767 ? 65535 : damage * 2;
}

static inline u16 CrystalRolloutDamage(u16 damage, u8 hitCount, bool8 curled)
{
    u8 doubles = hitCount - 1 + (curled != 0);
    while (doubles--)
        damage = CrystalWhitneyDoubleDamage(damage);
    return damage;
}

// percent is *255/100: 50 percent +1 is128; blocks on NC (128..255).
static inline bool8 CrystalInfatuationStopsMove(u8 randomByte)
{
    return randomByte >= 128;
}

static inline bool8 CrystalMetronomeCanSelect(u16 move, const u16 known[4])
{
    u8 i;
    if (move == MOVE_NONE || move > MOVE_BEAT_UP || move == MOVE_METRONOME
        || move == MOVE_STRUGGLE || move == MOVE_SKETCH || move == MOVE_MIMIC
        || move == MOVE_COUNTER || move == MOVE_MIRROR_COAT || move == MOVE_PROTECT
        || move == MOVE_DETECT || move == MOVE_ENDURE || move == MOVE_DESTINY_BOND
        || move == MOVE_SLEEP_TALK || move == MOVE_THIEF)
        return 0;
    for (i = 0; i < 4; i++)
        if (known[i] == move)
            return 0;
    return 1;
}

#endif
