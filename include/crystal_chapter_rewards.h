#ifndef GUARD_CRYSTAL_CHAPTER_REWARDS_H
#define GUARD_CRYSTAL_CHAPTER_REWARDS_H

#include "crystal_trainers.h"

// Original class base reward for every trainer ported from Crystal.
// Other trainer IDs keep the caller's existing reward path.
static bool8 CrystalChapterMoneyBase(u16 trainerId, u8 *base)
{
    const struct CrystalTrainerClassInfo *info = GetCrystalTrainerClassInfo(trainerId);

    if (info == NULL)
        return FALSE;
    *base = info->baseReward;
    return TRUE;
}

#endif
