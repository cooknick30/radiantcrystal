#ifndef GUARD_CRYSTAL_SLOTS_RULES_H
#define GUARD_CRYSTAL_SLOTS_RULES_H
#include "crystal_slots_data.h"

static inline u8 CrystalSlotBias(u8 previous, bool8 lucky, u8 sample)
{
    u8 i;
    if (previous == 0)
        return 0;
    for (i = 0; i < 7; i++)
        if (sample <= sCrystalSlotBias[lucky != 0][i][0])
            return sCrystalSlotBias[lucky != 0][i][1];
    return 255;
}

static inline u8 CrystalSlotSymbol(u8 reel, u8 position, u8 row)
{
    if (reel >= 3 || row >= 3)
        return 255;
    return sCrystalSlotReels[reel][(position + row) % 15];
}

// Original last matching line wins, rather than summing payouts across lines.
// Windows are ordered bottom, middle, top as in wReel*Stopped.
static inline u8 CrystalSlotMatch(const u8 windows[3][3], u8 bet)
{
    u8 matched = 255;
    bet &= 3;
    if (bet == 3)
    {
        if (windows[0][0] == windows[1][1] && windows[0][0] == windows[2][2])
            matched = windows[0][0];
        if (windows[0][2] == windows[1][1] && windows[0][2] == windows[2][0])
            matched = windows[0][2];
    }
    if (bet >= 2)
    {
        if (windows[0][0] == windows[1][0] && windows[0][0] == windows[2][0])
            matched = windows[0][0];
        if (windows[0][2] == windows[1][2] && windows[0][2] == windows[2][2])
            matched = windows[0][2];
    }
    if (bet && windows[0][1] == windows[1][1] && windows[0][1] == windows[2][1])
        matched = windows[0][1];
    return matched;
}

static inline u16 CrystalSlotPayout(u8 matched)
{
    return matched <= 20 && !(matched & 3) ? sCrystalSlotPayouts[matched / 4] : 0;
}
#endif
