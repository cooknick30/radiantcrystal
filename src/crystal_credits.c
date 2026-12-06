// Crystal-style credits: a seasonal banner across the top and the staff roll below it.
// The roll and its timing come from your pokecrystal checkout at build time (src/data/crystal_credits.h).
// The banner art is original: simple seasonal patterns drawn here in code.
#include "global.h"
#include "bg.h"
#include "crystal_credits.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "random.h"
#include "sound.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

#include "data/crystal_credits.h"

#define FRAMES_PER_WAIT 20
#define BANNER_ROWS     9
#define TEXT_TOP        10

enum { BG_TEXT, BG_BANNER };
enum { WIN_TEXT };
enum { TILE_SKY, TILE_MOTIF_A, TILE_MOTIF_B, TILE_GROUND, NUM_BANNER_TILES };

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = BG_TEXT, .charBaseIndex = 0, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0},
    {.bg = BG_BANNER, .charBaseIndex = 2, .mapBaseIndex = 30, .screenSize = 0, .paletteMode = 0, .priority = 1, .baseTile = 0},
};

static const struct WindowTemplate sWindowTemplates[] =
{
    {.bg = BG_TEXT, .tilemapLeft = 0, .tilemapTop = TEXT_TOP, .width = 30, .height = 10, .paletteNum = 15, .baseBlock = 1},
    DUMMY_WIN_TEMPLATE,
};

// One palette per season: sky, motif light, motif dark, ground, ground stripe.
static const u16 sSeasonColors[4][5] =
{
    {RGB(31, 24, 27), RGB(31, 31, 31), RGB(28, 14, 20), RGB(12, 22, 10), RGB(9, 17, 8)},   // spring: blossoms
    {RGB(12, 22, 31), RGB(31, 31, 24), RGB(31, 24, 6), RGB(8, 14, 26), RGB(5, 10, 21)},    // summer: sun on the sea
    {RGB(30, 20, 10), RGB(31, 26, 8), RGB(24, 10, 4), RGB(16, 10, 6), RGB(12, 7, 4)},      // autumn: leaves
    {RGB(18, 22, 30), RGB(31, 31, 31), RGB(24, 26, 31), RGB(26, 28, 31), RGB(20, 23, 29)}, // winter: snow
};

static const u8 sTitleColors[] = {TEXT_COLOR_TRANSPARENT, 4, 5};
static const u8 sNameColors[] = {TEXT_COLOR_TRANSPARENT, 1, 2};

struct CrystalCredits
{
    u32 tiles[NUM_BANNER_TILES][8];
    u16 pc;
    u16 wait;
    u16 frame;
    s8 scene;     // -1: banner hidden
    bool8 pageDone;
    bool8 printedThisPage;
    bool8 ending;
};

static EWRAM_DATA struct CrystalCredits *sCredits = NULL;
static EWRAM_DATA bool8 sCreditsAfterRed = FALSE;

static void Task_CrystalCredits(u8 taskId);

static void SetPixel(u32 *tile, u32 x, u32 y, u32 color)
{
    tile[y] = (tile[y] & ~(0xF << (x * 4))) | (color << (x * 4));
}

static void FillTile(u32 *tile, u32 color)
{
    u32 i, row = color * 0x11111111;
    for (i = 0; i < 8; i++)
        tile[i] = row;
}

// Draws the season's two motif tiles: 1 = light, 2 = dark, on sky (0 in palette terms is index 1 here).
static void DrawMotifs(u32 season)
{
    u32 *a = sCredits->tiles[TILE_MOTIF_A];
    u32 *b = sCredits->tiles[TILE_MOTIF_B];
    u32 i;

    FillTile(sCredits->tiles[TILE_SKY], 1);
    FillTile(a, 1);
    FillTile(b, 1);
    FillTile(sCredits->tiles[TILE_GROUND], 4);
    for (i = 0; i < 8; i += 2)
        SetPixel(sCredits->tiles[TILE_GROUND], i, (i / 2) & 1, 5);

    switch (season)
    {
    case 0: // five-petal blossom and a falling petal
        SetPixel(a, 3, 1, 2); SetPixel(a, 4, 1, 2);
        SetPixel(a, 1, 3, 2); SetPixel(a, 6, 3, 2);
        SetPixel(a, 2, 5, 2); SetPixel(a, 5, 5, 2);
        SetPixel(a, 3, 3, 3); SetPixel(a, 4, 3, 3); SetPixel(a, 3, 4, 3); SetPixel(a, 4, 4, 3);
        SetPixel(b, 4, 3, 2); SetPixel(b, 5, 4, 2); SetPixel(b, 4, 4, 3);
        break;
    case 1: // sun glint and a wave crest
        for (i = 2; i < 6; i++)
        {
            SetPixel(a, i, 2, 2); SetPixel(a, i, 5, 2);
            SetPixel(a, 2, i, 2); SetPixel(a, 5, i, 2);
        }
        SetPixel(a, 3, 3, 3); SetPixel(a, 4, 4, 3);
        SetPixel(b, 1, 5, 2); SetPixel(b, 2, 4, 2); SetPixel(b, 3, 4, 2); SetPixel(b, 4, 5, 2);
        SetPixel(b, 5, 5, 2); SetPixel(b, 6, 4, 2);
        break;
    case 2: // leaf with a stem, and a small round leaf
        for (i = 1; i < 7; i++)
            SetPixel(a, i, 7 - i, 3);
        SetPixel(a, 2, 4, 2); SetPixel(a, 3, 3, 2); SetPixel(a, 4, 2, 2); SetPixel(a, 3, 5, 2); SetPixel(a, 4, 4, 2);
        SetPixel(a, 5, 3, 2);
        SetPixel(b, 3, 3, 3); SetPixel(b, 4, 3, 2); SetPixel(b, 3, 4, 2); SetPixel(b, 4, 4, 3);
        break;
    default: // six-armed snowflake and a snow speck
        for (i = 1; i < 7; i++)
        {
            SetPixel(a, i, 3, 2);
            SetPixel(a, 3, i, 2);
        }
        SetPixel(a, 1, 1, 2); SetPixel(a, 5, 5, 2); SetPixel(a, 5, 1, 2); SetPixel(a, 1, 5, 2);
        SetPixel(b, 3, 3, 2); SetPixel(b, 4, 4, 2);
        break;
    }
}

static void DrawBanner(s8 scene)
{
    u16 *map = GetBgTilemapBuffer(BG_BANNER);
    u32 x, y;

    sCredits->scene = scene;
    if (scene < 0)
    {
        HideBg(BG_BANNER);
        return;
    }
    DrawMotifs(scene & 3);
    LoadBgTiles(BG_BANNER, sCredits->tiles, sizeof(sCredits->tiles), 0);
    LoadPalette(sSeasonColors[scene & 3], 0x11, sizeof(sSeasonColors[0]));
    for (y = 0; y < 32; y++)
    {
        for (x = 0; x < 32; x++)
        {
            u16 tile = TILE_SKY;
            if (y >= BANNER_ROWS)
                tile = 0xFF; // past the banner: an empty tile (transparent)
            else if (y >= BANNER_ROWS - 2)
                tile = TILE_GROUND;
            else if (((x * 7 + y * 13) % 11) == 0)
                tile = TILE_MOTIF_A;
            else if (((x * 5 + y * 3) % 13) == 0)
                tile = TILE_MOTIF_B;
            map[y * 32 + x] = tile | (1 << 12);
        }
    }
    CopyBgTilemapBufferToVram(BG_BANNER);
    ShowBg(BG_BANNER);
}

static void ClearText(void)
{
    FillWindowPixelBuffer(WIN_TEXT, PIXEL_FILL(0));
    CopyWindowToVram(WIN_TEXT, 3);
    sCredits->printedThisPage = FALSE;
}

static void PrintCentered(const u8 *str, u8 y, const u8 *colors)
{
    u8 x = GetStringCenterAlignXOffsetWithLetterSpacing(1, str, 240, 0);
    AddTextPrinterParameterized4(WIN_TEXT, 1, x, y, 0, 0, colors, TEXT_SPEED_FF, str);
}

static void PrintStaff(u8 index, u8 row)
{
    if (sCredits->pageDone)
    {
        ClearText();
        sCredits->pageDone = FALSE;
    }
    PrintCentered(sCrystalCreditsStrings[index], row * 16 + 4,
                  sCredits->printedThisPage ? sNameColors : sTitleColors);
    sCredits->printedThisPage = TRUE;
    CopyWindowToVram(WIN_TEXT, 2);
}

static void VBlankCB_CrystalCredits(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_CrystalCredits(void)
{
    RunTasks();
    UpdatePaletteFade();
}

static void ResetVideo(void)
{
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    SetGpuReg(REG_OFFSET_BG1HOFS, 0);
    SetGpuReg(REG_OFFSET_BG1VOFS, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    DmaFill16(3, 0, (void *)PLTT, PLTT_SIZE);
}

void CB2_StartCrystalCredits(void)
{
    SetVBlankCallback(NULL);
    ResetVideo();
    InitHeap(gHeap, HEAP_SIZE);
    ResetPaletteFade();
    ResetTasks();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    SetBgTilemapBuffer(BG_TEXT, AllocZeroed(BG_SCREEN_SIZE));
    SetBgTilemapBuffer(BG_BANNER, AllocZeroed(BG_SCREEN_SIZE));
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();

    sCredits = AllocZeroed(sizeof(*sCredits));
    sCredits->scene = -1;

    // Text palette: transparent, white text with gray shadow, then gold titles.
    {
        static const u16 sTextPal[] = {RGB(2, 3, 8), RGB(31, 31, 31), RGB(10, 10, 14), 0, RGB(31, 27, 10), RGB(16, 12, 3)};
        LoadPalette(sTextPal, 0xF0, sizeof(sTextPal));
        LoadPalette(sTextPal, 0x00, 2); // backdrop
    }
    FillWindowPixelBuffer(WIN_TEXT, PIXEL_FILL(0));
    PutWindowTilemap(WIN_TEXT);
    CopyWindowToVram(WIN_TEXT, 3);
    CopyBgTilemapBufferToVram(BG_TEXT);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    ShowBg(BG_TEXT);

    CreateTask(Task_CrystalCredits, 0);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(INTR_FLAG_VBLANK);
    SetVBlankCallback(VBlankCB_CrystalCredits);
    SetMainCallback2(CB2_CrystalCredits);
}

static void Task_CrystalCredits(u8 taskId)
{
    sCredits->frame++;
    if (sCredits->scene >= 0 && (sCredits->frame & 1))
        SetGpuReg(REG_OFFSET_BG1HOFS, sCredits->frame / 2);

    if (sCredits->ending)
    {
        if (!gPaletteFade.active)
        {
            FreeAllWindowBuffers();
            if (sCreditsAfterRed)
            {
                // Crystal: after Red's credits the game goes on at Mt. Silver
                sCreditsAfterRed = FALSE;
                FREE_AND_SET_NULL(sCredits);
                SetMainCallback2(CB2_ReturnToFieldAfterRedCredits);
                return;
            }
            DoSoftReset();
        }
        return;
    }
    if (gPaletteFade.active)
        return;
    if (sCredits->wait)
    {
        sCredits->wait--;
        return;
    }

    while (!sCredits->wait && !sCredits->ending)
    {
        const struct CrystalCreditsCmd *c = &sCrystalCreditsScript[sCredits->pc++];
        switch (c->cmd)
        {
        case CCREDITS_END:
            sCredits->ending = TRUE;
            FadeOutBGM(4);
            BeginNormalPaletteFade(0xFFFFFFFF, 4, 0, 16, RGB_BLACK);
            break;
        case CCREDITS_WAIT:
        case CCREDITS_WAIT2:
            sCredits->wait = c->arg * FRAMES_PER_WAIT;
            sCredits->pageDone = TRUE;
            if (!sCredits->wait)
                sCredits->wait = 1;
            break;
        case CCREDITS_SCENE:
            DrawBanner(c->arg);
            break;
        case CCREDITS_CLEAR:
            DrawBanner(-1);
            ClearText();
            break;
        case CCREDITS_MUSIC:
            PlayBGM(MUS_CREDITS);
            break;
        case CCREDITS_THEEND:
        {
            static const u8 sTheEnd[] = _("THE END");
            DrawBanner(-1);
            ClearText();
            PrintCentered(sTheEnd, 36, sTitleColors);
            CopyWindowToVram(WIN_TEXT, 2);
            sCredits->pageDone = FALSE;
            break;
        }
        default:
            if (c->cmd >= 0)
                PrintStaff(c->cmd, c->arg);
            break;
        }
    }
}

// Crystal's `credits` script command (RedCredits, after beating Red in Silver
// Cave): the same credits as after the Hall of Fame, played without a save; then
// the player stands outside the Mt. Silver Pokemon Center (SpawnAfterRed).
void Crystal_RedCredits(void)
{
    sCreditsAfterRed = TRUE;
    SetMainCallback2(CB2_StartCrystalCredits);
}
