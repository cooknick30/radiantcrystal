#ifndef GUARD_CRYSTAL_AI_H
#define GUARD_CRYSTAL_AI_H

// Pokémon Crystal's trainer AI (src/crystal_ai.c), used for every Crystal
// trainer in single battles between original-species Pokémon.

enum
{
    CRYSTAL_AI_ACTION_NONE,   // not a Crystal AI battle: use the Emerald AI
    CRYSTAL_AI_ACTION_MOVE,
    CRYSTAL_AI_ACTION_SWITCH,
    CRYSTAL_AI_ACTION_ITEM,
};

void CrystalAI_InitBattle(void);
bool8 CrystalAI_IsActive(u8 battler);
u8 CrystalAI_ChooseAction(u8 battler, u16 *item, u8 *slot);
bool8 CrystalAI_ChooseMove(u8 battler, u8 *slot);

#endif // GUARD_CRYSTAL_AI_H
