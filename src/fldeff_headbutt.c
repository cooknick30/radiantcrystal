#include "global.h"
#include "event_scripts.h"
#include "fldeff.h"
#include "fieldmap.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_specials.h"
#include "metatile_behavior.h"
#include "party_menu.h"
#include "script.h"
#include "sound.h"
#include "constants/field_effects.h"
#include "constants/songs.h"
#include "crystal_headbutt_data.h"

bool8 CrystalIsOpeningHeadbuttMap(void)
{
    return CrystalHeadbuttMapSet(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum) != CRYSTAL_HEADBUTT_SET_NONE;
}

bool8 CrystalGetOpeningHeadbuttInfo(u8 *set, u8 *score)
{
    s16 x, y;
    u8 originalX, originalY;
    u8 mapSet = CrystalHeadbuttMapSet(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);

    if (mapSet == CRYSTAL_HEADBUTT_SET_NONE)
        return FALSE;
    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    if (mapSet == CRYSTAL_HEADBUTT_SET_FOREST
     || (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(ROUTE34)
      && gSaveBlock1Ptr->location.mapNum == MAP_NUM(ROUTE34)))
    {
        if (!MetatileBehavior_IsHeadbuttTree(MapGridGetMetatileBehaviorAt(x, y)))
            return FALSE;
        if (set != NULL)
            *set = mapSet;
        if (score != NULL)
            *score = CrystalHeadbuttScore(x - 7 + 4, y - 7 + 4, GetPlayerTrainerIdOnesDigit());
        // These two maps still use adapted GBA geometry. The byte algorithm,
        // source encounter sets and levels are restored; source tree identity
        // equivalence requires a reviewed terrain mapping, not a stretch guess.
        return TRUE;
    }
    // GBA currentCoords include a seven-tile border. Crystal's scoring uses
    // its original map coordinate plus four; the mapping helper adds only +4.
    if (!CrystalHeadbuttMapCoordinate(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum, x - 7, y - 7, &originalX, &originalY))
        return FALSE;
    if (set != NULL)
        *set = mapSet;
    if (score != NULL)
        *score = CrystalHeadbuttScore(originalX, originalY, GetPlayerTrainerIdOnesDigit());
    return TRUE;
}

// Preserve the foundation formula outside the five explicitly audited maps.
u32 HeadbuttTreeScoreCalc(void)
{
    u32 treeIndex, pivot;
    u8 score;

    if (CrystalIsOpeningHeadbuttMap())
    {
        if (CrystalGetOpeningHeadbuttInfo(NULL, &score))
            return score;
        return TREEMON_SCORE_BAD; // The scoped encounter/availability guards deny it.
    }

    GetXYCoordsOneStepInFrontOfPlayer(&gPlayerFacingPosition.x, &gPlayerFacingPosition.y);
    treeIndex = (((gPlayerFacingPosition.x * gPlayerFacingPosition.y) + (gPlayerFacingPosition.x + gPlayerFacingPosition.y)) / 5) % 10;
    pivot = GetPlayerTrainerIdOnesDigit();
    treeIndex = (10 + treeIndex - pivot) % 10;

    if (treeIndex == 0)
    {
        return TREEMON_SCORE_RARE;
    }
    else if (treeIndex < 5)
    {
        return TREEMON_SCORE_GOOD;
    }
    else
    {
        return TREEMON_SCORE_BAD;
    }
}

static void FieldCallback_Headbutt(void)
{
    gFieldEffectArguments[0] = GetCursorSelectionMonId();
    ScriptContext1_SetupScript(EventScript_UseHeadbutt);
}

bool8 SetUpFieldMove_Headbutt(void)
{
    s16 x, y;
    u8 metatileBehavior;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    metatileBehavior = MapGridGetMetatileBehaviorAt(x, y);
    // Scoped lookup also permits four reviewed existing Route32 forest faces
    // with native NORMAL behavior. Global metatile behavior/collision is unchanged.
    if (CrystalIsOpeningHeadbuttMap()
        ? CrystalGetOpeningHeadbuttInfo(NULL, NULL)
        : MetatileBehavior_IsHeadbuttTree(metatileBehavior))
    {
        gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Headbutt;
        return TRUE;
    }
    return FALSE;
}

static void StartHeadbuttFieldEffect(void)
{
    PlaySE(SE_SUDOWOODO_SHAKE);
    FieldEffectActiveListRemove(FLDEFF_USE_HEADBUTT);
    EnableBothScriptContexts();
}

bool8 FldEff_UseHeadbutt(void)
{
    u8 taskId = CreateFieldMoveTask();
    gTasks[taskId].data[8] = (u32)StartHeadbuttFieldEffect >> 16;
    gTasks[taskId].data[9] = (u32)StartHeadbuttFieldEffect;
    return FALSE;
}
