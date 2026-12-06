// Game corner specials for scripts converted from pret/pokecrystal
// (porting/crystal_port): coin checks, the coin and money boxes, and
// starting Crystal's slot machine and card flip.
#include "global.h"
#include "coins.h"
#include "crystal_slots.h"
#include "event_data.h"
#include "item.h"
#include "main.h"
#include "money.h"
#include "overworld.h"
#include "script.h"
#include "task.h"
#include "constants/items.h"

// Crystal's checkcoins / checkmoney results
#define HAVE_MORE   0
#define HAVE_AMOUNT 1
#define HAVE_LESS   2

// Where Crystal draws its coin (and money) boxes: the top right of the screen.
#define BOX_X 20
#define MONEY_BOX_Y 0
#define COIN_BOX_Y_ALONE 0
#define COIN_BOX_Y_UNDER_MONEY 4

enum
{
    BOXES_COINS = 1,
    BOXES_MONEY_AND_COINS,
};

#define tBoxes data[0]

// checkcoins VAR_0x8004: HAVE_MORE, HAVE_AMOUNT or HAVE_LESS, as in Crystal.
u16 Crystal_CheckCoins(void)
{
    u16 coins = GetCoins();

    if (coins > gSpecialVar_0x8004)
        return HAVE_MORE;
    if (coins == gSpecialVar_0x8004)
        return HAVE_AMOUNT;
    return HAVE_LESS;
}

// Crystal draws the balance boxes into the text box's tilemap, so closetext
// wipes them. Here they are windows: this task takes them down once the
// script that showed them has finished.
static void Task_HideBalanceBoxesAfterScript(u8 taskId)
{
    if (gMain.callback2 != CB2_Overworld)
    {
        // Another screen (a party menu) took over and freed the windows.
        DestroyTask(taskId);
        return;
    }
    if (ScriptContext2_IsEnabled())
        return;
    HideCoinsWindow();
    if (gTasks[taskId].tBoxes == BOXES_MONEY_AND_COINS)
        HideMoneyBox();
    DestroyTask(taskId);
}

static void ShowBalanceBoxes(u8 boxes)
{
    u8 taskId = FindTaskIdByFunc(Task_HideBalanceBoxesAfterScript);

    if (taskId != 0xFF && gTasks[taskId].tBoxes == boxes)
    {
        if (boxes == BOXES_MONEY_AND_COINS)
            ChangeAmountInMoneyBox(GetMoney(&gSaveBlock1Ptr->money));
        PrintCoinsString(GetCoins());
        return;
    }
    if (taskId != 0xFF)
    {
        // The other kind of box is up: take it down first.
        HideCoinsWindow();
        if (gTasks[taskId].tBoxes == BOXES_MONEY_AND_COINS)
            HideMoneyBox();
        DestroyTask(taskId);
    }
    if (boxes == BOXES_MONEY_AND_COINS)
    {
        DrawMoneyBox(GetMoney(&gSaveBlock1Ptr->money), BOX_X, MONEY_BOX_Y);
        ShowCoinsWindow(GetCoins(), BOX_X, COIN_BOX_Y_UNDER_MONEY);
    }
    else
    {
        ShowCoinsWindow(GetCoins(), BOX_X, COIN_BOX_Y_ALONE);
    }
    taskId = CreateTask(Task_HideBalanceBoxesAfterScript, 80);
    gTasks[taskId].tBoxes = boxes;
}

// special DisplayCoinCaseBalance
void Crystal_DisplayCoinCaseBalance(void)
{
    ShowBalanceBoxes(BOXES_COINS);
}

// special DisplayMoneyAndCoinBalance (the coin vendor)
void Crystal_DisplayMoneyAndCoinBalance(void)
{
    ShowBalanceBoxes(BOXES_MONEY_AND_COINS);
}

// The check Crystal's SlotMachine and CardFlip specials make first:
// 0 to play, 1 no coins, 2 no Coin Case.
u16 Crystal_CheckCoinsAndCoinCase(void)
{
    if (GetCoins() == 0)
        return 1;
    if (!CheckBagHasItem(ITEM_COIN_CASE, 1))
        return 2;
    return 0;
}

// special SlotMachine: VAR_0x8004 is TRUE for a lucky machine.
void Crystal_PlaySlotMachine(void)
{
    PlayCrystalSlots(gSpecialVar_0x8004 != FALSE, CB2_ReturnToFieldContinueScriptPlayMapMusic);
    ScriptContext1_Stop();
}

#undef tBoxes
