#include "global.h"
#include "crystal_phone.h"
#include "event_data.h"
#include "rtc.h"
#include "time_events.h"
#include "field_specials.h"
#include "lottery_corner.h"
#include "dewford_trend.h"
#include "fruit_tree.h"
#include "tv.h"
#include "field_weather.h"
#include "berry.h"
#include "bug_catching_contest.h"
#include "clock.h"
#include "main.h"
#include "match_call.h"
#include "overworld.h"
#include "string_util.h"
#include "text.h"
#include "wallclock.h"

static void UpdatePerDay(struct Time *localTime);
static void UpdatePerMinute(struct Time *localTime);

void InitTimeBasedEvents(void)
{
    FlagSet(FLAG_SYS_CLOCK_SET);
    RtcCalcLocalTime();
    gSaveBlock2Ptr->lastBerryTreeUpdate = gLocalTime;
    VarSet(VAR_DAYS, gLocalTime.days);
}

void DoTimeBasedEvents(void)
{
    // Emerald starts the day counter when the clock is set; Crystal's intro
    // sets the clock without it, so start it here (also for saves made before
    // this fix). Without it no day ever passed: fruit trees never regrew and
    // the daily events (Kurt, Buena, the Bug-Catching Contest...) never reset.
    if (!FlagGet(FLAG_SYS_CLOCK_SET))
        InitTimeBasedEvents();
    if (!InPokemonCenter())
    {
        RtcCalcLocalTime();
        UpdatePerDay(&gLocalTime);
        UpdatePerMinute(&gLocalTime);
    }
}

static void UpdatePerDay(struct Time *localTime)
{
    u16 *days = GetVarPointer(VAR_DAYS);
    u16 daysSince;

    // Compare as signed day counts: the clock can read before the day it was
    // set (a device clock moved back), and VAR_DAYS then holds a negative day.
    if ((s16)*days > localTime->days)
    {
        *days = localTime->days; // the clock went back: count new days from here
    }
    else if ((s16)*days != localTime->days)
    {
        daysSince = localTime->days - *days;
        ClearDailyFlags();
        SetFruitTreeMetatiles(TRUE);
        Crystal_UpdateFruitTreeSprites();
        UpdateDewfordTrendPerDay(daysSince);
        UpdateTVShowsPerDay(daysSince);
        UpdateWeatherPerDay(daysSince);
        UpdatePartyPokerusTime(daysSince);
        UpdateMirageRnd(daysSince);
        //UpdateBirchState(daysSince);
        UpdateFrontierManiac(daysSince);
        UpdateFrontierGambler(daysSince);
        SetShoalItemFlag(daysSince);
        CrystalPhoneGiftNewDay();
        // Original Lucky Number updates lazily on clerk/radio queries.
        *days = localTime->days;
    }
}

static void UpdatePerMinute(struct Time *localTime)
{
    struct Time difference;
    int minutes;

    CalcTimeDifference(&difference, &gSaveBlock2Ptr->lastBerryTreeUpdate, localTime);
    minutes = 24 * 60 * difference.days + 60 * difference.hours + difference.minutes;
    if (minutes != 0)
    {
        if (minutes >= 0)
        {
            BerryTreeTimeUpdate(minutes);
            gSaveBlock2Ptr->lastBerryTreeUpdate = *localTime;
        }
    }
}

static void ReturnFromStartWallClock(void)
{
    InitTimeBasedEvents();
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

void StartWallClock(void)
{
    SetMainCallback2(CB2_StartWallClock);
    gMain.savedCallback = ReturnFromStartWallClock;
}

u8* WriteTimeString(u8 *dest, u8 hours, u8 minutes, bool8 twentyFourHourMode, bool8 shouldWriteAMPM)
{
    bool8 isPM = FALSE;

    if (!twentyFourHourMode)
    {
        if (hours == 0)
        {
            hours = 12;
        }
        else if (hours == 12)
        {
            isPM = TRUE;
        }
        else if (hours > 12)
        {
            isPM = TRUE;
            hours -= 12;
        }
    }

    dest = ConvertIntToDecimalStringN(dest, hours, STR_CONV_MODE_LEFT_ALIGN, (hours >= 10) ? 2 : 1);
    *dest++ = CHAR_COLON;
    dest = ConvertIntToDecimalStringN(dest, minutes, STR_CONV_MODE_LEADING_ZEROS, 2);

    if (!twentyFourHourMode && shouldWriteAMPM)
    {
        *dest++ = CHAR_SPACE;

        if (isPM)
            *dest++ = CHAR_P;
        else
            *dest++ = CHAR_A;

        *dest++ = CHAR_M;
    }
    *dest = EOS;

    return dest;
}

void WriteCurrentTimeStringToStrVar1(void)
{
    WriteTimeString(gStringVar1, gLocalTime.hours, gLocalTime.minutes, gSaveBlock2Ptr->twentyFourHourClock, TRUE);
}

void SetDayOfWeek(void)
{
    RtcSetDayOfWeek(gSpecialVar_0x8004);
    InitTimeBasedEvents();
}

// The player moves the clock from the Pokégear's clock card. Times noted from
// the old clock move with it, so a Bug-Catching Contest keeps the minutes it
// had left and nothing sees a jump.
void AdjustClock(s8 dayOfWeekDelta, s8 hourDelta, s8 minuteDelta)
{
    struct Time before, sinceUpdate;
    s32 moved;

    RtcCalcLocalTime();
    before = gLocalTime;
    moved = RtcAdjustLocalTime(dayOfWeekDelta, hourDelta, minuteDelta);

    gBugCatchingContestStartSeconds += moved;
    CalcTimeDifference(&sinceUpdate, &gSaveBlock2Ptr->lastBerryTreeUpdate, &before);
    CalcTimeDifference(&gSaveBlock2Ptr->lastBerryTreeUpdate, &sinceUpdate, &gLocalTime);
    AdjustMatchCallMinutes(moved / 60);
}
