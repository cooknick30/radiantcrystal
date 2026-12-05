#ifndef GUARD_CRYSTAL_GOLDENROD_RULES_H
#define GUARD_CRYSTAL_GOLDENROD_RULES_H
#include "gba/types.h"

// engine/events/haircut.asm: one raw byte, sequential subtraction.
static inline u8 CrystalHaircutBand(u8 sample, bool8 younger)
{
    u16 first = younger ? 154 : 76;
    u16 second = younger ? 76 : 128;
    if (sample < first)
        return 0;
    return sample - first < second ? 1 : 2;
}

static inline u8 CrystalHaircutFriendship(u8 friendship, u8 band, bool8 younger)
{
    u16 gain;
    if (band == 0)
        gain = 1;
    else if (band == 1)
        gain = friendship < 200 ? 3 : 1;
    else if (younger)
        gain = friendship < 200 ? 10 : 4;
    else
        gain = friendship < 200 ? 5 : 2;
    return friendship + gain > 255 ? 255 : friendship + gain;
}

// DisplaySellingPrice multiplies the original price before halving.
static inline u32 CrystalSellTotal(u16 price, u16 count)
{
    return (u32)price * count / 2;
}
#endif
