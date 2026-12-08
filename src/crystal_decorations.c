// Crystal's room decorations (engine/overworld/decorations.asm): the PC's DECORATION menu,
// the player's-room objects (console, two ornaments, big doll) and their descriptions.
// The bed, carpet, plant and poster squares are drawn by Crystal_SetUpRoomDecorations.
#include "global.h"
#include "crystal_decorations.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "item_menu.h"
#include "list_menu.h"
#include "menu.h"
#include "overworld.h"
#include "player_pc.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "window.h"
#include "constants/crystal_flags.h"
#include "constants/event_objects.h"
#include "constants/songs.h"

enum { SLOT_BED, SLOT_CARPET, SLOT_PLANT, SLOT_POSTER, SLOT_CONSOLE, SLOT_ORNAMENT, SLOT_BIG_DOLL, NUM_CATEGORIES };

struct CrystalDeco
{
    const u8 *name;
    u16 flag;      // owned when set
    u8 category;
    u16 gfx;       // overworld graphic for objects; 0 = no sprite yet (stays hidden)
};

#define DECO(id, n, f, cat, g) [id] = {(const u8[])_(n), f, cat, g}

// Indexed by Crystal decoration id; ids without an entry are category headers.
static const struct CrystalDeco sDecos[] =
{
    DECO(2,  "FEATHERY BED", FLAG_DECO_BED_1, SLOT_BED, 0),
    DECO(3,  "PINK BED", FLAG_DECO_BED_2, SLOT_BED, 0),
    DECO(4,  "POLKADOT BED", FLAG_DECO_BED_3, SLOT_BED, 0),
    DECO(5,  "PIKACHU BED", FLAG_DECO_BED_4, SLOT_BED, 0),
    DECO(7,  "RED CARPET", FLAG_DECO_CARPET_1, SLOT_CARPET, 0),
    DECO(8,  "BLUE CARPET", FLAG_DECO_CARPET_2, SLOT_CARPET, 0),
    DECO(9,  "YELLOW CARPET", FLAG_DECO_CARPET_3, SLOT_CARPET, 0),
    DECO(10, "GREEN CARPET", FLAG_DECO_CARPET_4, SLOT_CARPET, 0),
    DECO(12, "MAGNAPLANT", FLAG_DECO_PLANT_1, SLOT_PLANT, 0),
    DECO(13, "TROPICPLANT", FLAG_DECO_PLANT_2, SLOT_PLANT, 0),
    DECO(14, "JUMBOPLANT", FLAG_DECO_PLANT_3, SLOT_PLANT, 0),
    DECO(16, "TOWN MAP", FLAG_DECO_POSTER_1, SLOT_POSTER, 0),
    DECO(17, "PIKACHU POSTER", FLAG_DECO_POSTER_2, SLOT_POSTER, 0),
    DECO(18, "CLEFAIRY POSTER", FLAG_DECO_POSTER_3, SLOT_POSTER, 0),
    DECO(19, "JIGGLYPUFF POSTER", FLAG_DECO_POSTER_4, SLOT_POSTER, 0),
    DECO(21, "FAMICOM", FLAG_DECO_FAMICOM, SLOT_CONSOLE, OBJ_EVENT_GFX_CONSOLE),
    DECO(22, "SUPER NES", FLAG_DECO_SNES, SLOT_CONSOLE, OBJ_EVENT_GFX_CONSOLE),
    DECO(23, "NINTENDO 64", FLAG_DECO_N64, SLOT_CONSOLE, OBJ_EVENT_GFX_CONSOLE),
    DECO(24, "VIRTUAL BOY", FLAG_DECO_VIRTUAL_BOY, SLOT_CONSOLE, OBJ_EVENT_GFX_CONSOLE),
    DECO(26, "BIG SNORLAX DOLL", FLAG_DECO_BIG_SNORLAX_DOLL, SLOT_BIG_DOLL, OBJ_EVENT_GFX_BIG_SNORLAX_DOLL),
    DECO(27, "BIG ONIX DOLL", FLAG_DECO_BIG_ONIX_DOLL, SLOT_BIG_DOLL, OBJ_EVENT_GFX_BIG_ONIX_DOLL),
    DECO(28, "BIG LAPRAS DOLL", FLAG_DECO_BIG_LAPRAS_DOLL, SLOT_BIG_DOLL, OBJ_EVENT_GFX_BIG_LAPRAS_DOLL),
    DECO(30, "PIKACHU DOLL", FLAG_DECO_PIKACHU_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_PIKACHU_DOLL),
    DECO(31, "SURF PIKACHU DOLL", FLAG_DECO_SURFING_PIKACHU_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_PIKACHU_DOLL),
    DECO(32, "CLEFAIRY DOLL", FLAG_DECO_CLEFAIRY_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_CLEFAIRY_DOLL),
    DECO(33, "JIGGLYPUFF DOLL", FLAG_DECO_JIGGLYPUFF_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_JIGGLYPUFF_DOLL),
    DECO(34, "BULBASAUR DOLL", FLAG_DECO_BULBASAUR_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_BULBASAUR_DOLL),
    DECO(35, "CHARMANDER DOLL", FLAG_DECO_CHARMANDER_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_CHARMANDER_DOLL),
    DECO(36, "SQUIRTLE DOLL", FLAG_DECO_SQUIRTLE_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_SQUIRTLE_DOLL),
    DECO(37, "POLIWAG DOLL", FLAG_DECO_POLIWAG_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_POLIWAG_DOLL),
    DECO(38, "DIGLETT DOLL", FLAG_DECO_DIGLETT_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_DIGLETT),
    DECO(39, "STARYU DOLL", FLAG_DECO_STARYU_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_STARYU_DOLL),
    DECO(40, "MAGIKARP DOLL", FLAG_DECO_MAGIKARP_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_MAGIKARP_DOLL),
    DECO(41, "ODDISH DOLL", FLAG_DECO_ODDISH_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_ODDISH_DOLL),
    DECO(42, "GENGAR DOLL", FLAG_DECO_GENGAR_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_GENGAR_DOLL),
    DECO(43, "SHELLDER DOLL", FLAG_DECO_SHELLDER_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_SHELLDER_DOLL),
    DECO(44, "GRIMER DOLL", FLAG_DECO_GRIMER_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_GRIMER_DOLL),
    DECO(45, "VOLTORB DOLL", FLAG_DECO_VOLTORB_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_VOLTORB),
    DECO(46, "WEEDLE DOLL", FLAG_DECO_WEEDLE_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_WEEDLE_DOLL),
    DECO(47, "UNOWN DOLL", FLAG_DECO_UNOWN_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_UNOWN_DOLL),
    DECO(48, "GEODUDE DOLL", FLAG_DECO_GEODUDE_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_GEODUDE_DOLL),
    DECO(49, "MACHOP DOLL", FLAG_DECO_MACHOP_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_MACHOP),
    DECO(50, "TENTACOOL DOLL", FLAG_DECO_TENTACOOL_DOLL, SLOT_ORNAMENT, OBJ_EVENT_GFX_TENTACOOL_DOLL),
    DECO(51, "GOLD TROPHY", FLAG_DECO_GOLD_TROPHY, SLOT_ORNAMENT, 0),
    DECO(52, "SILVER TROPHY", FLAG_DECO_SILVER_TROPHY, SLOT_ORNAMENT, 0),
};

static const u16 sSlotVars[] =
{
    [SLOT_BED] = VAR_CRYSTAL_DECO_BED,
    [SLOT_CARPET] = VAR_CRYSTAL_DECO_CARPET,
    [SLOT_PLANT] = VAR_CRYSTAL_DECO_PLANT,
    [SLOT_POSTER] = VAR_CRYSTAL_DECO_POSTER,
    [SLOT_CONSOLE] = VAR_CRYSTAL_DECO_CONSOLE,
    [SLOT_ORNAMENT] = VAR_CRYSTAL_DECO_LEFT_ORNAMENT,
    [SLOT_BIG_DOLL] = VAR_CRYSTAL_DECO_BIG_DOLL,
};

static const u8 sText_Bed[] = _("BED");
static const u8 sText_Carpet[] = _("CARPET");
static const u8 sText_Plant[] = _("PLANT");
static const u8 sText_Poster[] = _("POSTER");
static const u8 sText_Console[] = _("GAME CONSOLE");
static const u8 sText_Ornament[] = _("ORNAMENT");
static const u8 sText_BigDoll[] = _("BIG DOLL");
static const u8 sText_Exit[] = _("EXIT");
static const u8 sText_PutAway[] = _("PUT IT AWAY");
static const u8 sText_Cancel[] = _("CANCEL");
static const u8 sText_LeftSide[] = _("LEFT SIDE");
static const u8 sText_RightSide[] = _("RIGHT SIDE");
static const u8 sText_SetUp[] = _("Set up the {STR_VAR_1}.$");
static const u8 sText_PutAwayDone[] = _("Put away the {STR_VAR_1}.$");
static const u8 sText_NothingToChoose[] = _("There's nothing to choose.$");
static const u8 sText_AlreadySetUp[] = _("That's already set up.$");
static const u8 sText_WhichSide[] = _("Which side do you want to put it on?$");
static const u8 sText_NothingPlaced[] = _("Nothing's set up there.$");

static const u8 *const sCategoryNames[] =
{
    sText_Bed, sText_Carpet, sText_Plant, sText_Poster, sText_Console, sText_Ornament, sText_BigDoll,
};

static EWRAM_DATA bool8 sChanged = FALSE;
static EWRAM_DATA struct ListMenuItem sItems[ARRAY_COUNT(sDecos) + 2] = {0};
static EWRAM_DATA u8 sCategory = 0;
static EWRAM_DATA u8 sChosen = 0;

static const struct WindowTemplate sListWindow =
{
    .bg = 0, .tilemapLeft = 1, .tilemapTop = 1, .width = 14, .height = 12, .paletteNum = 15, .baseBlock = 0x10,
};

#define tListTaskId data[0]
#define tWindowId   data[1]

static void Task_ShowCategories(u8 taskId);
static void Task_HandleCategoryInput(u8 taskId);
static void Task_HandleItemInput(u8 taskId);
static void Task_HandleSideInput(u8 taskId);

static bool8 IsDeco(u8 id)
{
    return id < ARRAY_COUNT(sDecos) && sDecos[id].name != NULL;
}

static const u8 *DecoName(u8 id)
{
    return IsDeco(id) ? sDecos[id].name : sText_Cancel;
}

static void OpenList(u8 taskId, u16 count, TaskFunc input)
{
    s16 *data = gTasks[taskId].data;
    struct ListMenuTemplate t = {0};

    tWindowId = AddWindow(&sListWindow);
    SetStandardWindowBorderStyle(tWindowId, FALSE);
    t.items = sItems;
    t.totalItems = count;
    t.maxShowed = count < 6 ? count : 6;
    t.windowId = tWindowId;
    t.item_X = 8;
    t.upText_Y = 1;
    t.cursorPal = 2;
    t.fillValue = 1;
    t.cursorShadowPal = 3;
    t.fontId = 2;
    t.cursorKind = 0;
    tListTaskId = ListMenuInit(&t, 0, 0);
    ScheduleBgCopyTilemapToVram(0);
    gTasks[taskId].func = input;
}

static void CloseList(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    DestroyListMenuTask(tListTaskId, NULL, NULL);
    ClearStdWindowAndFrameToTransparent(tWindowId, TRUE);
    RemoveWindow(tWindowId);
}

void Crystal_DoDecorationMenu(u8 taskId)
{
    Task_ShowCategories(taskId);
}

static void Task_ShowCategories(u8 taskId)
{
    u8 i;
    for (i = 0; i < NUM_CATEGORIES; i++)
    {
        sItems[i].name = sCategoryNames[i];
        sItems[i].id = i;
    }
    sItems[i].name = sText_Exit;
    sItems[i].id = LIST_CANCEL;
    OpenList(taskId, NUM_CATEGORIES + 1, Task_HandleCategoryInput);
}

static void ShowResult(u8 taskId, const u8 *text)
{
    DisplayItemMessageOnField(taskId, text, Task_ShowCategories);
}

static void Task_HandleCategoryInput(u8 taskId)
{
    s32 id = ListMenu_ProcessInput(gTasks[taskId].tListTaskId);
    u8 i, count = 0;

    if (id == LIST_NOTHING_CHOSEN)
        return;
    PlaySE(SE_SELECT);
    CloseList(taskId);
    if (id == LIST_CANCEL)
    {
        ReshowPlayerPC(taskId);
        return;
    }
    sCategory = id;
    for (i = 0; i < ARRAY_COUNT(sDecos); i++)
    {
        if (IsDeco(i) && sDecos[i].category == sCategory && FlagGet(sDecos[i].flag))
        {
            sItems[count].name = sDecos[i].name;
            sItems[count].id = i;
            count++;
        }
    }
    if (count == 0)
    {
        ShowResult(taskId, sText_NothingToChoose);
        return;
    }
    sItems[count].name = sText_PutAway;
    sItems[count].id = 0;
    count++;
    sItems[count].name = sText_Cancel;
    sItems[count].id = LIST_CANCEL;
    count++;
    OpenList(taskId, count, Task_HandleItemInput);
}

static void PlaceDeco(u8 taskId, u16 var)
{
    u8 id = sChosen;
    u16 other = 0;

    if (sCategory == SLOT_ORNAMENT)
        other = var == VAR_CRYSTAL_DECO_LEFT_ORNAMENT ? VAR_CRYSTAL_DECO_RIGHT_ORNAMENT : VAR_CRYSTAL_DECO_LEFT_ORNAMENT;
    if (VarGet(var) == id)
    {
        ShowResult(taskId, sText_AlreadySetUp);
        return;
    }
    if (other && VarGet(other) == id)
        VarSet(other, 0); // the same doll can't sit on both sides
    VarSet(var, id);
    sChanged = TRUE;
    StringCopy(gStringVar1, DecoName(id));
    StringExpandPlaceholders(gStringVar4, sText_SetUp);
    ShowResult(taskId, gStringVar4);
}

static void Task_HandleItemInput(u8 taskId)
{
    s32 id = ListMenu_ProcessInput(gTasks[taskId].tListTaskId);

    if (id == LIST_NOTHING_CHOSEN)
        return;
    PlaySE(SE_SELECT);
    CloseList(taskId);
    if (id == LIST_CANCEL)
    {
        Task_ShowCategories(taskId);
        return;
    }
    sChosen = id;
    if (sCategory == SLOT_ORNAMENT)
    {
        sItems[0].name = sText_LeftSide;
        sItems[0].id = 0;
        sItems[1].name = sText_RightSide;
        sItems[1].id = 1;
        sItems[2].name = sText_Cancel;
        sItems[2].id = LIST_CANCEL;
        OpenList(taskId, 3, Task_HandleSideInput);
        return;
    }
    if (sChosen == 0)
    {
        u16 var = sSlotVars[sCategory];
        if (VarGet(var) == 0)
        {
            ShowResult(taskId, sText_NothingPlaced);
            return;
        }
        StringCopy(gStringVar1, DecoName(VarGet(var)));
        VarSet(var, 0);
        sChanged = TRUE;
        StringExpandPlaceholders(gStringVar4, sText_PutAwayDone);
        ShowResult(taskId, gStringVar4);
        return;
    }
    PlaceDeco(taskId, sSlotVars[sCategory]);
}

static void Task_HandleSideInput(u8 taskId)
{
    s32 id = ListMenu_ProcessInput(gTasks[taskId].tListTaskId);
    u16 var;

    if (id == LIST_NOTHING_CHOSEN)
        return;
    PlaySE(SE_SELECT);
    CloseList(taskId);
    if (id == LIST_CANCEL)
    {
        Task_ShowCategories(taskId);
        return;
    }
    var = id == 0 ? VAR_CRYSTAL_DECO_LEFT_ORNAMENT : VAR_CRYSTAL_DECO_RIGHT_ORNAMENT;
    if (sChosen == 0)
    {
        if (VarGet(var) == 0)
        {
            ShowResult(taskId, sText_NothingPlaced);
            return;
        }
        StringCopy(gStringVar1, DecoName(VarGet(var)));
        VarSet(var, 0);
        sChanged = TRUE;
        StringExpandPlaceholders(gStringVar4, sText_PutAwayDone);
        ShowResult(taskId, gStringVar4);
        return;
    }
    PlaceDeco(taskId, var);
}

// specialvar VAR_RESULT, Crystal_DecorationsChanged: TRUE once after the menu changed the room.
bool8 Crystal_DecorationsChanged(void)
{
    bool8 changed = sChanged;
    sChanged = FALSE;
    return changed;
}

// Crystal's `warp NONE, 0, 0` after decorating: reload the room where the player stands.
void Crystal_ReloadMapAtPlayerPosition(void)
{
    s16 x, y;
    PlayerGetDestCoords(&x, &y);
    SetWarpDestination(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum, -1, x - 7, y - 7);
    DoWarp();
    ResetInitialPlayerAvatarState();
}

static void SetObject(u16 slotVar, u16 gfxVar, u16 hideFlag)
{
    u8 id = VarGet(slotVar);
    if (IsDeco(id) && sDecos[id].gfx != 0)
    {
        VarSet(gfxVar, sDecos[id].gfx);
        FlagClear(hideFlag);
    }
    else
    {
        FlagSet(hideFlag);
    }
}

// ToggleDecorationsVisibility (MAPCALLBACK_NEWMAP of the player's room).
void Crystal_ToggleDecorationsVisibility(void)
{
    if (!FlagGet(FLAG_CRYSTAL_DECO_INITIALIZED))
    {
        // InitDecorations: the room starts with the feathery bed and the Town Map.
        FlagSet(FLAG_CRYSTAL_DECO_INITIALIZED);
        if (VarGet(VAR_CRYSTAL_DECO_BED) == 0)
            VarSet(VAR_CRYSTAL_DECO_BED, CRYSTAL_DECO_FEATHERY_BED);
        if (VarGet(VAR_CRYSTAL_DECO_POSTER) == 0)
            VarSet(VAR_CRYSTAL_DECO_POSTER, CRYSTAL_DECO_TOWN_MAP);
    }
    SetObject(VAR_CRYSTAL_DECO_CONSOLE, VAR_OBJ_GFX_ID_6, FLAG_PLAYERS_HOUSE_2F_CONSOLE);
    SetObject(VAR_CRYSTAL_DECO_LEFT_ORNAMENT, VAR_OBJ_GFX_ID_7, FLAG_PLAYERS_HOUSE_2F_DOLL_1);
    SetObject(VAR_CRYSTAL_DECO_RIGHT_ORNAMENT, VAR_OBJ_GFX_ID_8, FLAG_PLAYERS_HOUSE_2F_DOLL_2);
    SetObject(VAR_CRYSTAL_DECO_BIG_DOLL, VAR_OBJ_GFX_ID_9, FLAG_PLAYERS_HOUSE_2F_BIG_DOLL);
    if (VarGet(VAR_CRYSTAL_DECO_POSTER))
        FlagSet(FLAG_PLAYERS_ROOM_POSTER);
    else
        FlagClear(FLAG_PLAYERS_ROOM_POSTER);
}

// ON_LOAD of the player's room (FireRed's bedroom, porting/crystal_art/frlg_house.py):
// draws the bed, carpet, plant and poster that are set up. The room as built
// shows what a new game has: FireRed's bed (the Feathery Bed), FireRed's rug
// with no carpet over it, the Town Map by the stairs and no plant. The
// numbers are the ones frlg_house.py gives its decoration metatiles (ROOM).
#define ROOM_FLOOR        0x300
#define ROOM_FLOOR_SHADE  0x301   // along the left wall
#define ROOM_WALL_TOP     0x302
#define ROOM_WALL         0x303
#define ROOM_BED          0x310   // + 9 * (pink, polkadot, Pikachu) + square
#define ROOM_CARPET       0x330   // + 12 * (red, blue, yellow, green) + piece
#define ROOM_POSTER       0x360   // + 2 * (Town Map, Pikachu, Clefairy, Jigglypuff): upper, lower
#define ROOM_PLANT        0x368   // + 2 * (Magna, Tropic, Jumbo): top, pot

#define BED_X     1
#define BED_Y     4
#define CARPET_X  4
#define CARPET_Y  4
#define POSTER_X  11
#define POSTER_Y  0
#define PLANT_X   11
#define PLANT_Y   7
#define BIG_DOLL_X 9    // its object: the bottom left of the 2x2 squares it covers
#define BIG_DOLL_Y 6

static void SetRoomMetatile(s16 x, s16 y, u16 metatileId, bool8 solid)
{
    MapGridSetMetatileIdAt(x + 7, y + 7, solid ? (metatileId | METATILE_COLLISION_MASK) : metatileId);
}

void Crystal_SetUpRoomDecorations(void)
{
    // the rug's pieces, as FireRed lays them under its TV (9) and the TV's
    // stand (10), which are solid
    static const u8 sCarpetPieces[4][5] =
    {
        {0, 1, 9, 1, 2},
        {3, 4, 10, 4, 5},
        {3, 4, 4, 4, 5},
        {6, 7, 7, 7, 8},
    };
    u16 bed = VarGet(VAR_CRYSTAL_DECO_BED);
    u16 carpet = VarGet(VAR_CRYSTAL_DECO_CARPET);
    u16 plant = VarGet(VAR_CRYSTAL_DECO_PLANT);
    u16 poster = VarGet(VAR_CRYSTAL_DECO_POSTER);
    u8 x, y;

    if (!FlagGet(FLAG_CRYSTAL_DECO_INITIALIZED))
    {
        // (a new game starts in this room before its decorations are set up)
        if (bed == 0)
            bed = CRYSTAL_DECO_FEATHERY_BED;
        if (poster == 0)
            poster = CRYSTAL_DECO_TOWN_MAP;
    }

    if (bed != CRYSTAL_DECO_FEATHERY_BED)
    {
        for (y = 0; y < 3; y++)
        {
            for (x = 0; x < 3; x++)
            {
                if (bed >= 3 && bed <= 5)   // only the foot's middle square is solid, as in FireRed
                    SetRoomMetatile(BED_X + x, BED_Y + y, ROOM_BED + 9 * (bed - 3) + y * 3 + x, x == 1 && y == 2);
                else
                    SetRoomMetatile(BED_X + x, BED_Y + y, x == 0 ? ROOM_FLOOR_SHADE : ROOM_FLOOR, FALSE);
            }
        }
    }
    if (carpet >= 7 && carpet <= 10)
    {
        for (y = 0; y < 4; y++)
            for (x = 0; x < 5; x++)
                SetRoomMetatile(CARPET_X + x, CARPET_Y + y, ROOM_CARPET + 12 * (carpet - 7) + sCarpetPieces[y][x], sCarpetPieces[y][x] >= 9);
    }
    if (plant >= 12 && plant <= 14)
    {
        SetRoomMetatile(PLANT_X, PLANT_Y, ROOM_PLANT + 2 * (plant - 12), TRUE);
        SetRoomMetatile(PLANT_X, PLANT_Y + 1, ROOM_PLANT + 2 * (plant - 12) + 1, TRUE);
    }
    if (poster >= 17 && poster <= 19)
    {
        SetRoomMetatile(POSTER_X, POSTER_Y, ROOM_POSTER + 2 * (poster - 16), TRUE);
        SetRoomMetatile(POSTER_X, POSTER_Y + 1, ROOM_POSTER + 2 * (poster - 16) + 1, TRUE);
    }
    else if (poster != CRYSTAL_DECO_TOWN_MAP)
    {
        SetRoomMetatile(POSTER_X, POSTER_Y, ROOM_WALL_TOP, TRUE);
        SetRoomMetatile(POSTER_X, POSTER_Y + 1, ROOM_WALL, TRUE);
    }
    // The big doll's object sits on the bottom left of the 2x2 squares it
    // covers; the other three are solid while it is out. A sign on the bottom
    // right one lets it be examined from either square below.
    if (!FlagGet(FLAG_PLAYERS_HOUSE_2F_BIG_DOLL))
    {
        MapGridSetMetatileImpassabilityAt(BIG_DOLL_X + 7, BIG_DOLL_Y - 1 + 7, TRUE);
        MapGridSetMetatileImpassabilityAt(BIG_DOLL_X + 1 + 7, BIG_DOLL_Y - 1 + 7, TRUE);
        MapGridSetMetatileImpassabilityAt(BIG_DOLL_X + 1 + 7, BIG_DOLL_Y + 7, TRUE);
    }
}

// describedecoration: VAR_0x8004 = Crystal DECODESC_* (0 poster, 1 left doll, 2 right doll,
// 3 big doll, 4 console). Buffers the decoration's name; FALSE when nothing is there.
bool8 Crystal_DescribeDecoration(void)
{
    static const u16 sDescVars[] =
    {
        VAR_CRYSTAL_DECO_POSTER, VAR_CRYSTAL_DECO_LEFT_ORNAMENT, VAR_CRYSTAL_DECO_RIGHT_ORNAMENT,
        VAR_CRYSTAL_DECO_BIG_DOLL, VAR_CRYSTAL_DECO_CONSOLE,
    };
    u8 id;

    if (gSpecialVar_0x8004 >= ARRAY_COUNT(sDescVars))
        return FALSE;
    id = VarGet(sDescVars[gSpecialVar_0x8004]);
    if (!IsDeco(id))
        return FALSE;
    StringCopy(gStringVar1, sDecos[id].name);
    return TRUE;
}
