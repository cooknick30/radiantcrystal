#include "global.h"
#include "item.h"
#include "berry.h"
#include "string_util.h"
#include "text.h"
#include "event_data.h"
#include "malloc.h"
#include "secret_base.h"
#include "item_menu.h"
#include "pokeball.h"
#include "strings.h"
#include "load_save.h"
#include "item_use.h"
#include "battle_pyramid.h"
#include "battle_pyramid_bag.h"
#include "constants/items.h"
#include "constants/hold_effects.h"
#include "constants/tv.h"
#include "crystal_bag_rules.h"

extern u16 gUnknown_0203CF30[];

// this file's functions
#if !defined(NONMATCHING) && MODERN
#define static
#endif
static bool8 CheckPyramidBagHasItem(u16 itemId, u16 count);
static bool8 CheckPyramidBagHasSpace(u16 itemId, u16 count);

// EWRAM variables
EWRAM_DATA struct BagPocket gBagPockets[POCKETS_COUNT] = {0};

// rodata
#include "data/items.h"

// code
static u16 GetBagItemQuantity(u16 *quantity)
{
    return gSaveBlock2Ptr->encryptionKey ^ *quantity;
}

static void SetBagItemQuantity(u16 *quantity, u16 newValue)
{
    *quantity =  newValue ^ gSaveBlock2Ptr->encryptionKey;
}

u16 GetPCItemQuantity(u16 *quantity)
{
    return *quantity;
}

void SetPCItemQuantity(u16 *quantity, u16 newValue)
{
    *quantity = newValue;
}

void ApplyNewEncryptionKeyToBagItems(u32 newKey)
{
    u32 pocket, item;
    // Every pocket's capacity is its whole run of slots (SetBagItemsPointers).
    for (pocket = 0; pocket < POCKETS_COUNT; pocket++)
    {
        for (item = 0; item < gBagPockets[pocket].capacity; item++)
            ApplyNewEncryptionKeyToHword(&(gBagPockets[pocket].itemSlots[item].quantity), newKey);
    }
}

void ApplyNewEncryptionKeyToBagItems_(u32 newKey) // really GF?
{
    ApplyNewEncryptionKeyToBagItems(newKey);
}

// The bag's slots that do not fit SaveBlock1's own arrays follow the PC's
// extra slots (GetPCItemSlot) in the save space of the other players' secret
// bases: ITEMS, then KEY ITEMS, then POKé BALLS.
#define BAG_EXTRA_SLOTS (BAG_ITEMS_TOTAL_COUNT + BAG_KEYITEMS_TOTAL_COUNT + BAG_POKEBALLS_TOTAL_COUNT)
typedef char BagExtraSlotsFit[(PC_ITEMS_EXTRA_COUNT + BAG_EXTRA_SLOTS) * sizeof(struct ItemSlot)
                              <= sizeof(struct SecretBase) * (SECRET_BASES_COUNT - 1) ? 1 : -1];

static struct ItemSlot *GetBagExtraSlots(void)
{
    return (struct ItemSlot *)&gSaveBlock1Ptr->secretBases[1] + PC_ITEMS_EXTRA_COUNT;
}

// Save format 27 on: six pockets, each big enough that it cannot fill in
// play. BERRIES and TMs & HMs keep their SaveBlock1 arrays, APRICORNS use the
// old ITEMS array; the old KEY ITEMS and POKé BALLS arrays are unused.
void SetBagItemsPointers(void)
{
    struct ItemSlot *extra = GetBagExtraSlots();

    gBagPockets[ITEMS_POCKET].itemSlots = extra;
    gBagPockets[ITEMS_POCKET].capacity = BAG_ITEMS_TOTAL_COUNT;

    gBagPockets[KEYITEMS_POCKET].itemSlots = extra + BAG_ITEMS_TOTAL_COUNT;
    gBagPockets[KEYITEMS_POCKET].capacity = BAG_KEYITEMS_TOTAL_COUNT;

    gBagPockets[BALLS_POCKET].itemSlots = extra + BAG_ITEMS_TOTAL_COUNT + BAG_KEYITEMS_TOTAL_COUNT;
    gBagPockets[BALLS_POCKET].capacity = BAG_POKEBALLS_TOTAL_COUNT;

    gBagPockets[TMHM_POCKET].itemSlots = gSaveBlock1Ptr->bagPocket_TMHM;
    gBagPockets[TMHM_POCKET].capacity = BAG_TMHM_COUNT;

    gBagPockets[BERRIES_POCKET].itemSlots = gSaveBlock1Ptr->bagPocket_Berries;
    gBagPockets[BERRIES_POCKET].capacity = BAG_BERRIES_COUNT;

    gBagPockets[APRICORNS_POCKET].itemSlots = gSaveBlock1Ptr->bagPocket_Items;
    gBagPockets[APRICORNS_POCKET].capacity = BAG_APRICORNS_COUNT;
}

// BERRIES, APRICORNS and TMs & HMs hold one stack of a kind, kept in item
// order; the other pockets stack to 99 and open another stack after that.
bool8 PocketHoldsSingleStacks(u8 pocket)
{
    return pocket == TMHM_POCKET || pocket == BERRIES_POCKET || pocket == APRICORNS_POCKET;
}

static u16 GetPocketStackCapacity(u8 pocket)
{
    if (pocket == BERRIES_POCKET || pocket == APRICORNS_POCKET)
        return MAX_BERRY_CAPACITY;
    return MAX_BAG_ITEM_CAPACITY;
}

// The marker of the bag before format 27 (berries in ITEMS, Crystal's pocket
// sizes); every bag has it since. Kept set for anything that reads the var.
bool8 CrystalBagUsesOriginalLayout(void)
{
    return VarGet(VAR_CRYSTAL_ITEM_LAYOUT) == CRYSTAL_BAG_LAYOUT_MARKER;
}

bool8 CrystalTryMigrateBag(void)
{
    if (VarGet(VAR_CRYSTAL_ITEM_LAYOUT) == 0)
        VarSet(VAR_CRYSTAL_ITEM_LAYOUT, CRYSTAL_BAG_LAYOUT_MARKER);
    SetBagItemsPointers();
    return TRUE;
}

static void PutMigratedItem(u16 itemId, u16 quantity)
{
    u8 pocket;
    u16 i, cap, held, add;
    struct BagPocket *dest;

    if (itemId == ITEM_NONE || quantity == 0 || ItemId_GetPocket(itemId) == POCKET_NONE)
        return;
    pocket = ItemId_GetPocket(itemId) - 1;
    dest = &gBagPockets[pocket];
    cap = GetPocketStackCapacity(pocket);
    for (i = 0; i < dest->capacity && quantity != 0; i++)
    {
        if (dest->itemSlots[i].itemId == itemId)
        {
            held = GetBagItemQuantity(&dest->itemSlots[i].quantity);
            add = cap - held < quantity ? cap - held : quantity;
            SetBagItemQuantity(&dest->itemSlots[i].quantity, held + add);
            quantity -= add;
            if (PocketHoldsSingleStacks(pocket))
                return;
        }
    }
    for (i = 0; i < dest->capacity && quantity != 0; i++)
    {
        if (dest->itemSlots[i].itemId == ITEM_NONE)
        {
            add = cap < quantity ? cap : quantity;
            dest->itemSlots[i].itemId = itemId;
            SetBagItemQuantity(&dest->itemSlots[i].quantity, add);
            quantity -= add;
            if (PocketHoldsSingleStacks(pocket))
                return;
        }
    }
}

// Save format 26 -> 27 (game_build.c). Moves a bag held in SaveBlock1's five
// arrays into the six pockets of SetBagItemsPointers. Every item keeps its
// count and its order; berries and Apricorns leave ITEMS for their own
// pockets. TMs & HMs do not move.
void MigrateBagToLargePockets(void)
{
    struct OldBag
    {
        struct ItemSlot items[BAG_ITEMS_COUNT];
        struct ItemSlot berries[BAG_BERRIES_COUNT];
        struct ItemSlot keyItems[BAG_KEYITEMS_COUNT];
        struct ItemSlot balls[BAG_POKEBALLS_COUNT];
    };
    struct OldBag *old = Alloc(sizeof(*old));
    struct ItemSlot *slot;
    u16 i;

    if (old == NULL)
        return;
    memcpy(old->items, gSaveBlock1Ptr->bagPocket_Items, sizeof(old->items));
    memcpy(old->berries, gSaveBlock1Ptr->bagPocket_Berries, sizeof(old->berries));
    memcpy(old->keyItems, gSaveBlock1Ptr->bagPocket_KeyItems, sizeof(old->keyItems));
    memcpy(old->balls, gSaveBlock1Ptr->bagPocket_PokeBalls, sizeof(old->balls));

    SetBagItemsPointers();
    for (i = 0; i < POCKETS_COUNT; i++)
    {
        if (i != TMHM_POCKET)
            ClearItemSlots(gBagPockets[i].itemSlots, gBagPockets[i].capacity);
    }
    ClearItemSlots(gSaveBlock1Ptr->bagPocket_KeyItems, BAG_KEYITEMS_COUNT);
    ClearItemSlots(gSaveBlock1Ptr->bagPocket_PokeBalls, BAG_POKEBALLS_COUNT);

    slot = old->items;
    for (i = 0; i < sizeof(*old) / sizeof(struct ItemSlot); i++)
        PutMigratedItem(slot[i].itemId, GetBagItemQuantity(&slot[i].quantity));
    VarSet(VAR_CRYSTAL_ITEM_LAYOUT, CRYSTAL_BAG_LAYOUT_MARKER);
    Free(old);
}

u8 *CopyItemName(u16 itemId, u8 *dst)
{
    return StringCopy(dst, ItemId_GetName(itemId));
}

u8 *CopyItemNameHandlePlural(u16 itemId, u8 *dst, u32 quantity)
{
    if (IS_ITEM_BALL(itemId) && quantity >= 2)
    {
        dst = StringCopy(dst, ItemId_GetName(itemId));
        *(dst++) = CHAR_S;
        *dst = EOS;
    }
    else if (itemId >= ITEM_CHERI_BERRY && itemId <= ITEM_ENIGMA_BERRY && !CrystalIsOriginalBerry(itemId))
    {
        dst = GetBerryCountString(dst, gBerries[itemId - ITEM_CHERI_BERRY].name, quantity);
    }
    else
    {
        dst = StringCopy(dst, ItemId_GetName(itemId));
    }

    return dst;
}

u8 *GetBerryCountString(u8 *dst, const u8 *berryName, u32 quantity)
{
    const u8 *berryString;
    u8 *txtPtr;

    if (quantity < 2)
        berryString = gText_Berry;
    else
        berryString = gText_Berries;

    txtPtr = StringCopy(dst, berryName);
    *txtPtr = CHAR_SPACE;
    return StringCopy(txtPtr + 1, berryString);
}

bool8 IsBagPocketNonEmpty(u8 pocket)
{
    u8 i;

    for (i = 0; i < gBagPockets[pocket - 1].capacity; i++)
    {
        if (gBagPockets[pocket - 1].itemSlots[i].itemId != 0)
            return TRUE;
    }
    return FALSE;
}

bool8 CheckBagHasItem(u16 itemId, u16 count)
{
    u8 i;
    u8 pocket;

    if (ItemId_GetPocket(itemId) == 0)
        return FALSE;
    if (InBattlePyramid() || FlagGet(FLAG_STORING_ITEMS_IN_PYRAMID_BAG) == TRUE)
        return CheckPyramidBagHasItem(itemId, count);
    pocket = ItemId_GetPocket(itemId) - 1;
    // Check for item slots that contain the item
    for (i = 0; i < gBagPockets[pocket].capacity; i++)
    {
        if (gBagPockets[pocket].itemSlots[i].itemId == itemId)
        {
            u16 quantity;
            // Does this item slot contain enough of the item?
            quantity = GetBagItemQuantity(&gBagPockets[pocket].itemSlots[i].quantity);
            if (quantity >= count)
                return TRUE;
            count -= quantity;
            // Does this item slot and all previous slots contain enough of the item?
            if (count == 0)
                return TRUE;
        }
    }
    return FALSE;
}

bool8 HasAtLeastOneBerry(void)
{
    u16 i;

    for (i = FIRST_BERRY_INDEX; i < ITEM_BRIGHT_POWDER; i++)
    {
        if (CheckBagHasItem(i, 1) == TRUE)
        {
            gSpecialVar_Result = TRUE;
            return TRUE;
        }
    }
    gSpecialVar_Result = FALSE;
    return FALSE;
}

bool8 CheckBagHasSpace(u16 itemId, u16 count)
{
    u8 i, pocket;
    u16 slotCapacity, ownedCount;

    if (ItemId_GetPocket(itemId) == POCKET_NONE)
        return FALSE;

    if (InBattlePyramid() || (FlagGet(FLAG_STORING_ITEMS_IN_PYRAMID_BAG) == TRUE))
    {
        return CheckPyramidBagHasSpace(itemId, count);
    }

    pocket = ItemId_GetPocket(itemId) - 1;
    slotCapacity = GetPocketStackCapacity(pocket);

    // Check space in any existing item slots that already contain this item
    for (i = 0; i < gBagPockets[pocket].capacity; i++)
    {
        if (gBagPockets[pocket].itemSlots[i].itemId == itemId)
        {
            ownedCount = GetBagItemQuantity(&gBagPockets[pocket].itemSlots[i].quantity);
            if (ownedCount + count <= slotCapacity)
                return TRUE;
            if (PocketHoldsSingleStacks(pocket))
                return FALSE;
            count -= (slotCapacity - ownedCount);
            if (count == 0)
                break; //Should just be "return TRUE", since setting count to 0 means all the remaining checks until return will be false anyway, but that doesn't match
        }
    }

    // Check space in empty item slots
    if (count > 0) //if (count !=0) also works here; both match
    {
        for (i = 0; i < gBagPockets[pocket].capacity; i++)
        {
            if (gBagPockets[pocket].itemSlots[i].itemId == 0)
            {
                if (count > slotCapacity)
                {
                    if (PocketHoldsSingleStacks(pocket))
                        return FALSE;
                    count -= slotCapacity;
                }
                else
                {
                    count = 0; //Should just be "return TRUE", since setting count to 0 means all the remaining checks until return will be false anyway, but that doesn't match
                    break;
                }
            }
        }
        if (count > 0)    //if (count !=0) also works here; both match
            return FALSE; // No more item slots. The bag is full
    }

    return TRUE;
}

bool8 AddBagItem(u16 itemId, u16 count)
{
    u8 i;

    if (ItemId_GetPocket(itemId) == POCKET_NONE)
        return FALSE;

    // check Battle Pyramid Bag
    if (InBattlePyramid() || FlagGet(FLAG_STORING_ITEMS_IN_PYRAMID_BAG) == TRUE)
    {
        return AddPyramidBagItem(itemId, count);
    }
    else
    {
        struct BagPocket *itemPocket;
        struct ItemSlot *newItems;
        u16 slotCapacity;
        u16 ownedCount;
        u8 pocket = ItemId_GetPocket(itemId) - 1;

        itemPocket = &gBagPockets[pocket];
        newItems = AllocZeroed(itemPocket->capacity * sizeof(struct ItemSlot));
        memcpy(newItems, itemPocket->itemSlots, itemPocket->capacity * sizeof(struct ItemSlot));

        slotCapacity = GetPocketStackCapacity(pocket);

        for (i = 0; i < itemPocket->capacity; i++)
        {
            if (newItems[i].itemId == itemId)
            {
                ownedCount = GetBagItemQuantity(&newItems[i].quantity);
                // check if won't exceed max slot capacity
                if (ownedCount + count <= slotCapacity)
                {
                    // successfully added to already existing item's count
                    SetBagItemQuantity(&newItems[i].quantity, ownedCount + count);

                    // goto SUCCESS_ADD_ITEM;
                    // is equivalent but won't match

                    memcpy(itemPocket->itemSlots, newItems, itemPocket->capacity * sizeof(struct ItemSlot));
                    Free(newItems);
                    return TRUE;
                }
                else
                {
                    // try creating another instance of the item if possible
                    if (PocketHoldsSingleStacks(pocket))
                    {
                        Free(newItems);
                        return FALSE;
                    }
                    else
                    {
                        count -= slotCapacity - ownedCount;
                        SetBagItemQuantity(&newItems[i].quantity, slotCapacity);
                        // don't create another instance of the item if it's at max slot capacity and count is equal to 0
                        if (count == 0)
                        {
                            goto SUCCESS_ADD_ITEM;
                        }
                    }
                }
            }
        }

        // we're done if quantity is equal to 0
        if (count > 0)
        {
            // either no existing item was found or we have to create another instance, because the capacity was exceeded
            for (i = 0; i < itemPocket->capacity; i++)
            {
                if (newItems[i].itemId == ITEM_NONE)
                {
                    newItems[i].itemId = itemId;
                    if (count > slotCapacity)
                    {
                        // try creating a new slot with max capacity if duplicates are possible
                        if (PocketHoldsSingleStacks(pocket))
                        {
                            Free(newItems);
                            return FALSE;
                        }
                        count -= slotCapacity;
                        SetBagItemQuantity(&newItems[i].quantity, slotCapacity);
                    }
                    else
                    {
                        // created a new slot and added quantity
                        SetBagItemQuantity(&newItems[i].quantity, count);
                        goto SUCCESS_ADD_ITEM;
                    }
                }
            }

            if (count > 0)
            {
                Free(newItems);
                return FALSE;
            }
        }

        SUCCESS_ADD_ITEM:
            memcpy(itemPocket->itemSlots, newItems, itemPocket->capacity * sizeof(struct ItemSlot));
            Free(newItems);
            return TRUE;
    }
}

bool8 RemoveBagItem(u16 itemId, u16 count)
{
    u8 i;
    u16 totalQuantity = 0;

    if (ItemId_GetPocket(itemId) == POCKET_NONE || itemId == ITEM_NONE)
        return FALSE;

    // check Battle Pyramid Bag
    if (InBattlePyramid() || FlagGet(FLAG_STORING_ITEMS_IN_PYRAMID_BAG) == TRUE)
    {
        return RemovePyramidBagItem(itemId, count);
    }
    else
    {
        u8 pocket;
        u8 var;
        u16 ownedCount;
        struct BagPocket *itemPocket;

        pocket = ItemId_GetPocket(itemId) - 1;
        itemPocket = &gBagPockets[pocket];

        for (i = 0; i < itemPocket->capacity; i++)
        {
            if (itemPocket->itemSlots[i].itemId == itemId)
                totalQuantity += GetBagItemQuantity(&itemPocket->itemSlots[i].quantity);
        }

        if (totalQuantity < count)
            return FALSE;   // We don't have enough of the item

        if (CurMapIsSecretBase() == TRUE)
        {
            VarSet(VAR_SECRET_BASE_LOW_TV_FLAGS, VarGet(VAR_SECRET_BASE_LOW_TV_FLAGS) | SECRET_BASE_USED_BAG);
            VarSet(VAR_SECRET_BASE_LAST_ITEM_USED, itemId);
        }

        var = GetItemListPosition(pocket);
        if (itemPocket->capacity > var
         && itemPocket->itemSlots[var].itemId == itemId)
        {
            ownedCount = GetBagItemQuantity(&itemPocket->itemSlots[var].quantity);
            if (ownedCount >= count)
            {
                SetBagItemQuantity(&itemPocket->itemSlots[var].quantity, ownedCount - count);
                count = 0;
            }
            else
            {
                count -= ownedCount;
                SetBagItemQuantity(&itemPocket->itemSlots[var].quantity, 0);
            }

            if (GetBagItemQuantity(&itemPocket->itemSlots[var].quantity) == 0)
                itemPocket->itemSlots[var].itemId = ITEM_NONE;

            if (count == 0)
                return TRUE;
        }

        for (i = 0; i < itemPocket->capacity; i++)
        {
            if (itemPocket->itemSlots[i].itemId == itemId)
            {
                ownedCount = GetBagItemQuantity(&itemPocket->itemSlots[i].quantity);
                if (ownedCount >= count)
                {
                    SetBagItemQuantity(&itemPocket->itemSlots[i].quantity, ownedCount - count);
                    count = 0;
                }
                else
                {
                    count -= ownedCount;
                    SetBagItemQuantity(&itemPocket->itemSlots[i].quantity, 0);
                }

                if (GetBagItemQuantity(&itemPocket->itemSlots[i].quantity) == 0)
                    itemPocket->itemSlots[i].itemId = ITEM_NONE;

                if (count == 0)
                    return TRUE;
            }
        }
        return TRUE;
    }
}

u8 GetPocketByItemId(u16 itemId)
{
    return ItemId_GetPocket(itemId);
}

void ClearItemSlots(struct ItemSlot *itemSlots, u8 itemCount)
{
    u16 i;

    for (i = 0; i < itemCount; i++)
    {
        itemSlots[i].itemId = ITEM_NONE;
        SetBagItemQuantity(&itemSlots[i].quantity, 0);
    }
}

// The PC's item storage is two runs of slots in the save: Emerald's 50
// (SaveBlock1.pcItems) and PC_ITEMS_EXTRA_COUNT more in the space of the other
// players' secret bases, which this game never fills (no record mixing).
// PC_ITEMS_TOTAL_COUNT is above the number of items in the game, so the PC
// always has a slot for an item it does not hold yet.
struct ItemSlot *GetPCItemSlot(u16 slot)
{
    if (slot < PC_ITEMS_COUNT)
        return &gSaveBlock1Ptr->pcItems[slot];
    return &((struct ItemSlot *)&gSaveBlock1Ptr->secretBases[1])[slot - PC_ITEMS_COUNT];
}

void ClearExtraPCItemSlots(void)
{
    // Whole secret bases, so nothing of an old save's (empty) bases is left.
    memset(&gSaveBlock1Ptr->secretBases[1], 0, sizeof(struct SecretBase) * (SECRET_BASES_COUNT - 1));
}

static s32 FindFreePCItemSlot(void)
{
    u16 i;

    for (i = 0; i < PC_ITEMS_TOTAL_COUNT; i++)
    {
        if (GetPCItemSlot(i)->itemId == ITEM_NONE)
            return i;
    }
    return -1;
}

u16 CountUsedPCItemSlots(void)
{
    u16 usedSlots = 0;
    u16 i;

    for (i = 0; i < PC_ITEMS_TOTAL_COUNT; i++)
    {
        if (GetPCItemSlot(i)->itemId != ITEM_NONE)
            usedSlots++;
    }
    return usedSlots;
}

bool8 CheckPCHasItem(u16 itemId, u16 count)
{
    u16 i;

    for (i = 0; i < PC_ITEMS_TOTAL_COUNT; i++)
    {
        struct ItemSlot *slot = GetPCItemSlot(i);

        if (slot->itemId == itemId && GetPCItemQuantity(&slot->quantity) >= count)
            return TRUE;
    }
    return FALSE;
}

bool8 AddPCItem(u16 itemId, u16 count)
{
    u16 i;
    s32 freeSlot;
    u32 room = 0;
    u32 left;

    if (itemId == ITEM_NONE)
        return FALSE;

    // All or nothing: first see that every one of them fits.
    for (i = 0; i < PC_ITEMS_TOTAL_COUNT; i++)
    {
        struct ItemSlot *slot = GetPCItemSlot(i);

        if (slot->itemId == itemId)
            room += MAX_PC_ITEM_CAPACITY - GetPCItemQuantity(&slot->quantity);
    }
    freeSlot = FindFreePCItemSlot();
    if (freeSlot != -1)
        room += MAX_PC_ITEM_CAPACITY;
    if (count > room)
        return FALSE;

    // Slots that already hold this item first, then a new one.
    left = count;
    for (i = 0; i < PC_ITEMS_TOTAL_COUNT && left != 0; i++)
    {
        struct ItemSlot *slot = GetPCItemSlot(i);

        if (slot->itemId == itemId)
        {
            u32 owned = GetPCItemQuantity(&slot->quantity);
            u32 add = MAX_PC_ITEM_CAPACITY - owned;

            if (add > left)
                add = left;
            SetPCItemQuantity(&slot->quantity, owned + add);
            left -= add;
        }
    }
    if (left != 0)
    {
        struct ItemSlot *slot = GetPCItemSlot(freeSlot);

        slot->itemId = itemId;
        SetPCItemQuantity(&slot->quantity, left);
    }
    return TRUE;
}

void RemovePCItem(u16 itemId, u16 count)
{
    u16 i;

    if (itemId == ITEM_NONE)
        return;

    for (i = 0; i < PC_ITEMS_TOTAL_COUNT; i++)
    {
        struct ItemSlot *slot = GetPCItemSlot(i);

        if (slot->itemId == itemId)
        {
            u16 quantity = GetPCItemQuantity(&slot->quantity);

            if (quantity < count)
                quantity = 0;
            else
                quantity -= count;
            SetPCItemQuantity(&slot->quantity, quantity);
            if (quantity == 0)
                slot->itemId = ITEM_NONE;
            return;
        }
    }
}

// Closes the gaps, keeping the order.
void CompactPCItems(void)
{
    u16 i;
    u16 to = 0;

    for (i = 0; i < PC_ITEMS_TOTAL_COUNT; i++)
    {
        struct ItemSlot *slot = GetPCItemSlot(i);

        if (slot->itemId != ITEM_NONE)
        {
            if (to != i)
            {
                *GetPCItemSlot(to) = *slot;
                slot->itemId = ITEM_NONE;
                SetPCItemQuantity(&slot->quantity, 0);
            }
            to++;
        }
    }
}

// MoveItemSlotInList for the PC's slots (see GetPCItemSlot).
void MovePCItemSlot(u16 from, u16 to)
{
    if (from != to)
    {
        s32 i;
        struct ItemSlot moved = *GetPCItemSlot(from);

        if (to > from)
        {
            to--;
            for (i = from; i < to; i++)
                *GetPCItemSlot(i) = *GetPCItemSlot(i + 1);
        }
        else
        {
            for (i = from; i > to; i--)
                *GetPCItemSlot(i) = *GetPCItemSlot(i - 1);
        }
        *GetPCItemSlot(to) = moved;
    }
}

void SwapRegisteredBike(void)
{
    switch (gSaveBlock1Ptr->registeredItem)
    {
    case ITEM_MACH_BIKE:
        gSaveBlock1Ptr->registeredItem = ITEM_ACRO_BIKE;
        break;
    case ITEM_ACRO_BIKE:
        gSaveBlock1Ptr->registeredItem = ITEM_MACH_BIKE;
        break;
    }
}

u16 BagGetItemIdByPocketPosition(u8 pocketId, u16 pocketPos)
{
    return gBagPockets[pocketId - 1].itemSlots[pocketPos].itemId;
}

u16 BagGetQuantityByPocketPosition(u8 pocketId, u16 pocketPos)
{
    return GetBagItemQuantity(&gBagPockets[pocketId - 1].itemSlots[pocketPos].quantity);
}

static void SwapItemSlots(struct ItemSlot *a, struct ItemSlot *b)
{
    struct ItemSlot temp;
    SWAP(*a, *b, temp);
}

// Closes the gaps, keeping the order (one pass: ITEMS has 250 slots).
void CompactItemsInBagPocket(struct BagPocket *bagPocket)
{
    u16 i, kept = 0;

    for (i = 0; i < bagPocket->capacity; i++)
    {
        if (GetBagItemQuantity(&bagPocket->itemSlots[i].quantity) != 0)
        {
            if (i != kept)
                SwapItemSlots(&bagPocket->itemSlots[i], &bagPocket->itemSlots[kept]);
            kept++;
        }
    }
}

void SortBerriesOrTMHMs(struct BagPocket *bagPocket)
{
    u16 i, j;

    for (i = 0; i < bagPocket->capacity - 1; i++)
    {
        for (j = i + 1; j < bagPocket->capacity; j++)
        {
            if (GetBagItemQuantity(&bagPocket->itemSlots[i].quantity) != 0)
            {
                if (GetBagItemQuantity(&bagPocket->itemSlots[j].quantity) == 0)
                    continue;
                if (ItemId_GetTMHMDisplayId(bagPocket->itemSlots[i].itemId) <= ItemId_GetTMHMDisplayId(bagPocket->itemSlots[j].itemId))
                    continue;
            }
            SwapItemSlots(&bagPocket->itemSlots[i], &bagPocket->itemSlots[j]);
        }
    }
}

void MoveItemSlotInList(struct ItemSlot* itemSlots_, u32 from, u32 to_)
{
    // dumb assignments needed to match
    struct ItemSlot *itemSlots = itemSlots_;
    u32 to = to_;

    if (from != to)
    {
        s16 i, count;
        struct ItemSlot firstSlot = itemSlots[from];

        if (to > from)
        {
            to--;
            for (i = from, count = to; i < count; i++)
                itemSlots[i] = itemSlots[i + 1];
        }
        else
        {
            for (i = from, count = to; i > count; i--)
                itemSlots[i] = itemSlots[i - 1];
        }
        itemSlots[to] = firstSlot;
    }
}

void ClearBag(void)
{
    u16 i;

    for (i = 0; i < POCKETS_COUNT; i++)
    {
        ClearItemSlots(gBagPockets[i].itemSlots, gBagPockets[i].capacity);
    }
}

u16 CountTotalItemQuantityInBag(u16 itemId)
{
    u16 i;
    u16 ownedCount = 0;
    struct BagPocket *bagPocket = &gBagPockets[ItemId_GetPocket(itemId) - 1];

    for (i = 0; i < bagPocket->capacity; i++)
    {
        if (bagPocket->itemSlots[i].itemId == itemId)
            ownedCount += GetBagItemQuantity(&bagPocket->itemSlots[i].quantity);
    }

    return ownedCount;
}

static bool8 CheckPyramidBagHasItem(u16 itemId, u16 count)
{
    u8 i;
    u16 *items = gSaveBlock2Ptr->frontier.pyramidBag.itemId[gSaveBlock2Ptr->frontier.lvlMode];
    u8 *quantities = gSaveBlock2Ptr->frontier.pyramidBag.quantity[gSaveBlock2Ptr->frontier.lvlMode];

    for (i = 0; i < PYRAMID_BAG_ITEMS_COUNT; i++)
    {
        if (items[i] == itemId)
        {
            if (quantities[i] >= count)
                return TRUE;

            count -= quantities[i];
            if (count == 0)
                return TRUE;
        }
    }

    return FALSE;
}

static bool8 CheckPyramidBagHasSpace(u16 itemId, u16 count)
{
    u8 i;
    u16 *items = gSaveBlock2Ptr->frontier.pyramidBag.itemId[gSaveBlock2Ptr->frontier.lvlMode];
    u8 *quantities = gSaveBlock2Ptr->frontier.pyramidBag.quantity[gSaveBlock2Ptr->frontier.lvlMode];

    for (i = 0; i < PYRAMID_BAG_ITEMS_COUNT; i++)
    {
        if (items[i] == itemId || items[i] == ITEM_NONE)
        {
            if (quantities[i] + count <= MAX_BAG_ITEM_CAPACITY)
                return TRUE;

            count = (quantities[i] + count) - MAX_BAG_ITEM_CAPACITY;
            if (count == 0)
                return TRUE;
        }
    }

    return FALSE;
}

bool8 AddPyramidBagItem(u16 itemId, u16 count)
{
    u16 i;

    u16 *items = gSaveBlock2Ptr->frontier.pyramidBag.itemId[gSaveBlock2Ptr->frontier.lvlMode];
    u8 *quantities = gSaveBlock2Ptr->frontier.pyramidBag.quantity[gSaveBlock2Ptr->frontier.lvlMode];

    u16 *newItems = Alloc(PYRAMID_BAG_ITEMS_COUNT * sizeof(u16));
    u8 *newQuantities = Alloc(PYRAMID_BAG_ITEMS_COUNT * sizeof(u8));

    memcpy(newItems, items, PYRAMID_BAG_ITEMS_COUNT * sizeof(u16));
    memcpy(newQuantities, quantities, PYRAMID_BAG_ITEMS_COUNT * sizeof(u8));

    for (i = 0; i < PYRAMID_BAG_ITEMS_COUNT; i++)
    {
        if (newItems[i] == itemId && newQuantities[i] < MAX_BAG_ITEM_CAPACITY)
        {
            newQuantities[i] += count;
            if (newQuantities[i] > MAX_BAG_ITEM_CAPACITY)
            {
                count = newQuantities[i] - MAX_BAG_ITEM_CAPACITY;
                newQuantities[i] = MAX_BAG_ITEM_CAPACITY;
            }
            else
            {
                count = 0;
            }

            if (count == 0)
                break;
        }
    }

    if (count > 0)
    {
        for (i = 0; i < PYRAMID_BAG_ITEMS_COUNT; i++)
        {
            if (newItems[i] == ITEM_NONE)
            {
                newItems[i] = itemId;
                newQuantities[i] = count;
                if (newQuantities[i] > MAX_BAG_ITEM_CAPACITY)
                {
                    count = newQuantities[i] - MAX_BAG_ITEM_CAPACITY;
                    newQuantities[i] = MAX_BAG_ITEM_CAPACITY;
                }
                else
                {
                    count = 0;
                }

                if (count == 0)
                    break;
            }
        }
    }

    if (count == 0)
    {
        memcpy(items, newItems, PYRAMID_BAG_ITEMS_COUNT * sizeof(u16));
        memcpy(quantities, newQuantities, PYRAMID_BAG_ITEMS_COUNT * sizeof(u8));
        Free(newItems);
        Free(newQuantities);
        return TRUE;
    }
    else
    {
        Free(newItems);
        Free(newQuantities);
        return FALSE;
    }
}

bool8 RemovePyramidBagItem(u16 itemId, u16 count)
{
    u16 i;

    u16 *items = gSaveBlock2Ptr->frontier.pyramidBag.itemId[gSaveBlock2Ptr->frontier.lvlMode];
    u8 *quantities = gSaveBlock2Ptr->frontier.pyramidBag.quantity[gSaveBlock2Ptr->frontier.lvlMode];

    i = gPyramidBagCursorData.cursorPosition + gPyramidBagCursorData.scrollPosition;
    if (items[i] == itemId && quantities[i] >= count)
    {
        quantities[i] -= count;
        if (quantities[i] == 0)
            items[i] = ITEM_NONE;
        return TRUE;
    }
    else
    {
        u16 *newItems = Alloc(PYRAMID_BAG_ITEMS_COUNT * sizeof(u16));
        u8 *newQuantities = Alloc(PYRAMID_BAG_ITEMS_COUNT * sizeof(u8));

        memcpy(newItems, items, PYRAMID_BAG_ITEMS_COUNT * sizeof(u16));
        memcpy(newQuantities, quantities, PYRAMID_BAG_ITEMS_COUNT * sizeof(u8));

        for (i = 0; i < PYRAMID_BAG_ITEMS_COUNT; i++)
        {
            if (newItems[i] == itemId)
            {
                if (newQuantities[i] >= count)
                {
                    newQuantities[i] -= count;
                    count = 0;
                    if (newQuantities[i] == 0)
                        newItems[i] = ITEM_NONE;
                }
                else
                {
                    count -= newQuantities[i];
                    newQuantities[i] = 0;
                    newItems[i] = ITEM_NONE;
                }

                if (count == 0)
                    break;
            }
        }

        if (count == 0)
        {
            memcpy(items, newItems, PYRAMID_BAG_ITEMS_COUNT * sizeof(u16));
            memcpy(quantities, newQuantities, PYRAMID_BAG_ITEMS_COUNT * sizeof(u8));
            Free(newItems);
            Free(newQuantities);
            return TRUE;
        }
        else
        {
            Free(newItems);
            Free(newQuantities);
            return FALSE;
        }
    }
}

static u16 SanitizeItemId(u16 itemId)
{
    if (itemId >= ITEMS_COUNT)
        return ITEM_NONE;
    else
        return itemId;
}

const u8 *ItemId_GetName(u16 itemId)
{
    return gItems[SanitizeItemId(itemId)].name;
}

u16 ItemId_GetId(u16 itemId)
{
    return gItems[SanitizeItemId(itemId)].itemId;
}

u16 ItemId_GetPrice(u16 itemId)
{
    return gItems[SanitizeItemId(itemId)].price;
}

u8 ItemId_GetHoldEffect(u16 itemId)
{
    return gItems[SanitizeItemId(itemId)].holdEffect;
}

u8 ItemId_GetHoldEffectParam(u16 itemId)
{
    return gItems[SanitizeItemId(itemId)].holdEffectParam;
}

const u8 *ItemId_GetDescription(u16 itemId)
{
    return gItems[SanitizeItemId(itemId)].description;
}

u8 ItemId_GetImportance(u16 itemId)
{
    return gItems[SanitizeItemId(itemId)].importance;
}

// unused
u8 ItemId_GetUnknownValue(u16 itemId)
{
    return gItems[SanitizeItemId(itemId)].exitsBagOnUse;
}

u8 ItemId_GetPocket(u16 itemId)
{
    if (itemId >= ITEM_CHERI_BERRY && itemId <= ITEM_ENIGMA_BERRY)
        return POCKET_BERRIES;
    if (itemId >= ITEM_RED_APRICORN && itemId <= ITEM_PNK_APRICORN)
        return POCKET_APRICORNS;
    return gItems[SanitizeItemId(itemId)].pocket;
}

bool8 ItemId_IsHM(u16 itemId)
{
    return itemId >= ITEM_HM01 && itemId < ITEM_HM01 + NUM_HIDDEN_MACHINES;
}

u16 ItemId_GetTMHMDisplayId(u16 itemId)
{
    return itemId;
}

u8 ItemId_GetType(u16 itemId)
{
    return gItems[SanitizeItemId(itemId)].type;
}

ItemUseFunc ItemId_GetFieldFunc(u16 itemId)
{
    return gItems[SanitizeItemId(itemId)].fieldUseFunc;
}

u8 ItemId_GetBattleUsage(u16 itemId)
{
    return gItems[SanitizeItemId(itemId)].battleUsage;
}

ItemUseFunc ItemId_GetBattleFunc(u16 itemId)
{
    return gItems[SanitizeItemId(itemId)].battleUseFunc;
}

u8 ItemId_GetSecondaryId(u16 itemId)
{
    return gItems[SanitizeItemId(itemId)].secondaryId;
}
