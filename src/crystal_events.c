// Crystal events that had no engine equivalent: Cianwood's photographer and
// seer, the Celebi that comes down at the Ilex Forest shrine, and the radios
// on shelves. Called from data/scripts/crystal_script_support.inc.
#include "global.h"
#include "battle.h"
#include "daycare.h"
#include "event_data.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "region_map.h"
#include "script.h"
#include "script_menu.h"
#include "sound.h"
#include "sprite.h"
#include "text.h"
#include "string_util.h"
#include "task.h"
#include "trig.h"
#include "constants/battle.h"
#include "constants/day_night.h"
#include "constants/daycare.h"
#include "constants/region_map_sections.h"
#include "constants/songs.h"
#include "constants/species.h"

// ---- special MapRadio ------------------------------------------------------

// The shelf radio saved its station's tune as the map's music; Crystal's
// ExitPokegearRadio_HandleMusic puts the map's own music back.
void Crystal_RestoreMapMusic(void)
{
    Overworld_ClearSavedMusic();
    Overworld_PlaySpecialMapMusic();
}

// ---- special PhotoStudio ---------------------------------------------------

// The Game Boy Printer's photo: the chosen Pokémon (VAR_0x8004) in a frame.
// VAR_0x8005 gets its species for the cry.
void Crystal_ShowPartyMonPic(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];

    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        mon = &gPlayerParty[0];
    gSpecialVar_0x8005 = GetMonData(mon, MON_DATA_SPECIES);
    ScriptMenu_ShowPokemonPic(gSpecialVar_0x8005, 10, 3, IsMonShiny(mon));
}

// ---- special PokeSeer (engine/events/poke_seer.asm) -------------------------

enum
{
    SEER_MET,           // SEERACTION_MET: where, when and at what level
    SEER_TRADED,        // SEERACTION_TRADED: the same, of its first trainer
    SEER_CANT_TELL,     // SEERACTION_CANT_TELL: no caught data
    SEER_LEVEL_ONLY,    // SEERACTION_LEVEL_ONLY: an event Pokémon
    SEER_EGG,
};

static const u8 sText_SeerUnknown[] = _("Unknown");
static const u8 sText_SeerUnknownLevel[] = _("???");
static const u8 sText_SeerMorning[] = _("Morning");
static const u8 sText_SeerDay[] = _("Day");
static const u8 sText_SeerNight[] = _("Night");
static const u8 *const sSeerTimes[] = {sText_SeerUnknown, sText_SeerMorning, sText_SeerDay, sText_SeerNight};

static struct Pokemon *SeerMon(void)
{
    return &gPlayerParty[gSpecialVar_0x8004 < PARTY_SIZE ? gSpecialVar_0x8004 : 0];
}

// A hatched Pokémon was met at the level it hatched at.
static u8 SeerCaughtLevel(struct Pokemon *mon)
{
    u8 level = GetMonData(mon, MON_DATA_MET_LEVEL);

    return level != 0 ? level : EGG_HATCH_LEVEL;
}

// The Pokémon in VAR_0x8004: its nickname to STR_VAR_1, where it was met to
// STR_VAR_2, and its first trainer (SEER_TRADED) or the level it was met at
// (SEER_LEVEL_ONLY) to STR_VAR_3.
u16 Crystal_PokeSeer(void)
{
    struct Pokemon *mon = SeerMon();
    u8 otName[PLAYER_NAME_LENGTH + 1];
    u8 location;

    if (GetMonData(mon, MON_DATA_IS_EGG))
        return SEER_EGG;
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGetEnd10(gStringVar1);
    location = GetMonData(mon, MON_DATA_MET_LOCATION);
    // Crystal's LANDMARK_GIFT: a Pokémon somebody handed over in a trade
    if (location == METLOC_IN_GAME_TRADE || location == METLOC_SPECIAL_EGG)
        return SEER_CANT_TELL;
    if (location == METLOC_FATEFUL_ENCOUNTER) // LANDMARK_EVENT
    {
        ConvertIntToDecimalStringN(gStringVar3, SeerCaughtLevel(mon), STR_CONV_MODE_LEFT_ALIGN, 3);
        return SEER_LEVEL_ONLY;
    }
    if (location >= MAPSEC_NONE)
        StringCopy(gStringVar2, sText_SeerUnknown);
    else
        GetMapName(gStringVar2, location, 0);
    GetMonData(mon, MON_DATA_OT_NAME, otName);
    otName[PLAYER_NAME_LENGTH] = EOS;
    if (IsOtherTrainer(GetMonData(mon, MON_DATA_OT_ID), otName))
    {
        StringCopy(gStringVar3, otName);
        return SEER_TRADED;
    }
    return SEER_MET;
}

// For "The time was ...! Its level was ...!": the time of day to STR_VAR_2,
// the level to STR_VAR_3.
void Crystal_PokeSeerTimeLevel(void)
{
    struct Pokemon *mon = SeerMon();

    StringCopy(gStringVar2, sSeerTimes[mon->box.caughtTime]);
    ConvertIntToDecimalStringN(gStringVar3, SeerCaughtLevel(mon), STR_CONV_MODE_LEFT_ALIGN, 3);
}

// SeerAdvice: which of the five closing lines, by the levels gained since
// (0 more care, 1 more confident, 2 much strength, 3 mighty, 4 impressed).
u16 Crystal_PokeSeerAdvice(void)
{
    struct Pokemon *mon = SeerMon();
    u8 gained = GetMonData(mon, MON_DATA_LEVEL) - SeerCaughtLevel(mon);  // wraps below zero, as Crystal's does

    if (gained <= 9)
        return 0;
    if (gained <= 29)
        return 1;
    if (gained <= 59)
        return 2;
    if (gained <= 89)
        return 3;
    if (gained <= 100)
        return 4;
    return 0;
}

// ---- special CelebiShrineEvent (engine/events/celebi.asm) -------------------

// Celebi comes down from the treetops in a swing that narrows, and stops in
// front of the player: 160 steps, one every third frame.
#define CELEBI_STEPS    160
#define CELEBI_CENTER_X 120
#define CELEBI_STOP_Y   92

#define tStep       data[0]
#define tFrame      data[1]
#define tSpriteId   data[2]
#define tWidth      data[3]
#define tPhase      data[4]

static void SpriteCB_Celebi(struct Sprite *sprite)
{
    UpdateMonIconFrame(sprite);
}

static void Task_CelebiShrineEvent(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *sprite = &gSprites[tSpriteId];
    s16 x;

    if (++tFrame < 3)
        return;
    tFrame = 0;
    if (++tStep > CELEBI_STEPS)
    {
        FreeAndDestroyMonIconSprite(sprite);
        FreeMonIconPalette(SPECIES_CELEBI);
        DestroyTask(taskId);
        EnableBothScriptContexts();
        return;
    }
    if (sprite->pos1.y >= CELEBI_STOP_Y)
        return;     // Crystal's FreezeCelebiPosition: it hovers there
    sprite->pos1.y++;
    if (tWidth > 58)
        tWidth -= 3;
    x = Cos(tPhase, tWidth);
    tPhase = (tPhase + 4) & 0xFF;
    sprite->hFlip = (x > sprite->pos2.x);   // the icon looks left
    sprite->pos2.x = x;
}

void Crystal_CelebiShrineEvent(void)
{
    u8 taskId, spriteId;

    LoadMonIconPalette(SPECIES_CELEBI);
    spriteId = CreateMonIcon(SPECIES_CELEBI, SpriteCB_Celebi, CELEBI_CENTER_X, -16, 0, 0, FALSE);
    if (spriteId == MAX_SPRITES)
    {
        FreeMonIconPalette(SPECIES_CELEBI);
        EnableBothScriptContexts();
        return;
    }
    gSprites[spriteId].oam.priority = 1;
    taskId = CreateTask(Task_CelebiShrineEvent, 80);
    gTasks[taskId].tSpriteId = spriteId;
    gTasks[taskId].tWidth = 128;
    gTasks[taskId].tPhase = 0;
    gSprites[spriteId].pos2.x = 128;
}

#undef tStep
#undef tFrame
#undef tSpriteId
#undef tWidth
#undef tPhase

// special CheckCaughtCelebi: BATTLERESULT_CAUGHT_CELEBI
u16 Crystal_CheckCaughtCelebi(void)
{
    return gBattleOutcome == B_OUTCOME_CAUGHT;
}
