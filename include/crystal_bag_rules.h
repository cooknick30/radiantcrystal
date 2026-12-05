#ifndef GUARD_CRYSTAL_BAG_RULES_H
#define GUARD_CRYSTAL_BAG_RULES_H

#include "gba/types.h"
#include "constants/items.h"

#define CRYSTAL_BAG_LAYOUT_MARKER 0x4342
#define CRYSTAL_ITEM_CAPACITY 20
#define CRYSTAL_BALL_CAPACITY 12
#define CRYSTAL_KEY_CAPACITY 25

static bool8 CrystalIsOriginalBerry(u16 item)
{
    return item >= ITEM_CHERI_BERRY && item <= ITEM_SITRUS_BERRY;
}

static bool8 CrystalIsOriginalHealingItem(u16 item)
{
    return CrystalIsOriginalBerry(item) || item == ITEM_BERRY_JUICE;
}

struct CrystalBagSlot { u16 itemId; u16 quantity; };
struct CrystalBagMigration
{
    struct CrystalBagSlot items[CRYSTAL_ITEM_CAPACITY];
    struct CrystalBagSlot balls[CRYSTAL_BALL_CAPACITY];
    struct CrystalBagSlot keys[CRYSTAL_KEY_CAPACITY];
};

// Original PutItemInPocket fills matching99-unit stacks then unused slots.
// All quantities here are decoded; the caller commits only a complete result.
static bool8 CrystalAppendBagSlots(struct CrystalBagSlot *slots, u8 capacity, u16 item, u16 quantity)
{
    u8 i;
    u16 room, add;
    if (item == ITEM_NONE || quantity == 0)
        return item == ITEM_NONE && quantity == 0;
    for (i = 0; i < capacity && quantity; i++)
    {
        if (slots[i].itemId == item)
        {
            room = 99 - slots[i].quantity;
            add = quantity < room ? quantity : room;
            slots[i].quantity += add;
            quantity -= add;
        }
    }
    for (i = 0; i < capacity && quantity; i++)
    {
        if (slots[i].itemId == ITEM_NONE)
        {
            add = quantity < 99 ? quantity : 99;
            slots[i].itemId = item;
            slots[i].quantity = add;
            quantity -= add;
        }
    }
    return quantity == 0;
}

static bool8 CrystalBerryShouldHeal(u16 hp, u16 maxHP)
{
    return hp != 0 && (u32)hp * 2 < maxHP;
}

#endif
