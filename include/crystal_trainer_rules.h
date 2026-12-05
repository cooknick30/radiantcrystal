#ifndef GUARD_CRYSTAL_TRAINER_RULES_H
#define GUARD_CRYSTAL_TRAINER_RULES_H

#include "gba/types.h"
#include "constants/opponents.h"
#include "crystal_phone_trainers.h"
#include "crystal_whitney_trainers.h"

// Original TrainerClassDVs, in Attack/Defense/Speed/Special order.
// Deliberately restricted to the three original Violet Gym trainers.
static inline bool8 CrystalFirstGymTrainerDVs(u16 trainerNum, u8 dvs[4])
{
    switch (trainerNum)
    {
    case TRAINER_FALKNER:
        dvs[0] = 9;
        dvs[1] = 10;
        dvs[2] = 7;
        dvs[3] = 7;
        return 1;
    case TRAINER_ABE:
    case TRAINER_ROD:
        dvs[0] = 9;
        dvs[1] = 8;
        dvs[2] = 8;
        dvs[3] = 8;
        return 1;
    default:
        return 0;
    }
}

// Exact opening/chapter trainer IDs restored through Azalea Gym. Their class DVs
// come from original Crystal's TrainerClassDVs; other trainers keep fallback.
static inline bool8 CrystalChapterTrainerDVs(u16 trainerNum, u8 dvs[4])
{
    trainerNum = CrystalPhoneBaseTrainerId(trainerNum);
    if (CrystalWhitneyTrainerDVs(trainerNum, dvs))
        return 1;
    switch (trainerNum)
    {
    case TRAINER_JOEY_1:
    case TRAINER_MIKEY:
    case TRAINER_DON:
    case TRAINER_WADE_1:
    case TRAINER_ALBERT:
    case TRAINER_ROLAND:
    case TRAINER_HENRY:
    case TRAINER_JUSTIN:
    case TRAINER_RALPH_1:
    case TRAINER_GORDON:
    case TRAINER_PETER:
    case TRAINER_LARRY:
    case TRAINER_RAY:
    case TRAINER_BILL:
    case TRAINER_BENNY:
    case TRAINER_AL:
    case TRAINER_JOSH:
    case TRAINER_BUGSY:
        dvs[0] = 9;
        dvs[1] = 8;
        dvs[2] = 8;
        dvs[3] = 8;
        return 1;
    case TRAINER_LIZ_1:
        dvs[0] = 6;
        dvs[1] = 10;
        dvs[2] = 10;
        dvs[3] = 8;
        return 1;
    case TRAINER_DANIEL:
    case TRAINER_RUSSELL:
    case TRAINER_ANTHONY_1:
        dvs[0] = 10;
        dvs[1] = 8;
        dvs[2] = 8;
        dvs[3] = 8;
        return 1;
    case TRAINER_ROCKET_SLOWPOKE_WELL_1:
    case TRAINER_ROCKET_SLOWPOKE_WELL_3:
    case TRAINER_ROCKET_SLOWPOKE_WELL_BOSS:
        dvs[0] = 13;
        dvs[1] = 8;
        dvs[2] = 10;
        dvs[3] = 8;
        return 1;
    case TRAINER_ROCKET_SLOWPOKE_WELL_2:
        dvs[0] = 7;
        dvs[1] = 14;
        dvs[2] = 10;
        dvs[3] = 8;
        return 1;
    case TRAINER_AMY_AND_MAY:
    case TRAINER_AMY_AND_MAY_REVERSED:
        dvs[0] = 6;
        dvs[1] = 8;
        dvs[2] = 10;
        dvs[3] = 8;
        return 1;
    default:
        return CrystalFirstGymTrainerDVs(trainerNum, dvs);
    }
}

#endif // GUARD_CRYSTAL_TRAINER_RULES_H
