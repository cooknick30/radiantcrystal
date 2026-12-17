#ifndef GUARD_CRYSTAL_BAG_RULES_H
#define GUARD_CRYSTAL_BAG_RULES_H

#include "gba/types.h"
#include "constants/items.h"

#define CRYSTAL_BAG_LAYOUT_MARKER 0x4342

static bool8 CrystalIsOriginalBerry(u16 item)
{
    return item >= ITEM_CHERI_BERRY && item <= ITEM_SITRUS_BERRY;
}

static bool8 CrystalIsOriginalHealingItem(u16 item)
{
    return CrystalIsOriginalBerry(item) || item == ITEM_BERRY_JUICE;
}

static bool8 CrystalBerryShouldHeal(u16 hp, u16 maxHP)
{
    return hp != 0 && (u32)hp * 2 < maxHP;
}

#endif
