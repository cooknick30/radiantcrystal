#ifndef GUARD_CRYSTAL_TRAINERS_H
#define GUARD_CRYSTAL_TRAINERS_H

#include "gba/types.h"
#include "constants/opponents.h"
#include "constants/crystal_trainer_classes.h"

// Original Crystal trainer class attributes (data/trainers/attributes.asm and
// dvs.asm), generated into src/data/crystal_trainer_classes.h by
// porting/crystal_trainers/convert_trainers.py.
struct CrystalTrainerClassInfo
{
    u8 dvs[4];          // Attack, Defense, Speed, Special
    u8 baseReward;      // prize money = baseReward * level of the last party member
    u16 aiFlags;        // CRYSTAL_AI_*
    u8 itemSwitchFlags; // CRYSTAL_SWITCH_* / CRYSTAL_*_USE
    u16 items[2];       // class items the AI may use
};

extern const u8 gCrystalTrainerClass[TRAINERS_COUNT];
extern const struct CrystalTrainerClassInfo gCrystalTrainerClassInfo[CRYSTAL_TRAINER_CLASS_COUNT];

// NULL for trainers that are not from Crystal (Emerald leftovers, frontier).
static inline const struct CrystalTrainerClassInfo *GetCrystalTrainerClassInfo(u16 trainerId)
{
    if (trainerId >= TRAINERS_COUNT || gCrystalTrainerClass[trainerId] == CRYSTAL_TRAINER_CLASS_NONE)
        return NULL;
    return &gCrystalTrainerClassInfo[gCrystalTrainerClass[trainerId]];
}

// data/trainers/leaders.asm: KantoGymLeaders
static inline bool8 IsCrystalKantoGymLeaderClass(u8 crystalClass)
{
    switch (crystalClass)
    {
    case CRYSTAL_TRAINER_CLASS_BROCK:
    case CRYSTAL_TRAINER_CLASS_MISTY:
    case CRYSTAL_TRAINER_CLASS_LT_SURGE:
    case CRYSTAL_TRAINER_CLASS_ERIKA:
    case CRYSTAL_TRAINER_CLASS_JANINE:
    case CRYSTAL_TRAINER_CLASS_SABRINA:
    case CRYSTAL_TRAINER_CLASS_BLAINE:
    case CRYSTAL_TRAINER_CLASS_BLUE:
        return TRUE;
    default:
        return FALSE;
    }
}

// data/trainers/leaders.asm: GymLeaders, which falls through into KantoGymLeaders.
// Decides gym victory music and the gym-battle friendship bonus.
static inline bool8 IsCrystalGymLeaderClass(u8 crystalClass)
{
    switch (crystalClass)
    {
    case CRYSTAL_TRAINER_CLASS_FALKNER:
    case CRYSTAL_TRAINER_CLASS_WHITNEY:
    case CRYSTAL_TRAINER_CLASS_BUGSY:
    case CRYSTAL_TRAINER_CLASS_MORTY:
    case CRYSTAL_TRAINER_CLASS_PRYCE:
    case CRYSTAL_TRAINER_CLASS_JASMINE:
    case CRYSTAL_TRAINER_CLASS_CHUCK:
    case CRYSTAL_TRAINER_CLASS_CLAIR:
    case CRYSTAL_TRAINER_CLASS_WILL:
    case CRYSTAL_TRAINER_CLASS_BRUNO:
    case CRYSTAL_TRAINER_CLASS_KAREN:
    case CRYSTAL_TRAINER_CLASS_KOGA:
    case CRYSTAL_TRAINER_CLASS_CHAMPION:
    case CRYSTAL_TRAINER_CLASS_RED:
        return TRUE;
    default:
        return IsCrystalKantoGymLeaderClass(crystalClass);
    }
}

static inline u8 GetCrystalTrainerClass(u16 trainerId)
{
    if (trainerId >= TRAINERS_COUNT)
        return CRYSTAL_TRAINER_CLASS_NONE;
    return gCrystalTrainerClass[trainerId];
}

#endif // GUARD_CRYSTAL_TRAINERS_H
