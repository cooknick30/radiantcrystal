#ifndef GUARD_CRYSTAL_WHITNEY_TRAINERS_H
#define GUARD_CRYSTAL_WHITNEY_TRAINERS_H

#include "constants/opponents.h"

// Generated from original class/index records by restore_whitney_trainers.py.
// No global trainer-class replacement or AI equivalence is implied.
static inline bool8 CrystalWhitneyTrainerDVs(u16 id, u8 dvs[4])
{
    switch (id)
    {
    case TRAINER_CARRIE:
    case TRAINER_BRIDGET:
        dvs[0] = 5;
        dvs[1] = 8;
        dvs[2] = 8;
        dvs[3] = 8;
        return 1;
    case TRAINER_VICTORIA:
    case TRAINER_SAMANTHA:
        dvs[0] = 6;
        dvs[1] = 9;
        dvs[2] = 12;
        dvs[3] = 8;
        return 1;
    case TRAINER_GINA:
        dvs[0] = 6;
        dvs[1] = 10;
        dvs[2] = 10;
        dvs[3] = 8;
        return 1;
    case TRAINER_IRENE:
    case TRAINER_JENN:
    case TRAINER_KATE:
        dvs[0] = 7;
        dvs[1] = 12;
        dvs[2] = 12;
        dvs[3] = 8;
        return 1;
    case TRAINER_WHITNEY:
        dvs[0] = 8;
        dvs[1] = 8;
        dvs[2] = 8;
        dvs[3] = 8;
        return 1;
    case TRAINER_WAYNE:
    case TRAINER_TODD:
    case TRAINER_SAMUEL:
    case TRAINER_IAN:
    case TRAINER_KEITH:
    case TRAINER_BRANDON:
    case TRAINER_ERIC:
    case TRAINER_TERU:
    case TRAINER_ISAAC:
    case TRAINER_DONALD:
        dvs[0] = 9;
        dvs[1] = 8;
        dvs[2] = 8;
        dvs[3] = 8;
        return 1;
    case TRAINER_RIVAL_AZALEA_CHIKORITA:
    case TRAINER_RIVAL_AZALEA_TOTODILE:
    case TRAINER_RIVAL_AZALEA_CYNDAQUIL:
        dvs[0] = 13;
        dvs[1] = 13;
        dvs[2] = 13;
        dvs[3] = 13;
        return 1;
    default:
        return 0;
    }
}

static inline bool8 CrystalWhitneyMoneyBase(u16 id, u8 *base)
{
    switch (id)
    {
    case TRAINER_WAYNE:
    case TRAINER_SAMUEL:
    case TRAINER_IAN:
        *base = 4;
        return 1;
    case TRAINER_TODD:
    case TRAINER_GINA:
        *base = 5;
        return 1;
    case TRAINER_CARRIE:
    case TRAINER_BRIDGET:
        *base = 6;
        return 1;
    case TRAINER_ERIC:
    case TRAINER_TERU:
        *base = 8;
        return 1;
    case TRAINER_KEITH:
        *base = 10;
        return 1;
    case TRAINER_IRENE:
    case TRAINER_JENN:
    case TRAINER_KATE:
        *base = 12;
        return 1;
    case TRAINER_RIVAL_AZALEA_CHIKORITA:
    case TRAINER_RIVAL_AZALEA_TOTODILE:
    case TRAINER_RIVAL_AZALEA_CYNDAQUIL:
    case TRAINER_ISAAC:
    case TRAINER_DONALD:
        *base = 15;
        return 1;
    case TRAINER_BRANDON:
        *base = 20;
        return 1;
    case TRAINER_VICTORIA:
    case TRAINER_SAMANTHA:
        *base = 22;
        return 1;
    case TRAINER_WHITNEY:
        *base = 25;
        return 1;
    default:
        return 0;
    }
}

#endif
