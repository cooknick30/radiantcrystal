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
