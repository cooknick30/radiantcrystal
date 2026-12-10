// HGSS-style following Pokémon.
//
// The Pokémon picked with FOLLOW in the party menu is an ordinary object event
// (local id OBJ_EVENT_ID_FOLLOWER, graphics OBJ_EVENT_GFX_FOLLOWER) that steps
// onto each tile the player leaves. Every movement the player starts goes through
// ObjectEventSetHeldMovement, which reports it here; the follower then walks (or
// runs, slides or hops a ledge) to the tile the player is leaving, at the
// player's speed.
//
// The follower is removed while surfing, diving or riding a bike, and while it
// has fainted. After a warp, a cutscene that walks anyone around, or another
// character following the player, it waits hidden on the player's tile and
// steps out when the player next moves, like coming out of its Poké Ball.
#include "global.h"
#include "follower.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "script.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "day_night.h"
#include "data.h"
#include "game_build.h"
#include "text.h"
#include "constants/event_objects.h"
#include "constants/event_object_movement.h"
#include "constants/map_types.h"
#include "constants/maps.h"
#include "constants/species.h"
#include "constants/vars.h"

extern const struct OamData gObjectEventBaseOam_32x32;
extern const struct SubspriteTable gObjectEventSpriteOamTables_32x32[];
extern const union AffineAnimCmd *const gDummySpriteAffineAnimTable[];

bool8 Crystal_IsFollowActive(void);

#include "data/object_events/follower_pics.h"

#define STATE_ENABLED 1

enum {
    SPEED_NONE,
    SPEED_SLOW,
    SPEED_NORMAL,
    SPEED_FAST,
    SPEED_FASTEST,
    SPEED_SLIDE,
};

#define QUEUE_LEN 4

struct FollowerStep
{
    s16 x, y;
    u8 speed;
    u8 dir;
};

static EWRAM_DATA struct
{
    struct ObjectEventGraphicsInfo info;
    struct SpriteFrameImage images[8];
    struct FollowerStep queue[QUEUE_LEN];
    u8 queueCount;
    bool8 scriptHidden;
    u16 gfxKey; // species + 1, or the Unown letter + 1 + SPECIES_EGG; 0 = not built
    bool8 shiny;
} sFollower = {0};

// Frames: 0 south, 1 south step, 2 north, 3 north step, 4 west, 5 west step,
// (6 east, 7 east step for the two asymmetric sprites).
#define FRAMES(name, a, b, flip)                                                         \
static const union AnimCmd sAnim_Face##name[] = {                                        \
    ANIMCMD_FRAME(a, 24, .hFlip = flip), ANIMCMD_FRAME(b, 24, .hFlip = flip), ANIMCMD_JUMP(0) }; \
static const union AnimCmd sAnim_Go##name[] = {                                          \
    ANIMCMD_FRAME(a, 6, .hFlip = flip), ANIMCMD_FRAME(b, 6, .hFlip = flip),              \
    ANIMCMD_FRAME(b, 6, .hFlip = flip), ANIMCMD_FRAME(a, 6, .hFlip = flip), ANIMCMD_JUMP(0) }; \
static const union AnimCmd sAnim_GoFast##name[] = {                                      \
    ANIMCMD_FRAME(a, 4, .hFlip = flip), ANIMCMD_FRAME(b, 4, .hFlip = flip),              \
    ANIMCMD_FRAME(b, 4, .hFlip = flip), ANIMCMD_FRAME(a, 4, .hFlip = flip), ANIMCMD_JUMP(0) }; \
static const union AnimCmd sAnim_GoFaster##name[] = {                                    \
    ANIMCMD_FRAME(a, 2, .hFlip = flip), ANIMCMD_FRAME(b, 2, .hFlip = flip),              \
    ANIMCMD_FRAME(b, 2, .hFlip = flip), ANIMCMD_FRAME(a, 2, .hFlip = flip), ANIMCMD_JUMP(0) };

FRAMES(South, 0, 1, FALSE)
FRAMES(North, 2, 3, FALSE)
FRAMES(West, 4, 5, FALSE)
FRAMES(East, 4, 5, TRUE)
FRAMES(EastAsym, 6, 7, FALSE)

static const union AnimCmd *const sAnimTable_Follower[] = {
    sAnim_FaceSouth, sAnim_FaceNorth, sAnim_FaceWest, sAnim_FaceEast,
    sAnim_GoSouth, sAnim_GoNorth, sAnim_GoWest, sAnim_GoEast,
    sAnim_GoFastSouth, sAnim_GoFastNorth, sAnim_GoFastWest, sAnim_GoFastEast,
    sAnim_GoFasterSouth, sAnim_GoFasterNorth, sAnim_GoFasterWest, sAnim_GoFasterEast,
    sAnim_GoFasterSouth, sAnim_GoFasterNorth, sAnim_GoFasterWest, sAnim_GoFasterEast,
};

static const union AnimCmd *const sAnimTable_FollowerAsym[] = {
    sAnim_FaceSouth, sAnim_FaceNorth, sAnim_FaceWest, sAnim_FaceEastAsym,
    sAnim_GoSouth, sAnim_GoNorth, sAnim_GoWest, sAnim_GoEastAsym,
    sAnim_GoFastSouth, sAnim_GoFastNorth, sAnim_GoFastWest, sAnim_GoFastEastAsym,
    sAnim_GoFasterSouth, sAnim_GoFasterNorth, sAnim_GoFasterWest, sAnim_GoFasterEastAsym,
    sAnim_GoFasterSouth, sAnim_GoFasterNorth, sAnim_GoFasterWest, sAnim_GoFasterEastAsym,
};

static const u8 sText_NowFollowing[] = _("{STR_VAR_1} is following you now!{PAUSE_UNTIL_PRESS}");

// ---------------------------------------------------------------------------
// Which Pokémon follows

static u32 GetSavedPersonality(void)
{
    return VarGet(VAR_FOLLOWER_PERSONALITY_LO) | ((u32)VarGet(VAR_FOLLOWER_PERSONALITY_HI) << 16);
}

static const u32 *GetFollowerPic(u16 species, u32 personality)
{
    if (species == SPECIES_UNOWN)
        return sFollowerUnownPics[GetUnownLetterByPersonality(personality) % ARRAY_COUNT(sFollowerUnownPics)];
    if (species == SPECIES_NONE || species >= ARRAY_COUNT(sFollowerPics))
        return NULL;
    return sFollowerPics[species];
}

bool8 Follower_CanFollow(struct Pokemon *mon)
{
    if (GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES) == FALSE || GetMonData(mon, MON_DATA_IS_EGG))
        return FALSE;
    return GetFollowerPic(GetMonData(mon, MON_DATA_SPECIES), GetMonData(mon, MON_DATA_PERSONALITY)) != NULL;
}

bool8 Follower_IsEnabledFor(struct Pokemon *mon)
{
    return (VarGet(VAR_FOLLOWER_STATE) & STATE_ENABLED)
        && GetMonData(mon, MON_DATA_PERSONALITY) == GetSavedPersonality();
}

void Follower_SetMon(struct Pokemon *mon)
{
    u32 personality = GetMonData(mon, MON_DATA_PERSONALITY);

    VarSet(VAR_FOLLOWER_PERSONALITY_LO, personality & 0xFFFF);
    VarSet(VAR_FOLLOWER_PERSONALITY_HI, personality >> 16);
    VarSet(VAR_FOLLOWER_STATE, VarGet(VAR_FOLLOWER_STATE) | STATE_ENABLED);
    sFollower.gfxKey = 0;
}

void Follower_Stop(void)
{
    VarSet(VAR_FOLLOWER_STATE, VarGet(VAR_FOLLOWER_STATE) & ~STATE_ENABLED);
}

static struct Pokemon *GetFollowerMon(void)
{
    u32 personality;
    u8 i;

    if (!(VarGet(VAR_FOLLOWER_STATE) & STATE_ENABLED))
        return NULL;
    personality = GetSavedPersonality();
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gPlayerParty[i];
        if (GetMonData(mon, MON_DATA_PERSONALITY) == personality && Follower_CanFollow(mon))
            return mon;
    }
    return NULL;
}

static bool8 IsLinkRoom(void)
{
    u16 map = (gSaveBlock1Ptr->location.mapNum) | (gSaveBlock1Ptr->location.mapGroup << 8);

    return map == MAP_BATTLE_COLOSSEUM_2P || map == MAP_TRADE_CENTER || map == MAP_RECORD_CORNER
        || map == MAP_BATTLE_COLOSSEUM_4P || map == MAP_UNION_ROOM;
}

// The follower Pokémon to show now, or NULL when none should be out.
static struct Pokemon *GetMonToShow(void)
{
    struct Pokemon *mon = GetFollowerMon();

    if (mon == NULL || GetMonData(mon, MON_DATA_HP) == 0)
        return NULL;
    if (gPlayerAvatar.flags & (PLAYER_AVATAR_FLAG_BIKE | PLAYER_AVATAR_FLAG_SURFING | PLAYER_AVATAR_FLAG_UNDERWATER))
        return NULL;
    if (gPlayerAvatar.objectEventId >= OBJECT_EVENTS_COUNT || !gObjectEvents[gPlayerAvatar.objectEventId].active)
        return NULL;
    if (gMapHeader.mapType == MAP_TYPE_UNDERWATER || IsLinkRoom())
        return NULL;
    return mon;
}

// ---------------------------------------------------------------------------
// Graphics

static u16 GetGfxKey(struct Pokemon *mon)
{
    u16 species = GetMonData(mon, MON_DATA_SPECIES);

    if (species == SPECIES_UNOWN)
        return SPECIES_EGG + 1 + GetUnownLetterByPersonality(GetMonData(mon, MON_DATA_PERSONALITY));
    return species + 1;
}

static void BuildGraphicsInfo(struct Pokemon *mon)
{
    u16 species = SPECIES_BULBASAUR;
    u32 personality = 0;
    const u32 *pic;
    u8 i, frames;

    if (mon != NULL)
    {
        species = GetMonData(mon, MON_DATA_SPECIES);
        personality = GetMonData(mon, MON_DATA_PERSONALITY);
    }
    pic = GetFollowerPic(species, personality);
    if (pic == NULL)
    {
        species = SPECIES_BULBASAUR;
        pic = sFollowerPics[SPECIES_BULBASAUR];
    }

    sFollower.info.tileTag = 0xFFFF;
    sFollower.info.paletteTag1 = 0x11FF; // OBJ_EVENT_PAL_TAG_NONE
    sFollower.info.paletteTag2 = 0x11FF;
    sFollower.info.size = 512;
    sFollower.info.width = 32;
    sFollower.info.height = 32;
    sFollower.info.paletteSlot = FOLLOWER_PALETTE_SLOT;
    sFollower.info.shadowSize = SHADOW_SIZE_M;
    sFollower.info.inanimate = FALSE;
    sFollower.info.disableReflectionPaletteLoad = TRUE;
    sFollower.info.tracks = TRACKS_NONE;
    sFollower.info.oam = &gObjectEventBaseOam_32x32;
    sFollower.info.subspriteTables = gObjectEventSpriteOamTables_32x32;
    sFollower.info.affineAnims = gDummySpriteAffineAnimTable;
    if (species == SPECIES_KRABBY || species == SPECIES_KINGLER)
    {
        sFollower.info.anims = sAnimTable_FollowerAsym;
        frames = 8;
    }
    else
    {
        sFollower.info.anims = sAnimTable_Follower;
        frames = 6;
    }
    for (i = 0; i < ARRAY_COUNT(sFollower.images); i++)
    {
        sFollower.images[i].data = (const u8 *)pic + (i < frames ? i : 0) * 512;
        sFollower.images[i].size = 512;
    }
    sFollower.info.images = sFollower.images;
    sFollower.shiny = (mon != NULL) ? IsMonShiny(mon) : FALSE;
    sFollower.gfxKey = (mon != NULL) ? GetGfxKey(mon) : 0;
}

const struct ObjectEventGraphicsInfo *Follower_GetGraphicsInfo(void)
{
    if (sFollower.gfxKey == 0)
        BuildGraphicsInfo(GetFollowerMon());
    return &sFollower.info;
}

static void GetFollowerPalette(u16 *palette)
{
    struct Pokemon *mon = GetFollowerMon();
    u16 species = (mon != NULL) ? GetMonData(mon, MON_DATA_SPECIES) : SPECIES_BULBASAUR;
    bool8 shiny = (mon != NULL) ? IsMonShiny(mon) : FALSE;

    if (species == SPECIES_TOGETIC)
        CpuCopy16(shiny ? sFollowerPal_TogeticShiny : sFollowerPal_Togetic, palette, 32);
    else
        LZ77UnCompWram(shiny ? gMonShinyPaletteTable[species].data : gMonPaletteTable[species].data, palette);
}

void Follower_LoadPalette(void)
{
    u16 palette[16];

    GetFollowerPalette(palette);
    LoadPaletteDayNight(palette, 0x100 + FOLLOWER_PALETTE_SLOT * 16, sizeof(palette));
}

// For a picture of the follower outside the field (the room beside the shop's
// list): the screen hands out its sprite palettes by tag, so slot 1 is not
// the follower's there. Returns the slot the colours went to, or 0xFF.
u8 Follower_LoadPaletteForCopy(void)
{
    u16 palette[16];
    u8 slot = IndexOfSpritePaletteTag(FOLLOWER_COPY_PALETTE_TAG);

    if (slot == 0xFF)
        slot = AllocSpritePalette(FOLLOWER_COPY_PALETTE_TAG);
    if (slot == 0xFF)
        return 0xFF;
    GetFollowerPalette(palette);
    LoadPalette(palette, 0x100 + slot * 16, sizeof(palette));
    return slot;
}

// ---------------------------------------------------------------------------
// The follower object

bool8 Follower_IsFollowerObject(const struct ObjectEvent *objectEvent)
{
    return objectEvent->active && objectEvent->localId == OBJ_EVENT_ID_FOLLOWER
        && objectEvent->graphicsId == OBJ_EVENT_GFX_FOLLOWER;
}

static struct ObjectEvent *FindFollower(void)
{
    u8 i;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (Follower_IsFollowerObject(&gObjectEvents[i]))
            return &gObjectEvents[i];
    }
    return NULL;
}

bool8 Follower_PaletteActive(void)
{
    return FindFollower() != NULL;
}

u8 Follower_GetReflectionPaletteNum(const struct ObjectEvent *objectEvent, u8 paletteNum)
{
    if (Follower_IsFollowerObject(objectEvent))
        return paletteNum;
    paletteNum = gReflectionEffectPaletteMap[paletteNum];
    if (paletteNum == FOLLOWER_PALETTE_SLOT && FindFollower() != NULL)
        return 0;
    return paletteNum;
}

static void SetFollowerVisible(struct ObjectEvent *follower, bool8 visible)
{
    follower->invisible = !visible;
    if (follower->spriteId < MAX_SPRITES)
        gSprites[follower->spriteId].invisible = !visible;
}

// Put the follower on the player's tile, hidden, until the player moves.
static void WaitOnPlayer(struct ObjectEvent *follower)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];

    sFollower.queueCount = 0;
    ObjectEventClearHeldMovement(follower);
    MoveObjectEventToMapCoords(follower, player->currentCoords.x, player->currentCoords.y);
    follower->currentElevation = player->currentElevation;
    follower->previousElevation = player->previousElevation;
    SetFollowerVisible(follower, FALSE);
}

static void RemoveFollower(void)
{
    struct ObjectEvent *follower = FindFollower();

    sFollower.queueCount = 0;
    if (follower != NULL)
        RemoveObjectEvent(follower);
}

// Can the follower appear right behind the player when it first comes out?
static bool8 CanStandBehindPlayer(struct ObjectEvent *player, s16 x, s16 y)
{
    u8 behavior = MapGridGetMetatileBehaviorAt(x, y);

    if (MapGridIsImpassableAt(x, y) || GetMapBorderIdAt(x, y) == -1)
        return FALSE;
    if (MetatileBehavior_IsSurfableWaterOrUnderwater(behavior)
     || MetatileBehavior_IsJumpEast(behavior) || MetatileBehavior_IsJumpWest(behavior)
     || MetatileBehavior_IsJumpNorth(behavior) || MetatileBehavior_IsJumpSouth(behavior))
        return FALSE;
    if (MapGridGetZCoordAt(x, y) != player->currentElevation && MapGridGetZCoordAt(x, y) != 0 && player->currentElevation != 0)
        return FALSE;
    return GetObjectEventIdByXY(x, y) == OBJECT_EVENTS_COUNT;
}

static void SpawnFollower(struct Pokemon *mon, bool8 behind)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    struct ObjectEvent *follower;
    s16 x = player->currentCoords.x;
    s16 y = player->currentCoords.y;
    u8 dir = player->facingDirection;
    u8 objectEventId;

    BuildGraphicsInfo(mon);
    if (behind && !ObjectEventIsMovementOverridden(player))
    {
        s16 bx = x, by = y;
        MoveCoords(GetOppositeDirection(dir), &bx, &by);
        if (CanStandBehindPlayer(player, bx, by))
            x = bx, y = by;
    }
    objectEventId = SpawnSpecialObjectEventParameterized(OBJ_EVENT_GFX_FOLLOWER, MOVEMENT_TYPE_NONE,
                        OBJ_EVENT_ID_FOLLOWER, x, y, player->currentElevation);
    if (objectEventId >= OBJECT_EVENTS_COUNT)
        return;
    follower = &gObjectEvents[objectEventId];
    sFollower.queueCount = 0;
    follower->currentElevation = player->currentElevation;
    follower->previousElevation = player->currentElevation;
    SetObjectEventDirection(follower, dir);
    if (follower->spriteId < MAX_SPRITES)
        StartSpriteAnim(&gSprites[follower->spriteId], GetFaceDirectionAnimNum(dir));
    SetFollowerVisible(follower, x != player->currentCoords.x || y != player->currentCoords.y);
}

// ---------------------------------------------------------------------------
// Walking

static u8 GetPlayerMoveSpeed(u8 action, u8 *dir)
{
    if (action >= MOVEMENT_ACTION_WALK_SLOW_DOWN && action <= MOVEMENT_ACTION_WALK_SLOW_RIGHT)
        return *dir = action - MOVEMENT_ACTION_WALK_SLOW_DOWN + DIR_SOUTH, SPEED_SLOW;
    if (action >= MOVEMENT_ACTION_WALK_NORMAL_DOWN && action <= MOVEMENT_ACTION_WALK_NORMAL_RIGHT)
        return *dir = action - MOVEMENT_ACTION_WALK_NORMAL_DOWN + DIR_SOUTH, SPEED_NORMAL;
    if (action >= MOVEMENT_ACTION_JUMP_2_DOWN && action <= MOVEMENT_ACTION_JUMP_2_RIGHT)
        return *dir = action - MOVEMENT_ACTION_JUMP_2_DOWN + DIR_SOUTH, SPEED_NORMAL;
    if (action >= MOVEMENT_ACTION_WALK_FAST_DOWN && action <= MOVEMENT_ACTION_WALK_FAST_RIGHT)
        return *dir = action - MOVEMENT_ACTION_WALK_FAST_DOWN + DIR_SOUTH, SPEED_FAST;
    if (action >= MOVEMENT_ACTION_RIDE_WATER_CURRENT_DOWN && action <= MOVEMENT_ACTION_RIDE_WATER_CURRENT_RIGHT)
        return *dir = action - MOVEMENT_ACTION_RIDE_WATER_CURRENT_DOWN + DIR_SOUTH, SPEED_FASTEST;
    if (action >= MOVEMENT_ACTION_WALK_FASTEST_DOWN && action <= MOVEMENT_ACTION_WALK_FASTEST_RIGHT)
        return *dir = action - MOVEMENT_ACTION_WALK_FASTEST_DOWN + DIR_SOUTH, SPEED_FASTEST;
    if (action >= MOVEMENT_ACTION_SLIDE_DOWN && action <= MOVEMENT_ACTION_SLIDE_RIGHT)
        return *dir = action - MOVEMENT_ACTION_SLIDE_DOWN + DIR_SOUTH, SPEED_SLIDE;
    if (action >= MOVEMENT_ACTION_PLAYER_RUN_DOWN && action <= MOVEMENT_ACTION_PLAYER_RUN_RIGHT)
        return *dir = action - MOVEMENT_ACTION_PLAYER_RUN_DOWN + DIR_SOUTH, SPEED_FAST;
    if (action >= MOVEMENT_ACTION_JUMP_DOWN && action <= MOVEMENT_ACTION_JUMP_RIGHT)
        return *dir = action - MOVEMENT_ACTION_JUMP_DOWN + DIR_SOUTH, SPEED_NORMAL;
    if (action >= MOVEMENT_ACTION_WALK_NORMAL_DIAGONAL_UP_LEFT && action <= MOVEMENT_ACTION_WALK_SLOW_DIAGONAL_DOWN_RIGHT)
        return *dir = DIR_SOUTH, SPEED_NORMAL;
    if (action >= MOVEMENT_ACTION_ACRO_POP_WHEELIE_MOVE_DOWN && action <= MOVEMENT_ACTION_ACRO_END_WHEELIE_MOVE_RIGHT)
        return *dir = DIR_SOUTH, SPEED_FAST;
    return SPEED_NONE;
}

static u8 GetStepAction(u8 speed, u8 dir, bool8 catchUp)
{
    if (catchUp && speed < SPEED_FASTEST)
        speed++;
    switch (speed)
    {
    case SPEED_SLOW:
        return GetWalkSlowMovementAction(dir);
    case SPEED_FAST:
        return GetWalkFastMovementAction(dir);
    case SPEED_FASTEST:
        return GetWalkFastestMovementAction(dir);
    case SPEED_SLIDE:
        return GetSlideMovementAction(dir);
    default:
        return GetWalkNormalMovementAction(dir);
    }
}

static u8 DirectionTo(s16 dx, s16 dy)
{
    if (dx > 0)
        return DIR_EAST;
    if (dx < 0)
        return DIR_WEST;
    if (dy > 0)
        return DIR_SOUTH;
    return DIR_NORTH;
}

// Start the follower's next step if it is free. Returns FALSE when out of sync.
static bool8 TryTakeQueuedStep(struct ObjectEvent *follower)
{
    struct FollowerStep step;
    s16 dx, dy;
    u8 i, dir;

    if (sFollower.queueCount == 0)
        return TRUE;
    if (follower->heldMovementActive)
    {
        if (!follower->heldMovementFinished)
            return TRUE;
        ObjectEventClearHeldMovement(follower);
    }
    step = sFollower.queue[0];
    for (i = 1; i < sFollower.queueCount; i++)
        sFollower.queue[i - 1] = sFollower.queue[i];
    sFollower.queueCount--;

    dx = step.x - follower->currentCoords.x;
    dy = step.y - follower->currentCoords.y;
    if (dx == 0 && dy == 0)
    {
        // Coming out from the player's tile as the player steps away.
        if (follower->invisible)
        {
            SetObjectEventDirection(follower, step.dir);
            StartSpriteAnim(&gSprites[follower->spriteId], GetFaceDirectionAnimNum(step.dir));
            SetFollowerVisible(follower, TRUE);
        }
        return TRUE;
    }
    if ((dx != 0 && dy != 0) || dx > 2 || dx < -2 || dy > 2 || dy < -2)
        return FALSE;
    dir = DirectionTo(dx, dy);
    SetFollowerVisible(follower, TRUE);
    if (dx == 2 || dx == -2 || dy == 2 || dy == -2)
        ObjectEventSetHeldMovement(follower, GetJump2MovementAction(dir)); // the ledge the player hopped
    else
        ObjectEventSetHeldMovement(follower, GetStepAction(step.speed, dir, sFollower.queueCount != 0));
    return TRUE;
}

// Called whenever an object starts a held movement action.
void Follower_OnHeldMovementSet(struct ObjectEvent *objectEvent, u8 movementActionId)
{
    struct ObjectEvent *follower;
    u8 speed, dir;

    if (!objectEvent->isPlayer || sFollower.scriptHidden)
        return;
    speed = GetPlayerMoveSpeed(movementActionId, &dir);
    if (speed == SPEED_NONE)
        return;
    follower = FindFollower();
    if (follower == NULL || Crystal_IsFollowActive())
        return;
    if (sFollower.queueCount >= QUEUE_LEN)
    {
        WaitOnPlayer(follower);
        return;
    }
    sFollower.queue[sFollower.queueCount].x = objectEvent->currentCoords.x;
    sFollower.queue[sFollower.queueCount].y = objectEvent->currentCoords.y;
    sFollower.queue[sFollower.queueCount].speed = speed;
    sFollower.queue[sFollower.queueCount].dir = dir;
    sFollower.queueCount++;
    if (!TryTakeQueuedStep(follower))
        WaitOnPlayer(follower);
}

// applymovement: if the script walks anyone (not just turns them), hide the
// follower until the script ends so nobody walks through it.
void Follower_OnMovementScript(u8 localId, const u8 *movementScript)
{
    struct ObjectEvent *follower;
    u8 i, dir;

    if (localId == OBJ_EVENT_ID_FOLLOWER || movementScript == NULL)
        return;
    follower = FindFollower();
    if (follower == NULL)
        return;
    for (i = 0; i < 64 && movementScript[i] != MOVEMENT_ACTION_STEP_END; i++)
    {
        if (GetPlayerMoveSpeed(movementScript[i], &dir) != SPEED_NONE
         || (movementScript[i] >= MOVEMENT_ACTION_JUMP_SPECIAL_DOWN && movementScript[i] <= MOVEMENT_ACTION_JUMP_SPECIAL_RIGHT)
         || movementScript[i] == MOVEMENT_ACTION_FLY_UP || movementScript[i] == MOVEMENT_ACTION_FLY_DOWN)
        {
            sFollower.scriptHidden = TRUE;
            sFollower.queueCount = 0;
            ObjectEventClearHeldMovementIfActive(follower);
            SetFollowerVisible(follower, FALSE);
            return;
        }
    }
}

static bool8 IsNearPlayer(struct ObjectEvent *follower, struct ObjectEvent *player)
{
    s16 dx = follower->currentCoords.x - player->currentCoords.x;
    s16 dy = follower->currentCoords.y - player->currentCoords.y;

    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;
    return dx + dy <= 2 + sFollower.queueCount;
}

// Run once a frame in the overworld, before the frame's movements.
void Follower_Update(void)
{
    struct Pokemon *mon;
    struct ObjectEvent *follower, *player;
    struct Sprite *sprite;

    if (!CheckSaveBlockMagic())
        return;
    mon = GetMonToShow();
    follower = FindFollower();
    if (mon == NULL)
    {
        if (follower != NULL)
            RemoveFollower();
        return;
    }
    player = &gObjectEvents[gPlayerAvatar.objectEventId];
    if (follower == NULL)
    {
        SpawnFollower(mon, !ScriptContext2_IsEnabled() && !player->invisible);
        return;
    }

    // Keep it on the current map's books after walking across a map connection.
    follower->mapNum = gSaveBlock1Ptr->location.mapNum;
    follower->mapGroup = gSaveBlock1Ptr->location.mapGroup;

    if (GetGfxKey(mon) != sFollower.gfxKey || IsMonShiny(mon) != sFollower.shiny)
    {
        BuildGraphicsInfo(mon); // evolved, or another party Pokémon was chosen
        ObjectEventSetGraphicsId(follower, OBJ_EVENT_GFX_FOLLOWER);
        StartSpriteAnim(&gSprites[follower->spriteId], GetFaceDirectionAnimNum(follower->facingDirection));
    }

    if (sFollower.scriptHidden && !ScriptContext2_IsEnabled())
    {
        sFollower.scriptHidden = FALSE;
        WaitOnPlayer(follower);
    }
    if (sFollower.scriptHidden || Crystal_IsFollowActive() || player->invisible)
    {
        if (!follower->invisible || follower->currentCoords.x != player->currentCoords.x
         || follower->currentCoords.y != player->currentCoords.y)
        {
            if (!follower->heldMovementActive || follower->heldMovementFinished || player->invisible)
                WaitOnPlayer(follower);
        }
        return;
    }

    if (!TryTakeQueuedStep(follower) || (!follower->heldMovementActive && !IsNearPlayer(follower, player)))
    {
        WaitOnPlayer(follower);
        return;
    }

    // Idle: keep the Pokémon's two-frame idle animation playing, as in HGSS.
    sprite = &gSprites[follower->spriteId];
    if (!follower->frozen && !follower->invisible && sprite->animPaused
     && (!follower->heldMovementActive || follower->heldMovementFinished))
    {
        if (follower->heldMovementActive)
            ObjectEventClearHeldMovement(follower);
        StartSpriteAnim(sprite, GetFaceDirectionAnimNum(follower->facingDirection));
        sprite->animPaused = FALSE;
    }
}

// ---------------------------------------------------------------------------
// Talking to it

static const u8 sText_Happy[] = _("{STR_VAR_1} is very happy to be\nwith you!");
static const u8 sText_Enjoying[] = _("{STR_VAR_1} is enjoying the walk.");
static const u8 sText_Curious[] = _("{STR_VAR_1} is looking around\ncuriously.");
static const u8 sText_Wary[] = _("{STR_VAR_1} is keeping a little\ndistance…");
static const u8 sText_Tired[] = _("{STR_VAR_1} looks a little tired…");

// special Follower_Interact: VAR_0x8004 = species for the cry, gStringVar4 = message.
void Follower_Interact(void)
{
    struct Pokemon *mon = GetFollowerMon();
    const u8 *text;
    u16 hp, maxHp;
    u8 friendship;

    gSpecialVar_0x8004 = SPECIES_NONE;
    if (mon == NULL)
    {
        gStringVar4[0] = EOS;
        return;
    }
    gSpecialVar_0x8004 = GetMonData(mon, MON_DATA_SPECIES);
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGetEnd10(gStringVar1);
    hp = GetMonData(mon, MON_DATA_HP);
    maxHp = GetMonData(mon, MON_DATA_MAX_HP);
    friendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
    if (hp * 4 < maxHp || GetMonData(mon, MON_DATA_STATUS) != 0)
        text = sText_Tired;
    else if (friendship >= 200)
        text = sText_Happy;
    else if (friendship >= 120)
        text = sText_Enjoying;
    else if (friendship >= 50)
        text = sText_Curious;
    else
        text = sText_Wary;
    StringExpandPlaceholders(gStringVar4, text);
}

const u8 *Follower_GetFollowText(struct Pokemon *mon)
{
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGetEnd10(gStringVar1);
    StringExpandPlaceholders(gStringVar4, sText_NowFollowing);
    return gStringVar4;
}
