#include "global.h"
#include "malloc.h"
#include "battle.h"
#include "battle_setup.h"
#include "bg.h"
#include "bug_catching_contest.h"
#include "strings.h"
#include "day_night.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_screen_effect.h"
#include "frontier_util.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "item.h"
#include "load_save.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "random.h"
#include "rtc.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "text.h"
#include "text_window.h"
#include "wild_encounter.h"
#include "window.h"
#include "constants/event_objects.h"
#include "constants/event_object_movement.h"
#include "constants/flags.h"
#include "constants/frontier_util.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/trainers.h"

extern const u8 NationalPark_BugCatchingContest_Nick[];
extern const u8 NationalPark_BugCatchingContest_William[];
extern const u8 NationalPark_BugCatchingContest_Samuel[];
extern const u8 NationalPark_BugCatchingContest_Barry[];
extern const u8 NationalPark_BugCatchingContest_Ed[];
extern const u8 NationalPark_BugCatchingContest_Benny[];
extern const u8 NationalPark_BugCatchingContest_Josh[];
extern const u8 NationalPark_BugCatchingContest_Don[];
extern const u8 NationalPark_BugCatchingContest_Kipp[];
extern const u8 NationalPark_BugCatchingContest_Cindy[];
extern const u8 Route36_NationalParkGatehouse_Nick[];
extern const u8 Route36_NationalParkGatehouse_William[];
extern const u8 Route36_NationalParkGatehouse_Samuel[];
extern const u8 Route36_NationalParkGatehouse_Barry[];
extern const u8 Route36_NationalParkGatehouse_Ed[];
extern const u8 Route36_NationalParkGatehouse_Benny[];
extern const u8 Route36_NationalParkGatehouse_Josh[];
extern const u8 Route36_NationalParkGatehouse_Don[];
extern const u8 Route36_NationalParkGatehouse_Kipp[];
extern const u8 Route36_NationalParkGatehouse_Cindy[];
extern const u8 EventScript_BugContest_WhiteOut[];
extern const u8 EventScript_RanOutOfParkBalls[];
extern const u8 EventScript_BugCatchingContestTimeExpired[];
extern const u8 EventScript_CaughtButRanOutOfParkBalls[];
extern const u8 BugCatchingContest_StartMenuPrompt[];
extern const u8 gTrainerClassNames[][13];

#define WIN_QUESTION    0
#define WIN_CHOICE_MADE 1
#define WIN_STOCK_MON   2
#define WIN_NEW_MON     3

#define NUM_BUG_CONTEST_NPCS 5

// The maximum score for a mon is only 400, so shiny mons trump normal mons.
#define BUG_CONTEST_DURATION_SECONDS 1200

enum
{
    BUG_CONTEST_NPC_TRAIT_NORMAL,
    BUG_CONTEST_NPC_TRAIT_STRONG,
    BUG_CONTEST_NPC_TRAIT_SHINY,
    BUG_CONTEST_NPC_TRAIT_RARE,
};

// One of the three results a Crystal contestant can turn in.
struct CrystalBugContestResult
{
    u16 species;
    u16 score;
};

struct BugCatchingContestNPCTemplate
{
    u8 graphicsId;
    u8 trainerClass;
    const u8 *name;
    const u8 *script;
    const u8 *awardsScript;
    u8 crystalIndex; // position in Crystal's BugContestantPointers (Don = 0)
    struct CrystalBugContestResult results[3]; // data/events/bug_contest_winners.asm
};

struct BugCatchingContestNPC
{
    u8 templateId;
    u8 trait;
    u8 caughtLevel;
    u8 caughtShiny;
    u16 caughtSpecies;
    u16 score;
};

struct BugCatchingContestSwapScreen
{
    u8 cursorPos;
    u8 backgroundScrollTaskId;
    struct Pokemon *newMon;
    MainCallback returnCallback;
    struct Sprite *cursorSprite;
    struct Sprite *monIconSprites[2];
};


EWRAM_DATA u8 gNumParkBalls = 0;
EWRAM_DATA u8 gBugCatchingContestStatus = 0;
EWRAM_DATA u16 gPlayerBugCatchingContestScore = 0;
EWRAM_DATA struct Pokemon gCaughtBugCatchingContestMon = {0};
EWRAM_DATA struct BugCatchingContestNPC gBugCatchingContestNPCs[NUM_BUG_CONTEST_NPCS] = {0};
EWRAM_DATA struct BugCatchingContestSwapScreen *sSwapScreen = NULL;
EWRAM_DATA u8 gBugCatchingContestStandings[NUM_BUG_CONTEST_NPCS + 1] = {0};
static EWRAM_DATA vu8 sVBlank_DMA = 0;
EWRAM_DATA u32 gBugCatchingContestStartSeconds = 0;

static void GenerateBugCatchingContestNPCMons();
static void InitBugContestNPCs(void);
static void GenerateBugCatchingContestNPCMon(struct BugCatchingContestNPC *npc);
static int CalculateBugCatchingContestMonScore(struct Pokemon *mon);
static void SetAwardsCeremonyBugContestObjectEventScripts(void);
static void MainCallback_BugCatchingContestSwapScreen(void);
static void InitBugCatchingContestSwapScreen(void);
static void VBlank_BugCatchingContestSwapScreen(void);
static void VBlankCB_ScanlineEffects(void);
static void HBlankCB_ScanlineEffects(void);
static void InitSwapScreenSprites(void);
static void InitSwapScreenWindows(void);
static void Task_SwapScreen_WaitFadeInAskToSwap(u8 taskId);
static void SwapScreenDisplayAlreadyCaughtMessage(u8 taskId);
static void Task_SwapScreen_HandleYesNoInput(u8 taskId);
static void Task_SwapScreen_SlideChosenMonToCenter(u8 taskId);
static void Task_SwapScreen_ShowChoiceText(u8 taskId);
static void Task_SwapScreen_QuitAfterFinalText(u8 taskId);
static void SwapScreenExit(u8 taskId);
static u16 GetContestantCaughtSpecies(int contestantId);

static const u32 sSwapScreenBackgroundGfx[] = INCBIN_U32("graphics/bug_catching_contest/background_tiles.4bpp.lz");
static const u16 sSwapScreenBackgroundPalette[] = INCBIN_U16("graphics/bug_catching_contest/background_tiles.gbapal");
static const u32 sSwapScreenBackgroundTilemap[] = INCBIN_U32("graphics/bug_catching_contest/background_tilemap.bin.lz");

static const struct BgTemplate sSwapScreenBgTemplates[] = {
    {
       .bg = 0,
       .charBaseIndex = 2,
       .mapBaseIndex = 31,
       .screenSize = 0,
       .paletteMode = 0,
       .priority = 0,
       .baseTile = 0
   },
   {
       .bg = 1,
       .charBaseIndex = 1,
       .mapBaseIndex = 29,
       .screenSize = 0,
       .paletteMode = 0,
       .priority = 1,
       .baseTile = 0
   },
};

static const struct WindowTemplate sTextWindowTemplates[] = {
    {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 15,
        .width = 20,
        .height = 4,
        .paletteNum = 14,
        .baseBlock = 220,
    },
    {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 15,
        .width = 28,
        .height = 4,
        .paletteNum = 14,
        .baseBlock = 300,
    },
    {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 3,
        .width = 12,
        .height = 8,
        .paletteNum = 14,
        .baseBlock = 1,
    },
    {
        .bg = 0,
        .tilemapLeft = 17,
        .tilemapTop = 3,
        .width = 12,
        .height = 8,
        .paletteNum = 14,
        .baseBlock = 97,
    },
    DUMMY_WIN_TEMPLATE
};

static const struct WindowTemplate sYesNoWindowTemplate = {
    .bg = 0,
    .tilemapLeft = 23,
    .tilemapTop = 15,
    .width = 6,
    .height = 4,
    .paletteNum = 14,
    .baseBlock = 193,  
};

static const u8 sStockMonText[] = _("{COLOR BLUE}Stock POKéMON");
static const u8 sNewMonText[] = _("{COLOR BLUE}New POKéMON");
static const u8 sMonInfoText[] = _("{STR_VAR_1}\nLevel: {STR_VAR_2}\nHealth: {STR_VAR_3}");
static const u8 sTextKeptNewlyCaughtMon[] = _("Kept the newly-caught {STR_VAR_1} and\nreleased the stocked {STR_VAR_2}.");
static const u8 sTextKeptPreviousCaughtMon[] = _("Kept the stocked {STR_VAR_1} and\nreleased the newly-caught {STR_VAR_2}.");
static const u8 sTextAlreadyCaught[] = _("You already caught a\n{STR_VAR_1}. Switch POKéMON?");

static const u8 sName_Nick[] = _("NICK");
static const u8 sName_William[] = _("WILLIAM");
static const u8 sName_Samuel[] = _("SAMUEL");
static const u8 sName_Barry[] = _("BARRY");
static const u8 sName_Ed[] = _("ED");
static const u8 sName_Benny[] = _("BENNY");
static const u8 sName_Josh[] = _("JOSH");
static const u8 sName_Don[] = _("DON");
static const u8 sName_Kipp[] = _("KIPP");
static const u8 sName_Cindy[] = _("CINDY");

static const struct BugCatchingContestNPCTemplate sBugContestNPCTemplates[] = {
    {
        .graphicsId = OBJ_EVENT_GFX_PSYCHIC_M,
        .trainerClass = TRAINER_CLASS_COOLTRAINER,
        .name = sName_Nick,
        .script = NationalPark_BugCatchingContest_Nick,
        .awardsScript = Route36_NationalParkGatehouse_Nick,
        .crystalIndex = 2,
        .results = {{SPECIES_SCYTHER, 357}, {SPECIES_BUTTERFREE, 349}, {SPECIES_PINSIR, 368}},
    },
    {
        .graphicsId = OBJ_EVENT_GFX_MAN_1,
        .trainerClass = TRAINER_CLASS_POKEFAN,
        .name = sName_William,
        .script = NationalPark_BugCatchingContest_William,
        .awardsScript = Route36_NationalParkGatehouse_William,
        .crystalIndex = 3,
        .results = {{SPECIES_PINSIR, 332}, {SPECIES_BUTTERFREE, 324}, {SPECIES_VENONAT, 321}},
    },
    {
        .graphicsId = OBJ_EVENT_GFX_YOUNGSTER,
        .trainerClass = TRAINER_CLASS_YOUNGSTER,
        .name = sName_Samuel,
        .script = NationalPark_BugCatchingContest_Samuel,
        .awardsScript = Route36_NationalParkGatehouse_Samuel,
        .crystalIndex = 8,
        .results = {{SPECIES_WEEDLE, 270}, {SPECIES_PINSIR, 282}, {SPECIES_CATERPIE, 251}},
    },
    {
        .graphicsId = OBJ_EVENT_GFX_CAMPER,
        .trainerClass = TRAINER_CLASS_CAMPER,
        .name = sName_Barry,
        .script = NationalPark_BugCatchingContest_Barry,
        .awardsScript = Route36_NationalParkGatehouse_Barry,
        .crystalIndex = 5,
        .results = {{SPECIES_PINSIR, 366}, {SPECIES_VENONAT, 329}, {SPECIES_KAKUNA, 314}},
    },
    {
        .graphicsId = OBJ_EVENT_GFX_BUG_CATCHER,
        .trainerClass = TRAINER_CLASS_BUG_CATCHER,
        .name = sName_Ed,
        .script = NationalPark_BugCatchingContest_Ed,
        .awardsScript = Route36_NationalParkGatehouse_Ed,
        .crystalIndex = 1,
        .results = {{SPECIES_BUTTERFREE, 286}, {SPECIES_BUTTERFREE, 251}, {SPECIES_CATERPIE, 237}},
    },
    {
        .graphicsId = OBJ_EVENT_GFX_BUG_CATCHER,
        .trainerClass = TRAINER_CLASS_BUG_CATCHER,
        .name = sName_Benny,
        .script = NationalPark_BugCatchingContest_Benny,
        .awardsScript = Route36_NationalParkGatehouse_Benny,
        .crystalIndex = 4,
        .results = {{SPECIES_BUTTERFREE, 318}, {SPECIES_WEEDLE, 295}, {SPECIES_CATERPIE, 285}},
    },
    {
        .graphicsId = OBJ_EVENT_GFX_BUG_CATCHER,
        .trainerClass = TRAINER_CLASS_BUG_CATCHER,
        .name = sName_Josh,
        .script = NationalPark_BugCatchingContest_Josh,
        .awardsScript = Route36_NationalParkGatehouse_Josh,
        .crystalIndex = 7,
        .results = {{SPECIES_SCYTHER, 326}, {SPECIES_BUTTERFREE, 292}, {SPECIES_METAPOD, 282}},
    },
    {
        .graphicsId = OBJ_EVENT_GFX_BUG_CATCHER,
        .trainerClass = TRAINER_CLASS_BUG_CATCHER,
        .name = sName_Don,
        .script = NationalPark_BugCatchingContest_Don,
        .awardsScript = Route36_NationalParkGatehouse_Don,
        .crystalIndex = 0,
        .results = {{SPECIES_KAKUNA, 300}, {SPECIES_METAPOD, 285}, {SPECIES_CATERPIE, 226}},
    },
    {
        .graphicsId = OBJ_EVENT_GFX_SCHOOL_KID_M,
        .trainerClass = TRAINER_CLASS_SCHOOL_KID,
        .name = sName_Kipp,
        .script = NationalPark_BugCatchingContest_Kipp,
        .awardsScript = Route36_NationalParkGatehouse_Kipp,
        .crystalIndex = 9,
        .results = {{SPECIES_VENONAT, 267}, {SPECIES_PARAS, 254}, {SPECIES_KAKUNA, 259}},
    },
    {
        .graphicsId = OBJ_EVENT_GFX_PICNICKER,
        .trainerClass = TRAINER_CLASS_PICNICKER,
        .name = sName_Cindy,
        .script = NationalPark_BugCatchingContest_Cindy,
        .awardsScript = Route36_NationalParkGatehouse_Cindy,
        .crystalIndex = 6,
        .results = {{SPECIES_BUTTERFREE, 341}, {SPECIES_METAPOD, 301}, {SPECIES_CATERPIE, 264}},
    },
};

static const u8 sBugContestNPCCoords[][4] = {
    {22, 31, 0x22, MOVEMENT_TYPE_LOOK_AROUND},
    {32, 24, 0x22, MOVEMENT_TYPE_LOOK_AROUND},
    {11, 18, 0x00, MOVEMENT_TYPE_FACE_UP},
    {9,  13, 0x00, MOVEMENT_TYPE_FACE_DOWN_AND_UP},
    {27, 9,  0x00, MOVEMENT_TYPE_LOOK_AROUND},
    {31, 11, 0x33, MOVEMENT_TYPE_WANDER_AROUND},
    {9,  25, 0x02, MOVEMENT_TYPE_WANDER_LEFT_AND_RIGHT},
    {13, 29, 0x11, MOVEMENT_TYPE_WANDER_AROUND},
    {18, 8,  0x11, MOVEMENT_TYPE_WANDER_AROUND},
    {20, 36, 0x33, MOVEMENT_TYPE_WANDER_AROUND},
};

bool8 InBugCatchingContest(void)
{
    return gBugCatchingContestStatus != BUG_CATCHING_CONTEST_STATUS_OFF;
}

bool8 CaughtBugCatchingContestMon(void)
{
    return gBugCatchingContestStatus == BUG_CATCHING_CONTEST_STATUS_CAUGHT;
}

void SetCaughtBugCatchingContestMon(struct Pokemon *caughtMon)
{
    gBugCatchingContestStatus = BUG_CATCHING_CONTEST_STATUS_CAUGHT;
    memcpy(&gCaughtBugCatchingContestMon, caughtMon, sizeof(gCaughtBugCatchingContestMon));
}

void EnterBugCatchingContest(void)
{
    gBugCatchingContestStatus = BUG_CATCHING_CONTEST_STATUS_NOT_CAUGHT;
    gNumParkBalls = 20;
    InitBugContestNPCs();
    RtcCalcLocalTime();
    gBugCatchingContestStartSeconds = GetTotalSeconds(&gLocalTime);
}

bool8 CheckBugCatchingContestTimerExpired(void)
{
    u32 curSeconds;

    if (gBugCatchingContestStatus != BUG_CATCHING_CONTEST_STATUS_OFF
     && gMain.vblankCounter1 % 60 == 0)
    {
        // Check if 20 minutes has passsed since the contest started.
        RtcCalcLocalTime();
        curSeconds = GetTotalSeconds(&gLocalTime);
        if (curSeconds - gBugCatchingContestStartSeconds > BUG_CONTEST_DURATION_SECONDS)
        {
            ScriptContext1_SetupScript(EventScript_BugCatchingContestTimeExpired);
            return TRUE;
        }
    }

    return FALSE;
}

bool8 CopyBugCatchingContestRemainingMinutesToVar1(void)
{
    u32 curSeconds;
    int remainingSeconds;
    int remainingMinutes;

    RtcCalcLocalTime();
    curSeconds = GetTotalSeconds(&gLocalTime);
    remainingSeconds = BUG_CONTEST_DURATION_SECONDS - (curSeconds - gBugCatchingContestStartSeconds);
    if (remainingSeconds % 60 >= 30)
        remainingSeconds += 30;

    remainingMinutes = remainingSeconds / 60;
    if (remainingMinutes < 0)
        remainingMinutes = 0;

    ConvertIntToDecimalStringN(gStringVar1, remainingMinutes, 0, 3);
    return remainingMinutes > 1;
}

void GiveCaughtBugCatchingContestMon(void)
{
    if (gBugCatchingContestStatus == BUG_CATCHING_CONTEST_STATUS_CAUGHT)
    {
        gSpecialVar_0x8004 = GetContestantCaughtSpecies(NUM_BUG_CONTEST_NPCS);
        gSpecialVar_Result = GiveMonToPlayer(&gCaughtBugCatchingContestMon);
    }
    else
    {
        gSpecialVar_0x8004 = 0;
        gSpecialVar_Result = 3;
    }
}

void EndBugCatchingContest(void)
{
    int i;
    u8 ObjectEventId;

    gBugCatchingContestStatus = BUG_CATCHING_CONTEST_STATUS_OFF;
    gNumParkBalls = 0;
    memset(&gCaughtBugCatchingContestMon, 0, sizeof(gCaughtBugCatchingContestMon));
    for (i = 0; i < ARRAY_COUNT(gBugCatchingContestNPCs); i++)
        memset(&gBugCatchingContestNPCs[i], 0, sizeof(gBugCatchingContestNPCs[i]));

    for (i = 0; i < NUM_BUG_CONTEST_NPCS; i++)
    {
        if (!TryGetObjectEventIdByLocalIdAndMap(i + 1, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &ObjectEventId))
            SetTrainerMovementType(&gObjectEvents[ObjectEventId], MOVEMENT_TYPE_LOOK_AROUND);
    }
}

void TryEndBugCatchingContest(void)
{
    if (gBugCatchingContestStatus != BUG_CATCHING_CONTEST_STATUS_OFF)
    {
        EndBugCatchingContest();
        // Solo entry leaves the live party intact and does not save a backup.
        if (FlagGet(FLAG_LEFT_MONS_WITH_CONTEST_OFFICER))
        {
            gSpecialVar_0x8004 = FRONTIER_UTIL_FUNC_SAVE_PARTY;
            CallFrontierUtilFunc();
            LoadPlayerParty();
            FlagClear(FLAG_LEFT_MONS_WITH_CONTEST_OFFICER);
        }
        VarSet(VAR_BUG_CATCHING_CONTEST_STATE, 0);
        FlagClear(FLAG_IN_BUG_CATCHING_CONTEST);
    }
}

static int GetContestantScore(u32 id)
{
    if (id < NUM_BUG_CONTEST_NPCS)
        return gBugCatchingContestNPCs[id].score;
    else
        return gPlayerBugCatchingContestScore;
}

// BugContest_JudgeContestants: AI contestants are judged in Crystal's
// contestant order, then the player. A newcomer beats an equal score, so the
// player wins every tie.
static void InsertContestantStanding(u8 *standings, int *count, u8 id)
{
    int i, j;
    int score = GetContestantScore(id);

    for (i = 0; i < *count; i++)
    {
        if (score >= GetContestantScore(standings[i]))
            break;
    }
    for (j = *count; j > i; j--)
        standings[j] = standings[j - 1];
    standings[i] = id;
    (*count)++;
}

void DetermineBugCatchingContestStandings(void)
{
    int i, order, count = 0;

    if (gBugCatchingContestStatus == BUG_CATCHING_CONTEST_STATUS_CAUGHT)
        gPlayerBugCatchingContestScore = CalculateBugCatchingContestMonScore(&gCaughtBugCatchingContestMon);
    else
        gPlayerBugCatchingContestScore = 0;

    GenerateBugCatchingContestNPCMons();
    for (order = 0; order < (int)ARRAY_COUNT(sBugContestNPCTemplates); order++)
    {
        for (i = 0; i < NUM_BUG_CONTEST_NPCS; i++)
        {
            if (sBugContestNPCTemplates[gBugCatchingContestNPCs[i].templateId].crystalIndex == order)
                InsertContestantStanding(gBugCatchingContestStandings, &count, i);
        }
    }
    InsertContestantStanding(gBugCatchingContestStandings, &count, NUM_BUG_CONTEST_NPCS);

    // The converted Crystal gatehouse has its own contestant objects and scripts
    // (BugCatchingContestant1B..10B); rewriting templates 0-4 would replace the officer's.
    if (!(gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(ROUTE36_NATIONAL_PARK_GATEHOUSE)
       && gSaveBlock1Ptr->location.mapNum == MAP_NUM(ROUTE36_NATIONAL_PARK_GATEHOUSE))
     && !(gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(ROUTE35_NATIONAL_PARK_GATEHOUSE)
       && gSaveBlock1Ptr->location.mapNum == MAP_NUM(ROUTE35_NATIONAL_PARK_GATEHOUSE)))
        SetAwardsCeremonyBugContestObjectEventScripts();
}

// Crystal's SelectRandomBugContestContestants picks which five of the ten
// contestants (Crystal order: Don, Ed, Nick, William, Benny, Barry, Cindy,
// Josh, Samuel, Kipp) are in the park; judge those same five.
void SetBugCatchingContestNPCsByCrystalIndex(const u8 *crystalIndices)
{
    int i, j;

    for (i = 0; i < NUM_BUG_CONTEST_NPCS; i++)
    {
        for (j = 0; j < (int)ARRAY_COUNT(sBugContestNPCTemplates); j++)
        {
            if (sBugContestNPCTemplates[j].crystalIndex == crystalIndices[i])
                gBugCatchingContestNPCs[i].templateId = j;
        }
    }
}

void BugCatchingContestQuitPrompt(void)
{
    ScriptContext1_SetupScript(BugCatchingContest_StartMenuPrompt);
}

u16 DetermineBugCatchingContestPrize(void)
{
    int i;
    u16 item;
    int playerPlace = GetPlayerBugContestPlace();

    if (playerPlace == 1)
        item = ITEM_SUN_STONE;
    else if (playerPlace == 2)
        item = ITEM_EVERSTONE;
    else if (playerPlace == 3)
        item = ITEM_SITRUS_BERRY;
    else
        item = ITEM_ORAN_BERRY;

    CopyItemName(item, gStringVar1);
    return item;
}

void CB2_EndBugCatchingContestBattle(void)
{
    CpuFill16(0, (void*)(BG_PLTT), BG_PLTT_SIZE);
    ResetOamRange(0, 128);

    if (IsPlayerDefeated(gBattleOutcome))
    {
        ScriptContext2_RunNewScript(EventScript_BugContest_WhiteOut);
        WarpIntoMap();
        gFieldCallback = sub_80AF6F0;
        SetMainCallback2(CB2_LoadMap);
    }
    else if (gNumParkBalls > 0)
    {
        SetMainCallback2(CB2_ReturnToField);
    }
    else if (gBattleOutcome == B_OUTCOME_NO_PARK_BALLS)
    {
        ScriptContext2_RunNewScript(EventScript_RanOutOfParkBalls);
        WarpIntoMap();
        gFieldCallback = sub_80AF6F0;
        SetMainCallback2(CB2_LoadMap);
    }
    else if (gBattleOutcome == B_OUTCOME_CAUGHT)
    {
        // Player caught mon, but has no more Park Balls.
        ScriptContext1_SetupScript(EventScript_CaughtButRanOutOfParkBalls);
        ScriptContext1_Stop();
        SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
    }
}

static void InitBugContestNPCs(void)
{
    int i;
    int numSelected;
    int strongIndex, shinyIndex, rareIndex;
    u8 npcTraits[NUM_BUG_CONTEST_NPCS];
    u8 selectedNPCs[NUM_BUG_CONTEST_NPCS];
    u8 availableNPCs[ARRAY_COUNT(sBugContestNPCTemplates)] = {0};

    // First, assign traits to NPCs.
    for (i = 0; i < NUM_BUG_CONTEST_NPCS; i++)
        npcTraits[i] = BUG_CONTEST_NPC_TRAIT_NORMAL;

    // There is always one strong NPC, one that has an increased chance at catching rare
    // mons, and one that has increased chance at catching a shiny pokemon.
    strongIndex = Random() % NUM_BUG_CONTEST_NPCS;
    npcTraits[strongIndex] = BUG_CONTEST_NPC_TRAIT_STRONG;
    while (1)
    {
        shinyIndex = Random() % NUM_BUG_CONTEST_NPCS;
        if (shinyIndex != strongIndex)
        {
            npcTraits[shinyIndex] = BUG_CONTEST_NPC_TRAIT_SHINY;
            break;
        }
    };

    while (1)
    {
        rareIndex = Random() % NUM_BUG_CONTEST_NPCS;
        if (rareIndex != strongIndex && rareIndex != shinyIndex)
        {
            npcTraits[rareIndex] = BUG_CONTEST_NPC_TRAIT_RARE;
            break;
        }
    };

    // Select NPC templates.
    numSelected = 0;
    while (numSelected < NUM_BUG_CONTEST_NPCS)
    {
        int index = Random() % ARRAY_COUNT(sBugContestNPCTemplates);
        if (availableNPCs[index] == 0)
        {
            availableNPCs[index] = 1;
            selectedNPCs[numSelected] = index;
            numSelected++;
        }
    }

    // Initialize the NPC data.
    for (i = 0; i < NUM_BUG_CONTEST_NPCS; i++)
    {
        gBugCatchingContestNPCs[i].templateId = selectedNPCs[i];
        if (i == strongIndex)
            gBugCatchingContestNPCs[i].trait = BUG_CONTEST_NPC_TRAIT_STRONG;
        else if (i == shinyIndex)
            gBugCatchingContestNPCs[i].trait = BUG_CONTEST_NPC_TRAIT_SHINY;
        else if (i == rareIndex)
            gBugCatchingContestNPCs[i].trait = BUG_CONTEST_NPC_TRAIT_RARE;
        else
            gBugCatchingContestNPCs[i].trait = BUG_CONTEST_NPC_TRAIT_NORMAL;
    }
}

// This copy of the function is useful for calculating the average scores in a contest.
// Leaving it around for now.
// static void GenerateBugCatchingContestNPCMons(void)
// {
//     int i, j;
//     int num = 0;
//     int total = 0;
//     int numMax = 0;
//     int totalMax = 0;
//     int totalMin = 0;
//     int max = 0;
//     int min = 999999;
//     for (i = 0; i < 1000; i++)
//     {
//         int index = i % NUM_BUG_CONTEST_NPCS;
//         GenerateBugCatchingContestNPCMon(&gBugCatchingContestNPCs[index]);
//         num++;
//         total += gBugCatchingContestNPCs[index].score;
//         if (gBugCatchingContestNPCs[index].score > max)
//             max = gBugCatchingContestNPCs[index].score;
//         if (gBugCatchingContestNPCs[index].score < min)
//             min = gBugCatchingContestNPCs[index].score;

//         if (i % 5 == 0 && i > 0)
//         {
//             int localMax = 0;
//             int localMin = 999999;
//             for (j = 0; j < 5; j++)
//             {
//                 if (gBugCatchingContestNPCs[j].score > localMax)
//                     localMax = gBugCatchingContestNPCs[j].score;
//                 if (gBugCatchingContestNPCs[j].score < localMin)
//                     localMin = gBugCatchingContestNPCs[j].score;

//             }

//             numMax++;
//             totalMax += localMax;
//             totalMin += localMin;
//         }

//         if (i % 10 == 0 && i > 0)
//         {
//             AGBPrintf("i(%d) avg(%d) min/max(%d, %d) avg min/max(%d, %d)\n", i, total/num, min, max, totalMin/numMax, totalMax/numMax);
//         }
//     }
// }

static void GenerateBugCatchingContestNPCMons(void)
{
    int i, order;
    for (order = 0; order < (int)ARRAY_COUNT(sBugContestNPCTemplates); order++)
    {
        for (i = 0; i < NUM_BUG_CONTEST_NPCS; i++)
        {
            if (sBugContestNPCTemplates[gBugCatchingContestNPCs[i].templateId].crystalIndex == order)
                GenerateBugCatchingContestNPCMon(&gBugCatchingContestNPCs[i]);
        }
    }
}

// ComputeAIContestantScores: each contestant turns in one of their three
// fixed results at random, with 0-7 points added.
static void GenerateBugCatchingContestNPCMon(struct BugCatchingContestNPC *npc)
{
    const struct CrystalBugContestResult *result;
    u8 pick;

    do
    {
        pick = Random() & 3;
    } while (pick == 3);
    result = &sBugContestNPCTemplates[npc->templateId].results[pick];
    npc->caughtSpecies = result->species;
    npc->caughtLevel = 0;
    npc->caughtShiny = FALSE;
    npc->score = result->score + (Random() & 7);
}

// ContestScore. Crystal adds the low byte of each stat; its DVs are the GBA
// IVs halved, and each DV's bit 1 counts (Def 16, Atk 8, Special 4, Speed 1).
static u8 ContestDvBit1(struct Pokemon *mon, s32 field)
{
    return (GetMonData(mon, field) >> 2) & 1;
}

static int CalculateBugCatchingContestMonScore(struct Pokemon *mon)
{
    int score = 0;

    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
        return 0;
    score += (GetMonData(mon, MON_DATA_MAX_HP) & 0xFF) * 4;
    score += GetMonData(mon, MON_DATA_ATK) & 0xFF;
    score += GetMonData(mon, MON_DATA_DEF) & 0xFF;
    score += GetMonData(mon, MON_DATA_SPEED) & 0xFF;
    score += GetMonData(mon, MON_DATA_SPATK) & 0xFF;
    score += GetMonData(mon, MON_DATA_SPDEF) & 0xFF;
    score += ContestDvBit1(mon, MON_DATA_DEF_IV) * 16
           + ContestDvBit1(mon, MON_DATA_ATK_IV) * 8
           + ContestDvBit1(mon, MON_DATA_SPATK_IV) * 4
           + ContestDvBit1(mon, MON_DATA_SPEED_IV);
    score += (GetMonData(mon, MON_DATA_HP) & 0xFF) >> 3;
    if (GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_NONE)
        score += 1;
    return score;
}

void PlaceBugCatchingContestObjectEvents(void)
{
    int i;
    u16 coordIndex;
    const struct BugCatchingContestNPCTemplate *npcTemplate;
    struct ObjectEventTemplate *events = gSaveBlock1Ptr->objectEventTemplates;
    u8 takenCoords[ARRAY_COUNT(sBugContestNPCCoords)] = {0};

    for (i = 0; i < NUM_BUG_CONTEST_NPCS; i++)
    {
        do {
            coordIndex = Random() % ARRAY_COUNT(sBugContestNPCCoords);
        } while (takenCoords[coordIndex] != 0);

        takenCoords[coordIndex] = 1;
        npcTemplate = &sBugContestNPCTemplates[gBugCatchingContestNPCs[i].templateId];
        events[i].x = sBugContestNPCCoords[coordIndex][0];
        events[i].y = sBugContestNPCCoords[coordIndex][1];
        events[i].movementRangeX = sBugContestNPCCoords[coordIndex][2] & 0xF;
        events[i].movementRangeY = (sBugContestNPCCoords[coordIndex][2] & 0xF0) >> 8;
        events[i].movementType = sBugContestNPCCoords[coordIndex][3];
        events[i].graphicsId = npcTemplate->graphicsId;
        events[i].script = npcTemplate->script;
        
    }
}

void SetAwardsCeremonyBugContestObjectEventGraphics(void)
{
    int i;
    const struct BugCatchingContestNPCTemplate *npcTemplate;
    struct ObjectEventTemplate *events = gSaveBlock1Ptr->objectEventTemplates;

    for (i = 0; i < NUM_BUG_CONTEST_NPCS; i++)
    {
        npcTemplate = &sBugContestNPCTemplates[gBugCatchingContestNPCs[i].templateId];
        VarSet(VAR_OBJ_GFX_ID_0 + i, npcTemplate->graphicsId);
    }
}

static void SetAwardsCeremonyBugContestObjectEventScripts(void)
{
    int i;
    const struct BugCatchingContestNPCTemplate *npcTemplate;
    int playerId = NUM_BUG_CONTEST_NPCS;
    struct ObjectEventTemplate *events = gSaveBlock1Ptr->objectEventTemplates;

    for (i = 0; i < NUM_BUG_CONTEST_NPCS; i++)
    {
        npcTemplate = &sBugContestNPCTemplates[gBugCatchingContestNPCs[i].templateId];
        events[i].script = npcTemplate->awardsScript;
    }
}

static const u8 *GetContestantNamePrefix(int contestantId)
{
    static const u8 sEmptyText[] = _("");
    if (contestantId == NUM_BUG_CONTEST_NPCS)
        return sEmptyText;
    else
        return gTrainerClassNames[sBugContestNPCTemplates[gBugCatchingContestNPCs[contestantId].templateId].trainerClass];
}

static const u8 *GetContestantName(int contestantId)
{
    if (contestantId == NUM_BUG_CONTEST_NPCS)
        return gSaveBlock2Ptr->playerName;
    else
        return sBugContestNPCTemplates[gBugCatchingContestNPCs[contestantId].templateId].name;
}

static u16 GetContestantCaughtSpecies(int contestantId)
{
    if (contestantId == NUM_BUG_CONTEST_NPCS)
    {
        if (gBugCatchingContestStatus == BUG_CATCHING_CONTEST_STATUS_CAUGHT)
            return GetMonData(&gCaughtBugCatchingContestMon, MON_DATA_SPECIES);
        else
            return SPECIES_NONE;
    }
    else
    {
        return gBugCatchingContestNPCs[contestantId].caughtSpecies;
    }
}

static bool8 GetContestantCaughtShiny(int contestantId)
{
    if (contestantId == NUM_BUG_CONTEST_NPCS)
    {
        if (gBugCatchingContestStatus == BUG_CATCHING_CONTEST_STATUS_CAUGHT)
            return IsMonShiny(&gCaughtBugCatchingContestMon);
        else
            return FALSE;
    }
    else
    {
        return gBugCatchingContestNPCs[contestantId].caughtShiny;
    }
}

// engine/events/bug_contest/judging.asm text (_ContestJudging_*Text).
static void BuildBugContestPlacementStringFor(int contestantId, const u8 *format)
{
    const u8 *prefix = GetContestantNamePrefix(contestantId);

    StringCopy(gStringVar1, prefix);
    if (*prefix != EOS)
        StringAppend(gStringVar1, gText_Space);
    StringAppend(gStringVar1, GetContestantName(contestantId));
    GetSpeciesName(gStringVar2, GetContestantCaughtSpecies(contestantId));
    StringExpandPlaceholders(gStringVar4, format);
}

static void BuildBugContestPlacementString_FirstPlace(void)
{
    static const u8 sFirstPlace[] = _("This Bug-Catching\nContest winner is{PAUSE 30}…\p{STR_VAR_1},\pwho caught a\n{STR_VAR_2}!");
    BuildBugContestPlacementStringFor(gBugCatchingContestStandings[0], sFirstPlace);
}

static void BuildBugContestPlacementString_SecondPlace(void)
{
    static const u8 sSecondPlace[] = _("Placing second was\n{STR_VAR_1},\pwho caught a\n{STR_VAR_2}!");
    BuildBugContestPlacementStringFor(gBugCatchingContestStandings[1], sSecondPlace);
}

static void BuildBugContestPlacementString_ThirdPlace(void)
{
    static const u8 sThirdPlace[] = _("Placing third was\n{STR_VAR_1},\pwho caught a\n{STR_VAR_2}!");
    BuildBugContestPlacementStringFor(gBugCatchingContestStandings[2], sThirdPlace);
}

void BuildBugContestPlacementString(void)
{
    if (gSpecialVar_0x8004 == 1)
        BuildBugContestPlacementString_FirstPlace();
    else if (gSpecialVar_0x8004 == 2)
        BuildBugContestPlacementString_SecondPlace();
    else
        BuildBugContestPlacementString_ThirdPlace();
}

void CopyBugContestPlacementScoreToVar1(void)
{
    ConvertIntToDecimalStringN(gStringVar1, GetContestantScore(gBugCatchingContestStandings[gSpecialVar_0x8004 - 1]), 0, 3);
}

u8 GetPlayerBugContestPlace(void)
{
    int i;
    int playerId = NUM_BUG_CONTEST_NPCS;
    for (i = 0; i < ARRAY_COUNT(gBugCatchingContestStandings); i++)
    {
        if (gBugCatchingContestStandings[i] == playerId)
            return i + 1;
    }
}

void GetWinningBugContestSpecies(void)
{
    gSpecialVar_0x8004 = GetContestantCaughtSpecies(gBugCatchingContestStandings[0]);
    gSpecialVar_0x8005 = GetContestantCaughtShiny(gBugCatchingContestStandings[0]);
}

/////////////////////////////////
// Swapping Screen             //
/////////////////////////////////

void DoSwapBugContestMonScreen(struct Pokemon *newMon, MainCallback returnCallback)
{
    sSwapScreen = AllocZeroed(sizeof(*sSwapScreen));
    if (sSwapScreen)
    {
        sSwapScreen->newMon = newMon;
        sSwapScreen->returnCallback = returnCallback;
        SetMainCallback2(InitBugCatchingContestSwapScreen);
    }
    else
    {
        SetMainCallback2(returnCallback);
    }
}

static void Task_SwapScreen_ScrollBackground(u8 taskId)
{
    s16 i;
    u16 *data = gTasks[taskId].data;

    sVBlank_DMA = FALSE;

    for (i = 0; i < 160; i++)
    {
        if ((i / 32) & 1)
        {
            gScanlineEffectRegBuffers[0][i + 160] = data[0] >> 1;
        }
        else
        {
            gScanlineEffectRegBuffers[0][i + 160] = -(data[0] >> 1);
        }
    }

    data[0]++;
    sVBlank_DMA++;
}

static void InitBugCatchingContestSwapScreen(void)
{
    int i;

    SetVBlankCallback(NULL);
    ResetAllBgsCoordinates();
    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(0);
    ScanlineEffect_Clear();

    InitBgsFromTemplates(0, sSwapScreenBgTemplates, ARRAY_COUNT(sSwapScreenBgTemplates));
    SetBgTilemapBuffer(1, AllocZeroed(BG_SCREEN_SIZE));
    DecompressAndLoadBgGfxUsingHeap(1, sSwapScreenBackgroundGfx, 0x80, 0, 0);
    CopyToBgTilemapBuffer(1, sSwapScreenBackgroundTilemap, 0, 0);
    ResetPaletteFade();
    LoadPalette(sSwapScreenBackgroundPalette, 0, sizeof(sSwapScreenBackgroundPalette));
    DeactivateAllTextPrinters();
    InitSwapScreenWindows();
    gTextFlags.useAlternateDownArrow = 0;

    for (i = 0; i < 160; i++)
    {
        gScanlineEffectRegBuffers[0][i] = 0;
        gScanlineEffectRegBuffers[1][i] = 0;
    }

    EnableInterrupts(INTR_FLAG_HBLANK);
    sSwapScreen->backgroundScrollTaskId = CreateTask(Task_SwapScreen_ScrollBackground, 0);

    ResetSpriteData();
    FreeAllSpritePalettes();

    LoadMonIconPalettes();
    InitSwapScreenSprites();
    CopyBgTilemapBufferToVram(1);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    ShowBg(0);
    ShowBg(1);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_ScanlineEffects);
    SetHBlankCallback(HBlankCB_ScanlineEffects);
    SetMainCallback2(MainCallback_BugCatchingContestSwapScreen);
    CreateTask(Task_SwapScreen_WaitFadeInAskToSwap, 10);
}

static void MainCallback_BugCatchingContestSwapScreen(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    RunTextPrinters();
    UpdatePaletteFade();
}

static void VBlank_BugCatchingContestSwapScreen(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void VBlankCB_ScanlineEffects(void)
{
    DmaStop(0);
    VBlank_BugCatchingContestSwapScreen();
    if (sVBlank_DMA)
        DmaCopy16(3, gScanlineEffectRegBuffers[0], gScanlineEffectRegBuffers[1], 640);
}

static void HBlankCB_ScanlineEffects(void)
{
    if (REG_VCOUNT < 160)
    {
        REG_BG0HOFS = gScanlineEffectRegBuffers[1][REG_VCOUNT];
        REG_BG1HOFS = gScanlineEffectRegBuffers[1][REG_VCOUNT + 160];
    }
}

static void InitSwapScreenSprites(void)
{
    u8 spriteId;
    u32 personality;
    u16 species;

    species = GetMonData(&gCaughtBugCatchingContestMon, MON_DATA_SPECIES);
    personality = GetMonData(&gCaughtBugCatchingContestMon, MON_DATA_PERSONALITY);
    spriteId = CreateMonIcon(species, SpriteCB_MonIcon, 88, 52, 0, personality, 0);
    sSwapScreen->monIconSprites[0] = &gSprites[spriteId];
    sSwapScreen->monIconSprites[0]->oam.priority = 0;

    species = GetMonData(sSwapScreen->newMon, MON_DATA_SPECIES);
    personality = GetMonData(sSwapScreen->newMon, MON_DATA_PERSONALITY);
    spriteId = CreateMonIcon(species, SpriteCB_MonIcon, 216, 52, 0, personality, 0);
    sSwapScreen->monIconSprites[1] = &gSprites[spriteId];
    sSwapScreen->monIconSprites[1]->oam.priority = 0;
}

static void InitSwapScreenWindows(void)
{
    u8 *hpStr;
    InitWindows(sTextWindowTemplates);
    LoadMessageBoxAndBorderGfx();
    DrawStdWindowFrame(WIN_STOCK_MON, TRUE);
    DrawStdWindowFrame(WIN_NEW_MON, TRUE);

    GetSpeciesName(gStringVar1, GetMonData(&gCaughtBugCatchingContestMon, MON_DATA_SPECIES));
    ConvertIntToDecimalStringN(gStringVar2, GetMonData(&gCaughtBugCatchingContestMon, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
    hpStr = ConvertIntToDecimalStringN(gStringVar3, GetMonData(&gCaughtBugCatchingContestMon, MON_DATA_HP), STR_CONV_MODE_LEFT_ALIGN, 3);
    *(hpStr++) = CHAR_SLASH;
    ConvertIntToDecimalStringN(hpStr, GetMonData(&gCaughtBugCatchingContestMon, MON_DATA_MAX_HP), STR_CONV_MODE_LEFT_ALIGN, 3);
    AddTextPrinterParameterized5(WIN_STOCK_MON, 2, sStockMonText, GetStringCenterAlignXOffset(2, sStockMonText, 96), 1, 0, NULL, 1, 2);
    StringExpandPlaceholders(gStringVar4, sMonInfoText);
    AddTextPrinterParameterized5(WIN_STOCK_MON, 2, gStringVar4, 0, 17, 0, NULL, 1, 2);

    GetSpeciesName(gStringVar1, GetMonData(sSwapScreen->newMon, MON_DATA_SPECIES));
    ConvertIntToDecimalStringN(gStringVar2, GetMonData(sSwapScreen->newMon, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
    hpStr = ConvertIntToDecimalStringN(gStringVar3, GetMonData(sSwapScreen->newMon, MON_DATA_HP), STR_CONV_MODE_LEFT_ALIGN, 3);
    *(hpStr++) = CHAR_SLASH;
    ConvertIntToDecimalStringN(hpStr, GetMonData(sSwapScreen->newMon, MON_DATA_MAX_HP), STR_CONV_MODE_LEFT_ALIGN, 3);
    AddTextPrinterParameterized5(WIN_NEW_MON, 2, sNewMonText, GetStringCenterAlignXOffset(2, sNewMonText, 96), 1, 0, NULL, 1, 2);
    StringExpandPlaceholders(gStringVar4, sMonInfoText);
    AddTextPrinterParameterized5(WIN_NEW_MON, 2, gStringVar4, 0, 17, 0, NULL, 1, 2);
}

static void Task_SwapScreen_WaitFadeInAskToSwap(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        GetSpeciesName(gStringVar1, GetMonData(&gCaughtBugCatchingContestMon, MON_DATA_SPECIES));
        StringExpandPlaceholders(gStringVar4, sTextAlreadyCaught);
        DrawStdWindowFrame(WIN_QUESTION, FALSE);
        AddTextPrinterParameterized5(WIN_QUESTION, 2, gStringVar4, 0, 1, TEXT_SPEED_FF, NULL, 1, 2);
        CreateYesNoMenu(&sYesNoWindowTemplate, 2, 0, 2, STD_WINDOW_BASE_TILE_NUM, 14, 0);
        CopyWindowToVram(WIN_QUESTION, 2);
        gTasks[taskId].func = Task_SwapScreen_HandleYesNoInput;
    }
}

static void Task_SwapScreen_HandleYesNoInput(u8 taskId)
{
    int selection = Menu_ProcessInputNoWrapClearOnChoose();
    if (selection == 0)
    {
        // New
        PlaySE(SE_SELECT);
        gTasks[taskId].data[0] = 0;
        ClearStdWindowAndFrameToTransparent(WIN_QUESTION, TRUE);
        ClearStdWindowAndFrameToTransparent(WIN_STOCK_MON, TRUE);
        DestroySprite(sSwapScreen->monIconSprites[0]);
        gTasks[taskId].func = Task_SwapScreen_SlideChosenMonToCenter;
    }
    else if (selection == 1 || selection == MENU_B_PRESSED)
    {
        // Old
        PlaySE(SE_SELECT);
        gTasks[taskId].data[0] = 1;
        ClearStdWindowAndFrameToTransparent(WIN_QUESTION, TRUE);
        ClearStdWindowAndFrameToTransparent(WIN_NEW_MON, TRUE);
        DestroySprite(sSwapScreen->monIconSprites[1]);
        gTasks[taskId].func = Task_SwapScreen_SlideChosenMonToCenter;
    }
}

static void Task_SwapScreen_SlideChosenMonToCenter(u8 taskId)
{
    int i;
    s16 *data = gTasks[taskId].data;

    sVBlank_DMA = FALSE;

    if (data[0] == 0)
    {
        // New
        for (i = 0; i < 100; i++)
        {
            gScanlineEffectRegBuffers[0][i] = data[1];
        }

        sSwapScreen->monIconSprites[1]->pos1.x -= 2;
    }
    else
    {
        // Old
        for (i = 0; i < 100; i++)
        {
            gScanlineEffectRegBuffers[0][i] = -data[1];
        }

        sSwapScreen->monIconSprites[0]->pos1.x += 2;
    }

    data[1] += 2;
    if (data[1] > 64)
    {
        gTasks[taskId].func = Task_SwapScreen_ShowChoiceText;
    }

    sVBlank_DMA++;
}

static void Task_SwapScreen_ShowChoiceText(u8 taskId)
{
    if (gTasks[taskId].data[0] == 0)
    {
        GetSpeciesName(gStringVar1, GetMonData(sSwapScreen->newMon, MON_DATA_SPECIES));
        GetSpeciesName(gStringVar2, GetMonData(&gCaughtBugCatchingContestMon, MON_DATA_SPECIES));
        StringExpandPlaceholders(gStringVar4, sTextKeptNewlyCaughtMon);
        DrawStdWindowFrame(WIN_CHOICE_MADE, FALSE);
        AddTextPrinterParameterized5(WIN_CHOICE_MADE, 2, gStringVar4, 0, 1, TEXT_SPEED_FF, NULL, 1, 2);
        CopyWindowToVram(WIN_CHOICE_MADE, 3);
        gCaughtBugCatchingContestMon = *sSwapScreen->newMon;
        gTasks[taskId].func = Task_SwapScreen_QuitAfterFinalText;
    }
    else if (gTasks[taskId].data[0] == 1)
    {
        GetSpeciesName(gStringVar1, GetMonData(&gCaughtBugCatchingContestMon, MON_DATA_SPECIES));
        GetSpeciesName(gStringVar2, GetMonData(sSwapScreen->newMon, MON_DATA_SPECIES));
        StringExpandPlaceholders(gStringVar4, sTextKeptPreviousCaughtMon);
        DrawStdWindowFrame(WIN_CHOICE_MADE, FALSE);
        AddTextPrinterParameterized5(WIN_CHOICE_MADE, 2, gStringVar4, 0, 1, TEXT_SPEED_FF, NULL, 1, 2);
        CopyWindowToVram(WIN_CHOICE_MADE, 3);
        gTasks[taskId].func = Task_SwapScreen_QuitAfterFinalText;
    }
}

static void Task_SwapScreen_QuitAfterFinalText(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        SetMainCallback2(sSwapScreen->returnCallback);
        FREE_AND_SET_NULL(sSwapScreen);
        DestroyTask(taskId);
    }
}
