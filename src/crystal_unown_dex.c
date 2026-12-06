// Crystal's Unown mode: browse the Unown forms the player has caught (wUnownDex).
// Opened with L from the Pokédex list once the Unown Dex is unlocked; B returns to the Pokédex.
// The pictures are the engine's own Unown sprites, picked by form.
#include "global.h"
#include "bg.h"
#include "crystal_ruins_of_alph.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "pokedex.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "trainer_pokemon_sprites.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

#define NUM_FORMS 26

enum { WIN_TITLE, WIN_INFO };

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0},
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_TITLE] = {.bg = 0, .tilemapLeft = 0, .tilemapTop = 1, .width = 30, .height = 2, .paletteNum = 15, .baseBlock = 1},
    [WIN_INFO] = {.bg = 0, .tilemapLeft = 0, .tilemapTop = 13, .width = 30, .height = 4, .paletteNum = 15, .baseBlock = 61},
    DUMMY_WIN_TEMPLATE,
};

static const u16 sPal[] = {RGB(3, 5, 10), RGB(31, 31, 31), RGB(10, 10, 14), RGB(31, 27, 10), RGB(16, 12, 3)};
static const u8 sWhite[] = {TEXT_COLOR_TRANSPARENT, 1, 2};
static const u8 sGold[] = {TEXT_COLOR_TRANSPARENT, 3, 4};

static const u8 sText_Title[] = _("UNOWN MODE");
static const u8 sText_Unown[] = _("UNOWN ");
static const u8 sText_Caught[] = _(" of 26 forms caught");
static const u8 sText_Help[] = _("{DPAD_LEFTRIGHT} Browse   {B_BUTTON} Back");
static const u8 sText_None[] = _("No UNOWN caught yet.");

struct UnownDex
{
    u8 forms[NUM_FORMS];
    u8 count;
    u8 cursor;
    u16 spriteId;
};

static EWRAM_DATA struct UnownDex *sUnownDex = NULL;

static void Task_UnownDexInput(u8 taskId);
static void Task_UnownDexExit(u8 taskId);

static bool8 HasForm(u8 letter)
{
    u16 bits = VarGet(letter < 16 ? VAR_CRYSTAL_UNOWN_DEX_1 : VAR_CRYSTAL_UNOWN_DEX_2);
    return (bits >> (letter % 16)) & 1;
}

// A personality whose Unown letter (GetUnownLetterByPersonalityLoByte) is `letter`.
static u32 PersonalityForLetter(u8 letter)
{
    return (letter & 3) | (((letter >> 2) & 3) << 8) | (((letter >> 4) & 3) << 16) | (((letter >> 6) & 3) << 24);
}

static void PrintCentered(u8 windowId, const u8 *str, u8 y, const u8 *colors)
{
    u8 x = GetStringCenterAlignXOffset(1, str, 240);
    AddTextPrinterParameterized4(windowId, 1, x, y, 0, 0, colors, TEXT_SPEED_FF, str);
}

static void ShowCurrentForm(void)
{
    u8 *s = gStringVar4;

    if (sUnownDex->spriteId != 0xFFFF)
    {
        FreeAndDestroyMonPicSprite(sUnownDex->spriteId);
        sUnownDex->spriteId = 0xFFFF;
    }
    FillWindowPixelBuffer(WIN_INFO, PIXEL_FILL(0));
    if (sUnownDex->count == 0)
    {
        PrintCentered(WIN_INFO, sText_None, 0, sWhite);
    }
    else
    {
        u8 letter = sUnownDex->forms[sUnownDex->cursor];
        sUnownDex->spriteId = CreateMonPicSprite_HandleDeoxys(SPECIES_UNOWN, 0, PersonalityForLetter(letter), TRUE,
                                                              120, 64, 0, 0xFFFF);
        s = StringCopy(s, sText_Unown);
        *s++ = CHAR_A + letter;
        *s = EOS;
        PrintCentered(WIN_INFO, gStringVar4, 0, sGold);
        s = ConvertIntToDecimalStringN(gStringVar4, sUnownDex->count, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringCopy(s, sText_Caught);
        PrintCentered(WIN_INFO, gStringVar4, 16, sWhite);
    }
    CopyWindowToVram(WIN_INFO, 3);
}

static void VBlankCB_UnownDex(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_UnownDex(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

void CB2_OpenCrystalUnownDex(void)
{
    u8 i;

    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    DmaFill16(3, 0, (void *)PLTT, PLTT_SIZE);
    ScanlineEffect_Stop();
    ResetPaletteFade();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    SetBgTilemapBuffer(0, AllocZeroed(BG_SCREEN_SIZE));
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    LoadPalette(sPal, 0xF0, sizeof(sPal));
    LoadPalette(sPal, 0x00, 2);

    sUnownDex = AllocZeroed(sizeof(*sUnownDex));
    sUnownDex->spriteId = 0xFFFF;
    for (i = 0; i < NUM_FORMS; i++)
        if (HasForm(i))
            sUnownDex->forms[sUnownDex->count++] = i;

    FillWindowPixelBuffer(WIN_TITLE, PIXEL_FILL(0));
    PrintCentered(WIN_TITLE, sText_Title, 0, sGold);
    PutWindowTilemap(WIN_TITLE);
    CopyWindowToVram(WIN_TITLE, 3);
    PutWindowTilemap(WIN_INFO);
    {
        static const u8 sHelpY = 0;
        u8 help = AddWindow(&(struct WindowTemplate){.bg = 0, .tilemapLeft = 0, .tilemapTop = 18, .width = 30,
                                                       .height = 2, .paletteNum = 15, .baseBlock = 181});
        FillWindowPixelBuffer(help, PIXEL_FILL(0));
        PrintCentered(help, sText_Help, sHelpY, sWhite);
        PutWindowTilemap(help);
        CopyWindowToVram(help, 3);
    }
    ShowCurrentForm();
    CopyBgTilemapBufferToVram(0);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    ShowBg(0);

    CreateTask(Task_UnownDexInput, 0);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(INTR_FLAG_VBLANK);
    SetVBlankCallback(VBlankCB_UnownDex);
    SetMainCallback2(CB2_UnownDex);
}

static void Task_UnownDexInput(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_PC_OFF);
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_UnownDexExit;
    }
    else if (sUnownDex->count > 1 && JOY_NEW(DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        sUnownDex->cursor = (sUnownDex->cursor + 1) % sUnownDex->count;
        ShowCurrentForm();
    }
    else if (sUnownDex->count > 1 && JOY_NEW(DPAD_LEFT))
    {
        PlaySE(SE_SELECT);
        sUnownDex->cursor = (sUnownDex->cursor + sUnownDex->count - 1) % sUnownDex->count;
        ShowCurrentForm();
    }
}

static void Task_UnownDexExit(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    if (sUnownDex->spriteId != 0xFFFF)
        FreeAndDestroyMonPicSprite(sUnownDex->spriteId);
    FREE_AND_SET_NULL(sUnownDex);
    Free(GetBgTilemapBuffer(0));
    FreeAllWindowBuffers();
    DestroyTask(taskId);
    SetMainCallback2(CB2_OpenPokedex);
}
