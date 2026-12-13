// Mom spends the money she saves for the player, as in Crystal
// (pokecrystal engine/events/mom_phone.asm, data/items/mom_phone.asm).
//
// (One difference: several list items due at once are bought on one trip.)
//
// After each trainer battle the player wins, on a map with phone service,
// she looks at her savings once. If they have reached the next amount on her
// list she buys that item (it goes to the PC) or doll (it goes to the
// bedroom's decorations), takes its price from the savings and phones.
// Once the list is done, or before the next amount is reached, she buys one
// of five everyday items whenever the savings sit exactly on the next
// multiple of 2300, which is as rare here as it is in Crystal.
//
// The dialogue is new.
#include "global.h"
#include "crystal_mom.h"
#include "event_data.h"
#include "item.h"
#include "money.h"
#include "random.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/vars.h"

#define MOM_MONEY 2300

struct MomItem
{
    u32 trigger;
    u16 cost;
    u16 item;       // ITEM_NONE: a doll
    u16 dollFlag;
    const u8 *dollName;
};

static const u8 sText_CharmanderDoll[] = _("CHARMANDER DOLL");
static const u8 sText_ClefairyDoll[] = _("CLEFAIRY DOLL");
static const u8 sText_PikachuDoll[] = _("PIKACHU DOLL");
static const u8 sText_BigSnorlaxDoll[] = _("BIG SNORLAX DOLL");

// MomItems_1: bought when the savings equal the running 2300 mark
static const struct MomItem sEverydayItems[] = {
    {0,  600, ITEM_SUPER_POTION},
    {0,   90, ITEM_ANTIDOTE},
    {0,  180, ITEM_POKE_BALL},
    {0,  450, ITEM_ESCAPE_ROPE},
    {0,  500, ITEM_GREAT_BALL},
};

// MomItems_2: bought in order, each once
static const struct MomItem sListItems[] = {
    {   900,   600, ITEM_SUPER_POTION},
    {  4000,   270, ITEM_REPEL},
    {  7000,   600, ITEM_SUPER_POTION},
    { 10000,  1800, ITEM_NONE, FLAG_DECO_CHARMANDER_DOLL, sText_CharmanderDoll},
    { 15000,  3000, ITEM_MOON_STONE},
    { 19000,   600, ITEM_SUPER_POTION},
    { 30000,  4800, ITEM_NONE, FLAG_DECO_CLEFAIRY_DOLL, sText_ClefairyDoll},
    { 40000,   900, ITEM_HYPER_POTION},
    { 50000,  8000, ITEM_NONE, FLAG_DECO_PIKACHU_DOLL, sText_PikachuDoll},
    {100000, 22800, ITEM_NONE, FLAG_DECO_BIG_SNORLAX_DOLL, sText_BigSnorlaxDoll},
};

// VAR_CRYSTAL_MOM_ITEMS: bits 0-3 Crystal's wWhichMomItem (how far down the
// list she is), bits 4-15 how many times wMomItemTriggerBalance has moved up
// from 2300. Zero, as in every save made before this existed, is Crystal's
// new-game state.
#define WHICH_MASK 0xF
#define MARK_SHIFT 4
#define MARK_MAX 0xFFF

static EWRAM_DATA bool8 sLookPending = FALSE;
static EWRAM_DATA const struct MomItem *sBought = NULL;  // the last thing bought
static EWRAM_DATA u8 sBoughtCount = 0;
static EWRAM_DATA u8 sBoughtItems = 0;
static EWRAM_DATA u8 sBoughtDolls = 0;

void CrystalMom_NoteTrainerBattleWon(void)
{
    sLookPending = TRUE;
}

// TRUE once after each trainer battle won.
bool32 CrystalMom_TakePendingLook(void)
{
    bool32 pending = sLookPending;

    sLookPending = FALSE;
    return pending;
}

static bool32 Buy(const struct MomItem *item)
{
    if (item->item != ITEM_NONE)
    {
        if (!AddPCItem(item->item, 1))
            return FALSE;       // the PC is full: she buys nothing
    }
    else
    {
        FlagSet(item->dollFlag);
    }
    RemoveMoney(&gSaveBlock1Ptr->bankedMoney, item->cost);
    sBought = item;
    return TRUE;
}

// MomTriesToBuySomething. TRUE if she bought something and is about to call.
bool32 CrystalMom_TryToBuySomething(void)
{
    u16 state = VarGet(VAR_CRYSTAL_MOM_ITEMS);
    u16 which = state & WHICH_MASK;
    u32 mark = state >> MARK_SHIFT;
    u32 savings = GetMoney(&gSaveBlock1Ptr->bankedMoney);

    // Crystal buys one list item per look. Savings that already cover several
    // (a save from before she shopped, or a big deposit) would mean a call
    // after every battle until she has caught up, so she buys all that are
    // due on the one trip and calls once.
    sBoughtCount = sBoughtItems = sBoughtDolls = 0;
    while (which < ARRAY_COUNT(sListItems)
        && GetMoney(&gSaveBlock1Ptr->bankedMoney) >= sListItems[which].trigger
        && Buy(&sListItems[which]))
    {
        sBoughtCount++;
        if (sListItems[which].item != ITEM_NONE)
            sBoughtItems++;
        else
            sBoughtDolls++;
        which++;
    }
    if (sBoughtCount != 0)
    {
        VarSet(VAR_CRYSTAL_MOM_ITEMS, (state & ~WHICH_MASK) | which);
        return TRUE;
    }
    if (which < ARRAY_COUNT(sListItems) && savings >= sListItems[which].trigger)
        return FALSE;       // due, but the PC is full

    // CheckBalance_MomItem2.check_have_2300: move the mark up past the
    // savings; only landing exactly on it buys something.
    while (mark < MARK_MAX && MOM_MONEY * (mark + 1) < savings)
        mark++;
    if (mark < MARK_MAX && MOM_MONEY * (mark + 1) == savings)
    {
        mark++;
        VarSet(VAR_CRYSTAL_MOM_ITEMS, which | (mark << MARK_SHIFT));
        if (!Buy(&sEverydayItems[Random() % ARRAY_COUNT(sEverydayItems)]))
            return FALSE;
        sBoughtCount = 1;
        return TRUE;
    }
    VarSet(VAR_CRYSTAL_MOM_ITEMS, which | (mark << MARK_SHIFT));
    return FALSE;
}

// For PhoneScript_MomBoughtItem. One purchase: its name in STR_VAR_1 and
// VAR_RESULT 0 (item) or 1 (doll). Several at once: how many in STR_VAR_1 and
// VAR_RESULT 2 (items), 3 (dolls) or 4 (both).
void CrystalMom_BufferPurchase(const struct PhoneContact *contact, bool8 incoming)
{
    (void)contact;
    (void)incoming;
    gSpecialVar_Result = 0;
    gStringVar1[0] = 0xFF;
    if (sBought == NULL)
        return;
    if (sBoughtCount > 1)
    {
        ConvertIntToDecimalStringN(gStringVar1, sBoughtCount, STR_CONV_MODE_LEFT_ALIGN, 2);
        gSpecialVar_Result = sBoughtDolls == 0 ? 2 : sBoughtItems == 0 ? 3 : 4;
    }
    else if (sBought->item != ITEM_NONE)
    {
        CopyItemName(sBought->item, gStringVar1);
    }
    else
    {
        StringCopy(gStringVar1, sBought->dollName);
        gSpecialVar_Result = 1;
    }
}
