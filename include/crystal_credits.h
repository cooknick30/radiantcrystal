#ifndef GUARD_CRYSTAL_CREDITS_H
#define GUARD_CRYSTAL_CREDITS_H

// Commands of Crystal's credits script (see porting/crystal_port/build_credits.py).
// A non-negative command is an index into the staff strings; its argument is the row.
enum {
    CCREDITS_END = -1,
    CCREDITS_WAIT = -2,
    CCREDITS_SCENE = -3,
    CCREDITS_CLEAR = -4,
    CCREDITS_MUSIC = -5,
    CCREDITS_WAIT2 = -6,
    CCREDITS_THEEND = -7,
};

struct CrystalCreditsCmd
{
    s8 cmd;
    u8 arg;
};

void CB2_StartCrystalCredits(void);

#endif // GUARD_CRYSTAL_CREDITS_H
