#include "global.h"
#include "crystal_slots.h"
#include "crystal_slots_core.h"
#include "crystal_slots_rules.h"
#include "bg.h"
#include "coins.h"
#include "decompress.h"
#include "game_build.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "item_icon.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "random.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "trig.h"
#include "window.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

// Original game state is in crystal_slots_core. This file only adapts normal
// keys, display, audio and immediate coin commits to the existing GBA APIs.
#define SLOT_TAG 600
#define SLOT_MASK_TILE 0x2FF
#define SLOT_HEADER 0
#define SLOT_TEXT 1

struct CrystalSlotsClient
{
    struct CrystalSlotsState core;
    MainCallback returnCallback;
    u16 tilemap[32 * 32];
    struct SpriteTemplate symbolTemplates[9];
    u8 reelSprites[3][4], actorSprites[3];
    u8 selected, lastUi, exiting, initialized;
    u16 displayedCoins, displayedPayout;
    bool8 lucky;
    u8 text[96];
};

EWRAM_DATA static struct CrystalSlotsClient *sCrystalSlotsClient = NULL;

static void InitCrystalSlots(void);
static void CrystalSlotsMain(void);
static void CrystalSlotsVBlank(void);

static void PrepareCrystalSlotsField(void)
{
    // InitWindows replaces its ownership table. Release field allocations
    // before changing BG bindings, after the client allocation succeeded.
    CleanupOverworldWindowsAndTilemaps();
    StopMapMusic();
    PlayBGM(MUS_NONE);
}

static void AbortCrystalSlotsInit(void)
{
    MainCallback returnCallback = sCrystalSlotsClient->returnCallback;
    SetVBlankCallback(NULL);
    ResetSpriteData();
    FreeAllSpritePalettes();
    FreeAllWindowBuffers();
    UnsetBgTilemapBuffer(0);
    FREE_AND_SET_NULL(sCrystalSlotsClient);
    SetMainCallback2(returnCallback);
}

static const struct BgTemplate sCrystalSlotsBg =
{ .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0 };

// BG tile0 is transparent. Text tiles1..224, mask767 and screenmap0xF800..FFFF
// are disjoint. BG0's opaque mask clips the twelve reel sprites at y32/128.
static const struct WindowTemplate sCrystalSlotsWindows[] =
{
    { .bg = 0, .tilemapLeft = 1, .tilemapTop = 0, .width = 28, .height = 4, .paletteNum = 0, .baseBlock = 1 },
    { .bg = 0, .tilemapLeft = 1, .tilemapTop = 16, .width = 28, .height = 4, .paletteNum = 0, .baseBlock = 113 },
    DUMMY_WIN_TEMPLATE
};
static const struct OamData sCrystalSlotsOam =
{ .shape = ST_OAM_SQUARE, .size = 2, .priority = 1 };
static const u8 sCrystalSlotsTextColors[] = {1, 2, 3};
static const u16 sCrystalSlotsBgPalette[] =
{ RGB(0,0,0), RGB(28,29,30), RGB(2,3,5), RGB(16,18,21) };
static const u16 sCrystalSlotsSpecies[] =
{ SPECIES_NONE, SPECIES_NONE, SPECIES_NONE, SPECIES_PIKACHU, SPECIES_SQUIRTLE, SPECIES_STARYU,
  SPECIES_GOLEM, SPECIES_CHANSEY, SPECIES_EGG };
static const u16 sCrystalSlotsSounds[] =
{ 0, SE_SELECT, SE_ROULETTE_BALL, SE_BALL_BOUNCE_1, SE_BALL_THROW,
  SE_BALL_BOUNCE_3, SE_BALL_BOUNCE_3, SE_BALL_BOUNCE_1,
  SE_SUCCESS, SE_SUCCESS, SE_PIN, SE_RG_BALL_CLICK, SE_BALL_BOUNCE_2 };
static const u8 sCrystalSlotsBetText[] = _("Bet how many coins?");
static const u8 sCrystalSlotsStartText[] = _("Start!");
static const u8 sCrystalSlotsNotEnoughText[] = _("Not enough coins.");
static const u8 sCrystalSlotsNoCoinsText[] = _("Darn… Ran out of\ncoins…");
static const u8 sCrystalSlotsAgainText[] = _("Play again?");
static const u8 sCrystalSlotsLostText[] = _("Darn!");
static const u8 sCrystalSlotsHeaderText[] = _("COINS {STR_VAR_1}  PAY {STR_VAR_2}\nBET {STR_VAR_3}");
static const u8 sCrystalSlotsWonText[] = _("{STR_VAR_1} lined up!\nWon {STR_VAR_2} coins!");
static const u8 sCrystalSlotsOne[] = _("1");
static const u8 sCrystalSlotsTwo[] = _("2");
static const u8 sCrystalSlotsThree[] = _("3");
static const u8 sCrystalSlotsYes[] = _("YES");
static const u8 sCrystalSlotsNo[] = _("NO");
static const u8 sCrystalSlotsCursor[] = _("▶");
static const u8 sCrystalSlotsSeven[] = _("7");
static const u8 sCrystalSlotsBall[] = _("POKé BALL");
static const u8 sCrystalSlotsCherry[] = _("CHERRY");
static const u8 sCrystalSlotsPikachu[] = _("PIKACHU");
static const u8 sCrystalSlotsSquirtle[] = _("SQUIRTLE");
static const u8 sCrystalSlotsStaryu[] = _("STARYU");
static const u8 *const sCrystalSlotsNames[] =
{ sCrystalSlotsSeven, sCrystalSlotsBall, sCrystalSlotsCherry, sCrystalSlotsPikachu, sCrystalSlotsSquirtle, sCrystalSlotsStaryu };

bool8 CrystalSlotsApplies(void)
{
    return gSaveBlock1Ptr->saveBlockMagic == SAVE_BLOCK_MAGIC
        && gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(GOLDENROD_CITY_GAME_CORNER)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(GOLDENROD_CITY_GAME_CORNER);
}

static u8 SlotsRandom(void *context)
{
    (void)context;
    return Random() & 255;
}

void PlayCrystalSlots(bool8 lucky, MainCallback returnCallback)
{
    sCrystalSlotsClient = AllocZeroed(sizeof(*sCrystalSlotsClient));
    if (sCrystalSlotsClient == NULL)
    {
        SetMainCallback2(returnCallback);
        return;
    }
    sCrystalSlotsClient->returnCallback = returnCallback;
    sCrystalSlotsClient->lucky = lucky != 0;
    sCrystalSlotsClient->lastUi = 255;
    sCrystalSlotsClient->displayedCoins = 65535;
    SetMainCallback2(InitCrystalSlots);
}

static void PrintSlots(u8 window, u8 x, u8 y, const u8 *text)
{
    AddTextPrinterParameterized4(window, 1, x, y, 0, 0, sCrystalSlotsTextColors, 0, text);
}

static void DrawHeader(void)
{
    struct CrystalSlotsState *s = &sCrystalSlotsClient->core;
    FillWindowPixelBuffer(SLOT_HEADER, PIXEL_FILL(1));
    ConvertIntToDecimalStringN(gStringVar1, s->coins, STR_CONV_MODE_LEADING_ZEROS, 4);
    ConvertIntToDecimalStringN(gStringVar2, s->payout, STR_CONV_MODE_LEADING_ZEROS, 4);
    ConvertIntToDecimalStringN(gStringVar3, s->bet, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringExpandPlaceholders(sCrystalSlotsClient->text, sCrystalSlotsHeaderText);
    PrintSlots(SLOT_HEADER, 4, 0, sCrystalSlotsClient->text);
    PutWindowTilemap(SLOT_HEADER);
    CopyWindowToVram(SLOT_HEADER, COPYWIN_BOTH);
    sCrystalSlotsClient->displayedCoins = s->coins;
    sCrystalSlotsClient->displayedPayout = s->payout;
}

static void DrawText(void)
{
    struct CrystalSlotsClient *c = sCrystalSlotsClient;
    struct CrystalSlotsState *s = &c->core;
    u8 i, count = 0;
    const u8 *text = sCrystalSlotsStartText;
    const u8 *options[4];
    FillWindowPixelBuffer(SLOT_TEXT, PIXEL_FILL(1));
    switch (s->ui)
    {
    case CS_UI_BET:
        text = sCrystalSlotsBetText;
        options[0] = sCrystalSlotsThree; options[1] = sCrystalSlotsTwo;
        options[2] = sCrystalSlotsOne;
        count = 3;
        break;
    case CS_UI_INSUFFICIENT: text = sCrystalSlotsNotEnoughText; break;
    case CS_UI_RAN_OUT: text = sCrystalSlotsNoCoinsText; break;
    case CS_UI_PLAY_AGAIN:
        text = sCrystalSlotsAgainText;
        options[0] = sCrystalSlotsYes; options[1] = sCrystalSlotsNo;
        count = 2;
        break;
    case CS_UI_PAYOUT:
        text = sCrystalSlotsLostText;
        if (s->matched != 255)
        {
            StringCopy(gStringVar1, sCrystalSlotsNames[s->matched / 4]);
            ConvertIntToDecimalStringN(gStringVar2, CrystalSlotPayout(s->matched), STR_CONV_MODE_LEFT_ALIGN, 3);
            StringExpandPlaceholders(c->text, sCrystalSlotsWonText);
            text = c->text;
        }
        break;
    }
    PrintSlots(SLOT_TEXT, 4, 0, text);
    for (i = 0; i < count; i++)
    {
        PrintSlots(SLOT_TEXT, 12 + i * 52, 16, options[i]);
        if (i == c->selected) PrintSlots(SLOT_TEXT, 2 + i * 52, 16, sCrystalSlotsCursor);
    }
    PutWindowTilemap(SLOT_TEXT);
    CopyWindowToVram(SLOT_TEXT, COPYWIN_BOTH);
    c->lastUi = s->ui;
}

static void LoadSymbol(u8 index)
{
    struct SpriteSheet sheet;
    struct SpritePalette pal;
    struct SpriteTemplate *template = &sCrystalSlotsClient->symbolTemplates[index];
    u8 id;
    if (index == 1)
    {
        id = AddItemIconSprite(SLOT_TAG + index, SLOT_TAG + index, ITEM_POKE_BALL);
        if (id < MAX_SPRITES) DestroySprite(&gSprites[id]);
    }
    else
    {
        sheet.size = 0x200;
        sheet.tag = SLOT_TAG + index;
        pal.tag = SLOT_TAG + index;
        if (index == 0 || index == 2)
        {
            sheet.data = index == 0 ? gSlotMachineReelSymbol1Tiles : gSlotMachineReelSymbol5Tiles;
            pal.data = gSlotMachineReelSymbols_Pal;
        }
        else
        {
            sheet.data = GetMonIconPtr(sCrystalSlotsSpecies[index], 0, FALSE);
            pal.data = GetValidMonIconPalettePtr(sCrystalSlotsSpecies[index]);
        }
        LoadSpriteSheet(&sheet);
        LoadSpritePalette(&pal);
    }
    template->tileTag = template->paletteTag = SLOT_TAG + index;
    template->oam = &sCrystalSlotsOam;
    template->anims = gDummySpriteAnimTable;
    template->affineAnims = gDummySpriteAffineAnimTable;
    template->callback = SpriteCallbackDummy;
}

static void DrawReels(void)
{
    struct CrystalSlotsClient *c = sCrystalSlotsClient;
    struct CrystalSlotsState *s = &c->core;
    struct Sprite *sprite;
    u8 reel, row, start, symbol, id;
    for (reel = 0; reel < 3; reel++)
    {
        start = ((s->reels[reel].position == 0 ? 15 : s->reels[reel].position) - 1) & 15;
        for (row = 0; row < 4; row++)
        {
            id = c->reelSprites[reel][row];
            if (id >= MAX_SPRITES) continue;
            sprite = &gSprites[id];
            // Original reel data runs bottom-to-top, and four visible OAM rows
            // move down. The mask hides the entering/leaving row, not the state.
            symbol = sCrystalSlotReels[reel][(start + row) % 15] / 4;
            sprite->oam.tileNum = GetSpriteTileStartByTag(SLOT_TAG + symbol);
            sprite->oam.paletteNum = IndexOfSpritePaletteTag(SLOT_TAG + symbol);
            sprite->pos1.y = 112 - row * 32 + (s->reels[reel].distance & 15) * 2;
            sprite->pos2.x = s->cameraOffset;
        }
    }
}

static void DrawActors(void)
{
    struct CrystalSlotsClient *c = sCrystalSlotsClient;
    const struct CrystalSlotActor *actors[3];
    struct Sprite *sprite;
    u8 i, id;
    actors[0] = &c->core.golem; actors[1] = &c->core.chansey; actors[2] = &c->core.egg;
    for (i = 0; i < 3; i++)
    {
        id = c->actorSprites[i];
        if (id >= MAX_SPRITES) continue;
        sprite = &gSprites[id];
        sprite->invisible = !actors[i]->active;
        sprite->pos1.x = (actors[i]->x + actors[i]->xOffset) * 3 / 2;
        sprite->pos1.y = 104;
        sprite->pos2.y = 0;
        if (i == 0 && actors[i]->state == 1)
            sprite->pos2.y = Sin((u8)(actors[i]->phase * 4), 112);
        if (i == 2)
            sprite->pos2.y = Sin((u8)((actors[i]->state + 1) * 4), 32);
    }
}

static void InitCrystalSlots(void)
{
    struct CrystalSlotsClient *c = sCrystalSlotsClient;
    u8 i, j;
    u32 mask[8];
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        SetHBlankCallback(NULL);
        PrepareCrystalSlotsField();
        CpuFill32(0, (void *)VRAM, VRAM_SIZE);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, &sCrystalSlotsBg, 1);
        SetBgTilemapBuffer(0, c->tilemap);
        if (!InitWindows(sCrystalSlotsWindows))
        {
            AbortCrystalSlotsInit();
            return;
        }
        DeactivateAllTextPrinters();
        ResetPaletteFade();
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetTasks();
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        ChangeBgX(0, 0, 0); ChangeBgY(0, 0, 0);
        for (i = 0; i < 8; i++) mask[i] = 0x11111111;
        LoadBgTiles(0, mask, sizeof(mask), SLOT_MASK_TILE);
        FillBgTilemapBufferRect(0, SLOT_MASK_TILE, 0, 0, 32, 32, 0);
        FillBgTilemapBufferRect(0, 0, 5, 4, 20, 12, 0);
        LoadPalette(sCrystalSlotsBgPalette, 0, sizeof(sCrystalSlotsBgPalette));
        gMain.state++;
        break;
    case 1:
        for (i = 0; i < 9; i++) LoadSymbol(i);
        for (i = 0; i < 9; i++)
        {
            if (GetSpriteTileStartByTag(SLOT_TAG + i) == 0xFFFF || IndexOfSpritePaletteTag(SLOT_TAG + i) == 0xFF)
            {
                AbortCrystalSlotsInit();
                return;
            }
        }
        for (i = 0; i < 3; i++)
        {
            for (j = 0; j < 4; j++)
            {
                c->reelSprites[i][j] = CreateSprite(&c->symbolTemplates[0], 64 + i * 56, 112 - j * 32, 2);
                if (c->reelSprites[i][j] < MAX_SPRITES) gSprites[c->reelSprites[i][j]].animPaused = TRUE;
            }
            c->actorSprites[i] = CreateSprite(&c->symbolTemplates[6 + i], 0, 104, 0);
            if (c->actorSprites[i] >= MAX_SPRITES)
            {
                AbortCrystalSlotsInit();
                return;
            }
            for (j = 0; j < 4; j++)
            {
                if (c->reelSprites[i][j] >= MAX_SPRITES)
                {
                    AbortCrystalSlotsInit();
                    return;
                }
            }
        }
        CrystalSlotsCoreInit(&c->core, GetCoins(), c->lucky, SlotsRandom, NULL);
        PlayBGM(MUS_GAME_CORNER);
        c->initialized = TRUE;
        DrawHeader();
        DrawText();
        DrawReels();
        DrawActors();
        CopyBgTilemapBufferToVram(0);
        ShowBg(0);
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(CrystalSlotsVBlank);
        SetMainCallback2(CrystalSlotsMain);
        break;
    }
}

static u8 ReadSelection(void)
{
    struct CrystalSlotsClient *c = sCrystalSlotsClient;
    struct CrystalSlotsState *s = &c->core;
    u8 count;
    if (!((s->main == 1 && s->phase == 1) || (s->main == 17 && s->phase == 1))) return 255;
    count = s->main == 1 ? 3 : 2;
    if (JOY_NEW(DPAD_LEFT | DPAD_UP)) c->selected = (c->selected + count - 1) % count;
    if (JOY_NEW(DPAD_RIGHT | DPAD_DOWN)) c->selected = (c->selected + 1) % count;
    if (JOY_NEW(DPAD_ANY)) DrawText();
    if (JOY_NEW(B_BUTTON)) return s->main == 1 ? 0 : 1;
    if (JOY_NEW(A_BUTTON)) return s->main == 1 ? 3 - c->selected : c->selected;
    return 255;
}

static void CommitSlotsTransactions(void)
{
    const struct CrystalSlotsState *s = &sCrystalSlotsClient->core;
    if (s->events & CS_EVENT_COINS) SetCoins(s->coins);
    if (s->events & CS_EVENT_SOUND) PlaySE(sCrystalSlotsSounds[s->sound]);
}

static void CrystalSlotsMain(void)
{
    struct CrystalSlotsClient *c = sCrystalSlotsClient;
    struct CrystalSlotsState *s = &c->core;
    struct CrystalSlotsInput input;
    MainCallback returnCallback;
    if (c->exiting)
    {
        if (!gPaletteFade.active)
        {
            returnCallback = c->returnCallback;
            SetVBlankCallback(NULL);
            ResetSpriteData();
            FreeAllSpritePalettes();
            FreeAllWindowBuffers();
            UnsetBgTilemapBuffer(0);
            FREE_AND_SET_NULL(sCrystalSlotsClient);
            SetMainCallback2(returnCallback);
            return;
        }
    }
    else if (!gPaletteFade.active)
    {
        input.pressed = gMain.newKeys;
        input.menu = ReadSelection();
        input.textDone = TRUE;
        input.audioDone = !IsSEPlaying();
        CrystalSlotsCoreStep(s, &input, SlotsRandom, NULL);
        CommitSlotsTransactions();
        if (s->events & CS_EVENT_TEXT)
        {
            c->selected = 0;
            DrawText();
        }
        if (s->events & CS_EVENT_FLASH) BlendPalettes(0xFFFF0000, (s->delay & 1) ? 0 : 8, RGB_WHITE);
        else if (s->main == 14) BlendPalettes(0xFFFF0000, 0, RGB_WHITE);
        if (c->displayedCoins != s->coins || c->displayedPayout != s->payout || (s->events & CS_EVENT_COINS)) DrawHeader();
        DrawReels();
        DrawActors();
        if (s->events & CS_EVENT_QUIT)
        {
            c->exiting = TRUE;
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
        }
    }
    AnimateSprites();
    BuildOamBuffer();
    RunTextPrinters();
    UpdatePaletteFade();
}

static void CrystalSlotsVBlank(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}
