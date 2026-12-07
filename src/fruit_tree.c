#include "global.h"
#include "clock.h"
#include "event_data.h"
#include "fieldmap.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "item.h"
#include "event_object_movement.h"
#include "script.h"
#include "sprite.h"
#include "constants/event_objects.h"
#include "constants/vars.h"
#include "constants/event_bg.h"
#include "constants/fruit_trees.h"
#include "constants/items.h"
#include "constants/metatile_labels.h"

// Fruit tree IDs are 1-indexed so field_control_avatar code doesn't have a fit
// with a "NULL script pointer" (AKA zero in the ID field)

static const u16 sFruitTrees[] = 
{
    [FRUIT_TREE_ROUTE_29 - 1]       = ITEM_ORAN_BERRY,
    [FRUIT_TREE_ROUTE_30_1 - 1]     = ITEM_ORAN_BERRY,
    [FRUIT_TREE_ROUTE_30_2 - 1]     = ITEM_PECHA_BERRY,
    [FRUIT_TREE_ROUTE_31 - 1]       = ITEM_PERSIM_BERRY,
    [FRUIT_TREE_VIOLET_CITY - 1]    = ITEM_CHERI_BERRY,
    [FRUIT_TREE_ROUTE_33 - 1]       = ITEM_PECHA_BERRY,
    [FRUIT_TREE_AZALEA_TOWN - 1]    = ITEM_WHT_APRICORN,
    [FRUIT_TREE_ROUTE_35 - 1]       = ITEM_LEPPA_BERRY,
    [FRUIT_TREE_ROUTE_36 - 1]       = ITEM_RAWST_BERRY,
    [FRUIT_TREE_ROUTE_46_1 - 1]     = ITEM_ORAN_BERRY,
    [FRUIT_TREE_ROUTE_46_2 - 1]     = ITEM_CHERI_BERRY,
};

void GetFruitTreeItem(void)
{
    u8 treeId = gSpecialVar_0x8004;

    DoTimeBasedEvents();

    if (!FlagGet(FLAG_FRUIT_TREES_START + treeId - 1))
        gSpecialVar_Result = sFruitTrees[treeId - 1];
    else
        gSpecialVar_Result = 0;
}

u16 GetFruitTreeMetatileTaken(u16 treeId)
{
    //MapGridSetMetatileIdAt(x, y, sFruitTrees[treeId].takenMetatileId | METATILE_COLLISION_MASK);
    return METATILE_General_FruitTreeTop_NoFruit;
}

u16 GetFruitTreeMetatileGrown(u16 treeId)
{
    //MapGridSetMetatileIdAt(x, y, sFruitTrees[treeId].grownMetatileId | METATILE_COLLISION_MASK);
    return METATILE_General_FruitTreeTop;
}

void SetFruitTreeMetatileTakenFromId(void)
{
    u16 bgId;
    const struct MapEvents *events = gMapHeader.events;
    u16 treeId = gSpecialVar_0x8004;
    
    for (bgId = 0; bgId < events->bgEventCount; bgId++)
    {
        if (events->bgEvents[bgId].kind == BG_EVENT_FRUIT_TREE &&
            events->bgEvents[bgId].bgUnion.berryTreeId == treeId)
        {
            s16 x = events->bgEvents[bgId].x + 7;
            s16 y = events->bgEvents[bgId].y + 6;
            MapGridSetMetatileIdAt(x, y, GetFruitTreeMetatileTaken(treeId));
            CurrentMapDrawMetatileAt(x, y);
            break;
        }
    }
}

void SetFruitTreeMetatiles(bool8 redrawMetatile)
{
    struct MapEvents const *events = gMapHeader.events;
    u16 bgId;
    u16 metatile;

    for (bgId = 0; bgId < events->bgEventCount; bgId++)
    {
        if (events->bgEvents[bgId].kind == BG_EVENT_FRUIT_TREE)
        {
            u16 treeId = events->bgEvents[bgId].bgUnion.berryTreeId;
            s16 x = events->bgEvents[bgId].x + 7;
            s16 y = events->bgEvents[bgId].y + 6;
            
            if (FlagGet(FLAG_FRUIT_TREES_START + treeId - 1))
                metatile = GetFruitTreeMetatileTaken(treeId);
            else
                metatile = GetFruitTreeMetatileGrown(treeId);

            MapGridSetMetatileIdAt(x, y, metatile);

            if (redrawMetatile)
                CurrentMapDrawMetatileAt(x, y);
        }
    }
}

void SetFruitTreeMetatilesOnConnectedMap(int x, int y, struct MapHeader const *connectedMapHeader, int x2, int y2, int width, int height)
{
    struct MapEvents const *events = connectedMapHeader->events;
    u16 bgId;
    u16 metatile;

    for (bgId = 0; bgId < events->bgEventCount; bgId++)
    {
        if (events->bgEvents[bgId].kind == BG_EVENT_FRUIT_TREE)
        {
            u16 treeId = events->bgEvents[bgId].bgUnion.berryTreeId;
            s16 treeX = events->bgEvents[bgId].x - x2;
            s16 treeY = events->bgEvents[bgId].y - y2 - 1; // adjust for top of tree

            if (treeX >= 0 && treeX < width
             && treeY >= 0 && treeY < height)
            {
                if (FlagGet(FLAG_FRUIT_TREES_START + treeId - 1))
                    metatile = GetFruitTreeMetatileTaken(treeId);
                else
                    metatile = GetFruitTreeMetatileGrown(treeId);

                MapGridSetMetatileIdAt(x + treeX, y + treeY, metatile);
            }
        }
    }
}

// Crystal's fruit trees (pokecrystal data/items/fruit_trees.asm), in FRUITTREE_* order:
// converted maps set VAR_0x8004 to the tree number (1-based) and run
// Crystal_EventScript_FruitTree. Each tree bears fruit once a day; the daily
// flags FLAG_FRUIT_TREES_START + n - 1 are cleared at the day change.
#define CRYSTAL_NUM_FRUIT_TREES 30

static const u16 sCrystalFruitTreeItems[CRYSTAL_NUM_FRUIT_TREES] =
{
    ITEM_BERRY,        // ROUTE_29
    ITEM_BERRY,        // ROUTE_30_1
    ITEM_BERRY,        // ROUTE_38
    ITEM_BERRY,        // ROUTE_46_1
    ITEM_PSNCUREBERRY, // ROUTE_30_2
    ITEM_PSNCUREBERRY, // ROUTE_33
    ITEM_BITTER_BERRY, // ROUTE_31
    ITEM_BITTER_BERRY, // ROUTE_43
    ITEM_PRZCUREBERRY, // VIOLET_CITY
    ITEM_PRZCUREBERRY, // ROUTE_46_2
    ITEM_MYSTERYBERRY, // ROUTE_35
    ITEM_MYSTERYBERRY, // ROUTE_45
    ITEM_ICE_BERRY,    // ROUTE_36
    ITEM_ICE_BERRY,    // ROUTE_26
    ITEM_MINT_BERRY,   // ROUTE_39
    ITEM_BURNT_BERRY,  // ROUTE_44
    ITEM_RED_APRICORN, // ROUTE_37_1
    ITEM_BLU_APRICORN, // ROUTE_37_2
    ITEM_BLK_APRICORN, // ROUTE_37_3
    ITEM_WHT_APRICORN, // AZALEA_TOWN
    ITEM_PNK_APRICORN, // ROUTE_42_1
    ITEM_GRN_APRICORN, // ROUTE_42_2
    ITEM_YLW_APRICORN, // ROUTE_42_3
    ITEM_BERRY,        // ROUTE_11
    ITEM_PSNCUREBERRY, // ROUTE_2
    ITEM_BITTER_BERRY, // ROUTE_1
    ITEM_PRZCUREBERRY, // ROUTE_8
    ITEM_ICE_BERRY,    // PEWTER_CITY_1
    ITEM_MINT_BERRY,   // PEWTER_CITY_2
    ITEM_BURNT_BERRY,  // FUCHSIA_CITY
};

static u16 CrystalFruitTreeIndex(void)
{
    u16 tree = gSpecialVar_0x8004;
    if (tree < 1 || tree > CRYSTAL_NUM_FRUIT_TREES)
        tree = 1;
    return tree - 1;
}

u16 Crystal_GetFruitTreeItem(void)
{
    DoTimeBasedEvents(); // a new day regrows every tree
    return sCrystalFruitTreeItems[CrystalFruitTreeIndex()];
}

extern const struct SpriteFrameImage gObjectEventPicTable_CrystalFruitTree[];
extern const struct SpriteFrameImage gObjectEventPicTable_CrystalFruitTreeEmpty[];

// A tree's object script is "setvar VAR_0x8004, <tree>; goto Crystal_EventScript_FruitTree".
// Returns the tree number (1-30), or 0 if the object isn't a fruit tree.
static u16 FruitTreeIdOfObject(u8 objectEventId)
{
    const u8 *script;
    u16 tree;

    if (objectEventId >= OBJECT_EVENTS_COUNT || !gObjectEvents[objectEventId].active
     || gObjectEvents[objectEventId].graphicsId != OBJ_EVENT_GFX_FRUIT_TREE)
        return 0;
    script = GetObjectEventScriptPointerByObjectEventId(objectEventId);
    if (script == NULL || script[0] != 0x16 /* setvar */
     || (script[1] | (script[2] << 8)) != VAR_0x8004)
        return 0;
    tree = script[3] | (script[4] << 8);
    if (tree < 1 || tree > CRYSTAL_NUM_FRUIT_TREES)
        return 0;
    return tree;
}

// Picked trees show no fruit until it regrows the next day.
void Crystal_UpdateFruitTreeSprite(u8 objectEventId)
{
    struct Sprite *sprite;
    const struct SpriteFrameImage *images;
    u16 tree = FruitTreeIdOfObject(objectEventId);

    if (tree == 0 || gObjectEvents[objectEventId].spriteId >= MAX_SPRITES)
        return;
    sprite = &gSprites[gObjectEvents[objectEventId].spriteId];
    images = FlagGet(FLAG_FRUIT_TREES_START + tree - 1)
           ? gObjectEventPicTable_CrystalFruitTreeEmpty : gObjectEventPicTable_CrystalFruitTree;
    if (sprite->images != images)
    {
        sprite->images = images;
        StartSpriteAnim(sprite, 0); // copies the new frame into VRAM
    }
}

void Crystal_UpdateFruitTreeSprites(void)
{
    u8 i;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
        Crystal_UpdateFruitTreeSprite(i);
}

// TRUE if the tree was already picked today.
u16 Crystal_CheckFruitTree(void)
{
    u16 picked = FlagGet(FLAG_FRUIT_TREES_START + CrystalFruitTreeIndex());
    Crystal_UpdateFruitTreeSprites(); // a new day may have just regrown it
    return picked;
}

void Crystal_PickFruitTree(void)
{
    FlagSet(FLAG_FRUIT_TREES_START + CrystalFruitTreeIndex());
    Crystal_UpdateFruitTreeSprites();
}
