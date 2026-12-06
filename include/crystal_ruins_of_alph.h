#ifndef GUARD_CRYSTAL_RUINS_OF_ALPH_H
#define GUARD_CRYSTAL_RUINS_OF_ALPH_H

#include "constants/crystal_vars.h"

// Crystal's wUnownDex (Unown forms caught), one bit per letter. Taken from the
// top of the Crystal variable block; gen_flags.py fills scene variables from the bottom.
#define VAR_CRYSTAL_UNOWN_DEX_1 (CRYSTAL_VARS_START + CRYSTAL_VARS_COUNT - 2) // A-P
#define VAR_CRYSTAL_UNOWN_DEX_2 (CRYSTAL_VARS_START + CRYSTAL_VARS_COUNT - 1) // Q-Z

bool8 Crystal_TryAerodactylChamberFlash(void);
void Crystal_TryKabutoChamberEscapeRope(void);
void Crystal_RecordCaughtUnown(struct Pokemon *mon);
u16 Crystal_GetUnownCount(void);

#endif // GUARD_CRYSTAL_RUINS_OF_ALPH_H
