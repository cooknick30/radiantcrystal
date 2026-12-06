#include "global.h"
#include "lottery_corner.h"
#include "event_data.h"
#include "game_build.h"
#include "pokemon.h"
#include "constants/items.h"
#include "constants/flags.h"
#include "random.h"
#include "constants/species.h"
#include "string_util.h"
#include "text.h"
#include "pokemon_storage_system.h"
#include "rtc.h"

#define CRYSTAL_LOTTERY_FORMAT 0x4C31
#define VAR_CRYSTAL_LOTTERY_TIMER 0x40DA
#define CRYSTAL_LOTTERY_BOX_SLOTS 20

static u8 GetMatchingDigits(u16, u16);

static u8 DaysUntilFriday(u8 weekday)
{
    s16 days = 5 - weekday;
    return days <= 0 ? days + 7 : days;
}

// The day counter goes negative if the clock is set back before the game
// started; keep the stored day in range anyway.
static u8 LotteryDay(void)
{
    return (u16)gLocalTime.days % 140;
}

static u16 NewLuckyNumber(void)
{
    u8 low = Random() & 255;
    u8 high = Random() & 255;
    return (high << 8) | low;
}

static bool8 EnsureLotteryFormat(void)
{
    u16 timer;
    u8 day;
    if (gSaveBlock1Ptr->saveBlockMagic != SAVE_BLOCK_MAGIC)
        return FALSE;
    timer = VarGet(VAR_CRYSTAL_LOTTERY_TIMER);
    if (VarGet(VAR_POKELOT_RND2) == CRYSTAL_LOTTERY_FORMAT)
    {
        if ((timer & 255) <= 7 && (timer >> 8) < 140
            && VarGet(VAR_POKELOT_PRIZE_PLACE) >= 1
            && VarGet(VAR_POKELOT_PRIZE_PLACE) <= 140)
            return TRUE;
        // Out of range (a clock set back before the game started): restart
        // the weekly countdown from today, keeping this week's number.
        RtcCalcLocalTime();
        day = LotteryDay();
        VarSet(VAR_POKELOT_PRIZE_PLACE, day + 1);
        VarSet(VAR_CRYSTAL_LOTTERY_TIMER, (day << 8) | DaysUntilFriday(gLocalTime.dayOfWeek));
        return TRUE;
    }
    // Known old CRD1 no-lottery state only. Never delete a pending old prize,
    // unknown timer or claimed receipt. Preserve the existing low16 ID number.
    if (timer != 0 || VarGet(VAR_POKELOT_PRIZE_ITEM) != 0
        || VarGet(VAR_POKELOT_PRIZE_PLACE) != 0
        || FlagGet(FLAG_DAILY_PICKED_LOTO_TICKET)
        || FlagGet(FLAG_CRYSTAL_WEEKLY_LOTTERY_CLAIMED))
        return FALSE;
    RtcCalcLocalTime();
    day = LotteryDay();
    VarSet(VAR_POKELOT_RND2, CRYSTAL_LOTTERY_FORMAT);
    VarSet(VAR_POKELOT_PRIZE_PLACE, day + 1);
    VarSet(VAR_CRYSTAL_LOTTERY_TIMER, (day << 8) | DaysUntilFriday(gLocalTime.dayOfWeek));
    return TRUE;
}

static bool8 UpdateLuckyNumberQuery(void)
{
    u16 timer;
    u8 day, elapsed, remaining;
    if (!EnsureLotteryFormat())
        return FALSE;
    RtcCalcLocalTime();
    day = LotteryDay();
    timer = VarGet(VAR_CRYSTAL_LOTTERY_TIMER);
    elapsed = day >= (timer >> 8) ? day - (timer >> 8) : day + 140 - (timer >> 8);
    remaining = timer & 255;
    remaining = elapsed >= remaining ? 0 : remaining - elapsed;
    VarSet(VAR_CRYSTAL_LOTTERY_TIMER, (day << 8) | remaining);
    if (remaining == 0)
    {
        // Check/ResetLuckyNumberShowFlag and LoadOrRegenerateLuckyIDNumber.
        VarSet(VAR_CRYSTAL_LOTTERY_TIMER, (day << 8) | DaysUntilFriday(gLocalTime.dayOfWeek));
        FlagClear(FLAG_CRYSTAL_WEEKLY_LOTTERY_CLAIMED);
        if (VarGet(VAR_POKELOT_PRIZE_PLACE) != day + 1)
        {
            VarSet(VAR_POKELOT_RND1, NewLuckyNumber());
            VarSet(VAR_POKELOT_PRIZE_PLACE, day + 1);
        }
    }
    return TRUE;
}

void ResetLotteryCorner(void)
{
    // NewGame clears the saved vars before this initializer. Cross-new-game
    // original SRAM number reuse is not represented by this engine's save ABI.
    RtcCalcLocalTime();
    VarSet(VAR_POKELOT_RND1, NewLuckyNumber());
    VarSet(VAR_POKELOT_RND2, CRYSTAL_LOTTERY_FORMAT);
    VarSet(VAR_POKELOT_PRIZE_PLACE, LotteryDay() + 1);
    VarSet(VAR_CRYSTAL_LOTTERY_TIMER, (LotteryDay()) << 8);
    VarSet(VAR_POKELOT_PRIZE_ITEM, 0);
    FlagClear(FLAG_CRYSTAL_WEEKLY_LOTTERY_CLAIMED);
}

void SetRandomLotteryNumber(u16 i)
{
    // Retained public entry, but never generate once per elapsed day.
    (void)i;
    UpdateLuckyNumberQuery();
}

void RetrieveLotteryNumber(void)
{
    gSpecialVar_0x8007 = UpdateLuckyNumberQuery();
    gSpecialVar_Result = VarGet(VAR_POKELOT_RND1);
}

static u8 PrizeRank(u8 digits)
{
    return digits == 5 ? 1 : digits >= 3 ? 2 : digits == 2 ? 3 : 0;
}

void PickLotteryCornerTicket(void)
{
    static const u16 prizes[] = {ITEM_MASTER_BALL, ITEM_EXP_SHARE, ITEM_PP_UP};
    u16 winning, i, species, selectedSpecies = SPECIES_NONE, box = TOTAL_BOXES_COUNT;
    u8 best = 0, rank, pass, currentBox;
    gSpecialVar_0x8004 = 0;
    if (!EnsureLotteryFormat() || gPlayerPartyCount == 0)
        return; // Literal original early return, even if stored Pokemon exist.
    winning = VarGet(VAR_POKELOT_RND1);
    for (i = 0; i < gPlayerPartyCount && i < PARTY_SIZE; i++)
    {
        species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES);
        if (species == SPECIES_NONE || GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
            continue;
        rank = PrizeRank(GetMatchingDigits(winning, GetMonData(&gPlayerParty[i], MON_DATA_OT_ID)));
        if (rank != 0 && (best == 0 || rank < best))
        {
            best = rank;
            selectedSpecies = species;
        }
    }
    currentBox = gPokemonStoragePtr->currentBox;
    // Original current open box first, then boxes0..13 skipping that box.
    // The underlying GBA storage is still14x30; only the original20 slots
    // participate. The extra storage capacity is a separate unresolved port.
    if (currentBox < TOTAL_BOXES_COUNT)
    {
        for (pass = 0; pass <= TOTAL_BOXES_COUNT; pass++)
        {
            u8 selected = pass == 0 ? currentBox : pass - 1;
            if (pass != 0 && selected == currentBox)
                continue;
            for (i = 0; i < CRYSTAL_LOTTERY_BOX_SLOTS; i++)
            {
                struct BoxPokemon *mon = &gPokemonStoragePtr->boxes[selected][i];
                species = GetBoxMonData(mon, MON_DATA_SPECIES);
                if (species == SPECIES_NONE || GetBoxMonData(mon, MON_DATA_IS_EGG))
                    continue;
                rank = PrizeRank(GetMatchingDigits(winning, GetBoxMonData(mon, MON_DATA_OT_ID)));
                if (rank != 0 && (best == 0 || rank < best))
                {
                    best = rank;
                    box = selected;
                            selectedSpecies = species;
                }
            }
        }
    }
    if (best != 0)
    {
        gSpecialVar_0x8004 = best;
        gSpecialVar_0x8005 = prizes[best - 1];
        gSpecialVar_0x8006 = box == TOTAL_BOXES_COUNT ? 0 : 1;
        GetSpeciesName(gStringVar1, selectedSpecies);
    }
}

static u8 GetMatchingDigits(u16 winning, u16 otId)
{
    u8 matches = 0;
    while (matches < 5 && winning % 10 == otId % 10)
    {
        winning /= 10;
        otId /= 10;
        matches++;
    }
    return matches;
}

void SetLotteryNumber(u32 number)
{
    VarSet(VAR_POKELOT_RND1, number & 65535);
}

u32 GetLotteryNumber(void)
{
    UpdateLuckyNumberQuery();
    return VarGet(VAR_POKELOT_RND1);
}

void SetLotteryNumber16_Unused(u16 number)
{
    SetLotteryNumber(number);
}
