#ifndef GUARD_CRYSTAL_TRAINER_RULES_H
#define GUARD_CRYSTAL_TRAINER_RULES_H

#include "gba/types.h"
#include "crystal_trainers.h"

// Original TrainerClassDVs, in Attack/Defense/Speed/Special order, for every
// trainer ported from Crystal. Other trainers keep the engine's fixed IVs.
static inline bool8 CrystalChapterTrainerDVs(u16 trainerNum, u8 dvs[4])
{
    const struct CrystalTrainerClassInfo *info = GetCrystalTrainerClassInfo(trainerNum);
    u8 i;

    if (info == NULL)
        return 0;
    for (i = 0; i < 4; i++)
        dvs[i] = info->dvs[i];
    return 1;
}

#endif // GUARD_CRYSTAL_TRAINER_RULES_H
