#ifndef GUARD_CRYSTAL_BATTLE_TOWER_H
#define GUARD_CRYSTAL_BATTLE_TOWER_H

// src/crystal_battle_tower.c: Crystal's Battle Tower opponent (TRAINER_CRYSTAL_BATTLE_TOWER)
void Crystal_GetBattleTowerTrainerName(u8 *dst);
u8 Crystal_GetBattleTowerTrainerClass(void);
u8 Crystal_GetBattleTowerTrainerPic(void);
void Crystal_CopyBattleTowerBattleText(bool8 playerWon);

#endif // GUARD_CRYSTAL_BATTLE_TOWER_H
