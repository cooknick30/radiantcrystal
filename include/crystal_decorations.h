#ifndef GUARD_CRYSTAL_DECORATIONS_H
#define GUARD_CRYSTAL_DECORATIONS_H

#include "constants/vars.h"

// Crystal decoration ids used by the starting room.
#define CRYSTAL_DECO_FEATHERY_BED 2
#define CRYSTAL_DECO_TOWN_MAP     16

void Crystal_ToggleDecorationsVisibility(void);
void Crystal_SetUpRoomDecorations(void);
bool8 Crystal_DescribeDecoration(void);
bool8 Crystal_DecorationsChanged(void);
void Crystal_ReloadMapAtPlayerPosition(void);
void Crystal_DoDecorationMenu(u8 taskId);

#endif // GUARD_CRYSTAL_DECORATIONS_H
