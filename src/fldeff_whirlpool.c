#include "global.h"
#include "event_scripts.h"
#include "fieldmap.h"
#include "field_camera.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "fldeff.h"
#include "metatile_behavior.h"
#include "party_menu.h"
#include "script.h"
#include "sound.h"
#include "task.h"
#include "constants/field_effects.h"
#include "constants/songs.h"

// Crystal's Whirlpool field move. A whirlpool is a metatile with MB_WHIRLPOOL
// (and a collision that blocks surfing). Using Whirlpool swaps it for the water
// metatile the player is surfing on, like Crystal swaps the block for plain water.
// Leaving and re-entering the map restores the whirlpool, as in Crystal.

static bool8 IsFacingWhirlpool(void)
{
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    return MetatileBehavior_IsWhirlpool(MapGridGetMetatileBehaviorAt(x, y))
        && TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING);
}

static void FieldCallback_Whirlpool(void)
{
    gFieldEffectArguments[0] = GetCursorSelectionMonId();
    ScriptContext1_SetupScript(EventScript_UseWhirlpool);
}

bool8 SetUpFieldMove_Whirlpool(void)
{
    if (IsFacingWhirlpool())
    {
        gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Whirlpool;
        return TRUE;
    }
    return FALSE;
}

static void ClearWhirlpool(void)
{
    s16 x, y;

    // gPlayerFacingPosition was filled in by CreateFieldMoveTask.
    PlayerGetDestCoords(&x, &y);
    MapGridSetMetatileIdAt(gPlayerFacingPosition.x, gPlayerFacingPosition.y, MapGridGetMetatileIdAt(x, y));
    CurrentMapDrawMetatileAt(gPlayerFacingPosition.x, gPlayerFacingPosition.y);
    PlaySE(SE_M_WHIRLPOOL);
    FieldEffectActiveListRemove(FLDEFF_USE_WHIRLPOOL);
    EnableBothScriptContexts();
}

bool8 FldEff_UseWhirlpool(void)
{
    u8 taskId = CreateFieldMoveTask();

    gTasks[taskId].data[8] = (u32)ClearWhirlpool >> 16;
    gTasks[taskId].data[9] = (u32)ClearWhirlpool;
    return FALSE;
}
