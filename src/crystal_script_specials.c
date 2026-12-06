// Specials used by scripts converted from pret/pokecrystal
// (porting/crystal_port). Each one stands in for a Crystal script command
// that has no Emerald equivalent, and returns Crystal's values so the
// converted scripts can compare against Crystal's constants unchanged.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "region_map.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/day_night.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "crystal_phone.h"
#include "phone_contact.h"

u8 GetCurrentTimeOfDay(void);

// readvar VAR_BADGES
u16 Crystal_CountBadges(void)
{
    u16 i, n = 0;

    for (i = FLAG_BADGE01_GET; i < FLAG_BADGE01_GET + NUM_BADGES; i++)
    {
        if (FlagGet(i))
            n++;
    }
    return n;
}

// readvar VAR_FACING: Crystal's DOWN 0, UP 1, LEFT 2, RIGHT 3
u16 Crystal_GetPlayerFacing(void)
{
    switch (GetPlayerFacingDirection())
    {
    case DIR_NORTH:
        return 1;
    case DIR_WEST:
        return 2;
    case DIR_EAST:
        return 3;
    default:
        return 0;
    }
}

// checktime: TIME_MORNING, TIME_DAY or TIME_NIGHT
u16 Crystal_GetTimeOfDay(void)
{
    RtcCalcLocalTime();
    return GetCurrentTimeOfDay();
}

// readvar VAR_WEEKDAY: SUNDAY 0 .. SATURDAY 6, as in Crystal
u16 Crystal_GetWeekday(void)
{
    RtcCalcLocalTime();
    return gLocalTime.dayOfWeek;
}

// getcurlandmarkname STRING_BUFFER_3
void Crystal_BufferLandmarkName(void)
{
    GetMapName(gStringVar1, gMapHeader.regionMapSectionId, 0);
}

// readvar VAR_HOUR
u16 Crystal_GetHour(void)
{
    RtcCalcLocalTime();
    return gLocalTime.hours;
}

// Buena's prize list (pokecrystal data/items/buena_prizes.asm), in the order of
// SCROLL_MULTI_BLUE_CARD_PRIZES. In: VAR_RESULT = menu index.
// Out: VAR_0x8006 = item, VAR_0x8007 = points; VAR_RESULT = FALSE for EXIT/B.
void Crystal_GetBuenaPrize(void)
{
    static const u16 sPrizes[][2] = {
        {ITEM_ULTRA_BALL, 2}, {ITEM_FULL_RESTORE, 2}, {ITEM_NUGGET, 3},
        {ITEM_RARE_CANDY, 3}, {ITEM_PROTEIN, 5}, {ITEM_IRON, 5},
        {ITEM_CARBOS, 5}, {ITEM_CALCIUM, 5}, {ITEM_HP_UP, 5},
    };
    if (gSpecialVar_Result >= ARRAY_COUNT(sPrizes))
    {
        gSpecialVar_Result = FALSE;
        return;
    }
    gSpecialVar_0x8006 = sPrizes[gSpecialVar_Result][0];
    gSpecialVar_0x8007 = sPrizes[gSpecialVar_Result][1];
    gSpecialVar_Result = TRUE;
}

// checkcellnum PHONE_BUENA
u16 Crystal_CheckBuenaCellNum(void)
{
    return CrystalPhoneHasContact(PHONE_CONTACT_BUENA);
}

// askforphonenumber PHONE_BUENA, after the yes/no in VAR_RESULT:
// 0 = registered, PHONE_CONTACTS_FULL (1), PHONE_CONTACT_REFUSED (2)
u16 Crystal_RegisterBuenaCellNum(void)
{
    if (!gSpecialVar_Result)
        return 2;
    if (CrystalPhoneHasContact(PHONE_CONTACT_BUENA) || CrystalPhoneAddContact(PHONE_CONTACT_BUENA))
        return 0;
    return 1;
}
