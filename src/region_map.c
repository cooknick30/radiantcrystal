#include "global.h"
#include "bug_catching_contest.h"
#include "main.h"
#include "text.h"
#include "menu.h"
#include "malloc.h"
#include "gpu_regs.h"
#include "palette.h"
#include "party_menu.h"
#include "trig.h"
#include "constants/maps.h"
#include "overworld.h"
#include "event_data.h"
#include "secret_base.h"
#include "string_util.h"
#include "international_string_util.h"
#include "sound.h"
#include "strings.h"
#include "text_window.h"
#include "constants/songs.h"
#include "m4a.h"
#include "field_effect.h"
#include "field_specials.h"
#include "fldeff.h"
#include "region_map.h"
#include "radio.h"
#include "constants/region_map_sections.h"
#include "heal_location.h"
#include "constants/field_specials.h"
#include "constants/heal_locations.h"
#include "constants/map_types.h"
#include "constants/rgb.h"
#include "constants/weather.h"

/*
 *  This file handles region maps generally, and the map used when selecting a fly destination.
 *  Specific features of other region map uses are handled elsewhere
 *
 *  For the region map in the pokenav, see pokenav_region_map.c
 *  For the region map in the pokedex, see pokdex_area_screen.c/pokedex_area_region_map.c
 *  For the region map that can be viewed on the wall of pokemon centers, see field_region_map.c
 *
 */

#define MAP_WIDTH 22
#define MAP_HEIGHT 15
#define MAPCURSOR_X_MIN 4
#define MAPCURSOR_Y_MIN 4

struct WindowCoords
{
    u16 x1;
    u16 y1;
    u16 x2;
    u16 y2;
};

#define FLYDESTICON_RED_OUTLINE 6

// Static type declarations

struct MultiNameFlyDest
{
    const u8 *const *name;
    u16 mapSecId;
    u16 flag;
};

// Static RAM declarations

static EWRAM_DATA struct RegionMap *gRegionMap = NULL;

static EWRAM_DATA struct {
    void (*callback)(void);
    u16 state;
    u16 mapSecId;
    struct RegionMap regionMap;
    u8 tileBuffer[0x1c0];
    u8 nameBuffer[0x26]; // never read
    bool8 choseFlyLocation;
} *sFlyMap = NULL;

static bool32 gUnknown_03001180;

// The Fly map can turn to the other region's map (SELECT) once a place there
// can be flown to. The screen is opened again on that region: these outlive it.
static EWRAM_DATA u8 sFlyMapRegion = 0;
static EWRAM_DATA bool8 sFlyMapSwitchingRegion = FALSE;

// Static ROM declarations

static u8 ProcessRegionMapInput_Full(void);
static u8 MoveRegionMapCursor_Full(void);
static u8 GetMapSecIdAt(s16 x, s16 y, u8 region, bool8 secondary);
static void RegionMap_SetBG2XAndBG2Y(s16 x, s16 y);
static void InitMapBasedOnPlayerLocation(void);
static void InitMapBasedOnPlayerLocation_(void);
static void RegionMap_InitializeStateBasedOnSSTidalLocation(void);
static u8 GetMapsecType(u16 mapSecId);
static u8 GetCrystalFlyRegion(void);
static u16 CorrectSpecialMapSecId_Internal(u16 mapSecId);
static u16 GetTerraOrMarineCaveMapSecId(void);
static void GetMarineCaveCoords(u16 *x, u16 *y);
static bool32 IsPlayerInAquaHideout(u8 mapSecId);
static void GetPositionOfCursorWithinMapSec(void);
static bool8 RegionMap_IsMapSecIdInNextRow(u16 y);
static void SpriteCB_CursorMapFull(struct Sprite *sprite);
static void HideRegionMapPlayerIcon(void);
static void UnhideRegionMapPlayerIcon(void);
static void SpriteCB_PlayerIcon(struct Sprite *sprite);
static void VBlankCB_FlyMap(void);
static void CB2_FlyMap(void);
static void SetFlyMapCallback(void callback(void));
static void ShowHelpBar(bool8 onButton);
static void LoadFlyDestIcons(void);
static void CreateFlyDestIcons(void);
static void TryCreateRedOutlineFlyDestIcons(void);
static void SpriteCB_FlyDestIcon(struct Sprite *sprite);
static void CB_FadeInFlyMap(void);
static void CB_HandleFlyMapInput(void);
static void CB_ExitFlyMap(void);
static void CB_SwitchFlyMapRegion(void);
static bool32 CanFlyMapSwitchRegion(void);
static void FreeFlyMap(void);
static void LoadPrimaryLayerMapSec(void);
static void LoadSecondaryLayerMapSec(void);
static void SetupShadowBoxes(u8 layerNum, const struct WindowCoords *coords);
static u8 GetMapSecStatusByLayer(u8 layer);
static void SetShadowBoxState(u8 offset, bool8 hide);
static const u32 *GetRegionMapTilemap(u8 region);

// .rodata
static const u16 sRegionMapCursorPal[] = INCBIN_U16("graphics/region_map/cursor.gbapal");
static const u32 sRegionMapCursorGfxLZ[] = INCBIN_U32("graphics/region_map/cursor.4bpp.lz");
static const u16 sRegionMapPal[] = INCBIN_U16("graphics/region_map/region_map.gbapal");
static const u32 sRegionMapTileset[] = INCBIN_U32("graphics/region_map/region_map.4bpp.lz");
static const u32 sRegionMapJohtoTilemap[] = INCBIN_U32("graphics/region_map/johto_map.bin.lz");
static const u32 sRegionMapKantoTilemap[] = INCBIN_U32("graphics/region_map/kanto_map.bin.lz");
static const u16 sRegionMapTownNames_Pal[] = INCBIN_U16("graphics/region_map/town_names.gbapal");
static const u16 sRegionMapPlayerIcon_GoldPal[] = INCBIN_U16("graphics/region_map/gold_icon.gbapal");
static const u32 sRegionMapPlayerIcon_GoldGfx[] = INCBIN_U32("graphics/region_map/gold_icon.4bpp");
static const u16 sRegionMapPlayerIcon_KrisPal[] = INCBIN_U16("graphics/region_map/kris_icon.gbapal");
static const u32 sRegionMapPlayerIcon_KrisGfx[] = INCBIN_U32("graphics/region_map/kris_icon.4bpp");
static const u32 sRegionMapDots_Gfx[] = INCBIN_U32("graphics/region_map/dots.4bpp");
static const u16 sRegionMapDots_Pal[] = INCBIN_U16("graphics/region_map/dots.gbapal");
static const u32 sRegionMapNames_Gfx[] = INCBIN_U32("graphics/region_map/region_names.4bpp");
static const u32 sRegionMapNamesCurve_Gfx[] = INCBIN_U32("graphics/region_map/region_names_curve.4bpp");

static const u8 sMapSectionLayout_JohtoPrimary[] = INCBIN_U8("graphics/region_map/mapsec_layout_johto_primary.bin");
static const u8 sMapSectionLayout_JohtoSecondary[] = INCBIN_U8("graphics/region_map/mapsec_layout_johto_secondary.bin");
static const u8 sMapSectionLayout_KantoPrimary[] = INCBIN_U8("graphics/region_map/mapsec_layout_kanto_primary.bin");
static const u8 sMapSectionLayout_KantoSecondary[] = INCBIN_U8("graphics/region_map/mapsec_layout_kanto_secondary.bin");

#include "data/region_map/region_map_entries.h"
#include "data/region_map/region_map_names_emerald.h"
#include "data/region_map/mapsec_flags.h"

static const u16 sRegionMap_SpecialPlaceLocations[][2] =
{
    {MAPSEC_NONE, MAPSEC_NONE}
};

static const u16 sMarineCaveMapSecIds[] =
{
    MAPSEC_MARINE_CAVE,
    MAPSEC_UNDERWATER_MARINE_CAVE,
    MAPSEC_UNDERWATER_MARINE_CAVE
};

static const u16 sTerraOrMarineCaveMapSecIds[ABNORMAL_WEATHER_LOCATIONS] =
{
    [ABNORMAL_WEATHER_ROUTE_114_NORTH - 1] = MAPSEC_ROUTE_42,
    [ABNORMAL_WEATHER_ROUTE_114_SOUTH - 1] = MAPSEC_ROUTE_42,
    [ABNORMAL_WEATHER_ROUTE_115_WEST  - 1] = MAPSEC_ROUTE_43,
    [ABNORMAL_WEATHER_ROUTE_115_EAST  - 1] = MAPSEC_ROUTE_43,
    [ABNORMAL_WEATHER_ROUTE_116_NORTH - 1] = MAPSEC_ROUTE_44,
    [ABNORMAL_WEATHER_ROUTE_116_SOUTH - 1] = MAPSEC_ROUTE_44,
    [ABNORMAL_WEATHER_ROUTE_118_EAST  - 1] = MAPSEC_ROUTE_46,
    [ABNORMAL_WEATHER_ROUTE_118_WEST  - 1] = MAPSEC_ROUTE_46,
    [ABNORMAL_WEATHER_ROUTE_105_NORTH - 1] = MAPSEC_ROUTE_33,
    [ABNORMAL_WEATHER_ROUTE_105_SOUTH - 1] = MAPSEC_ROUTE_33,
    [ABNORMAL_WEATHER_ROUTE_125_WEST  - 1] = MAPSEC_ROUTE_125,
    [ABNORMAL_WEATHER_ROUTE_125_EAST  - 1] = MAPSEC_ROUTE_125,
    [ABNORMAL_WEATHER_ROUTE_127_NORTH - 1] = MAPSEC_ROUTE_127,
    [ABNORMAL_WEATHER_ROUTE_127_SOUTH - 1] = MAPSEC_ROUTE_127,
    [ABNORMAL_WEATHER_ROUTE_129_WEST  - 1] = MAPSEC_ROUTE_129,
    [ABNORMAL_WEATHER_ROUTE_129_EAST  - 1] = MAPSEC_ROUTE_129
};

#define MARINE_CAVE_COORD(location)(ABNORMAL_WEATHER_##location - MARINE_CAVE_LOCATIONS_START)

static const struct UCoords16 sMarineCaveLocationCoords[MARINE_CAVE_LOCATIONS] =
{
    [MARINE_CAVE_COORD(ROUTE_105_NORTH)] = {0, 10},
    [MARINE_CAVE_COORD(ROUTE_105_SOUTH)] = {0, 12},
    [MARINE_CAVE_COORD(ROUTE_125_WEST)]  = {24, 3},
    [MARINE_CAVE_COORD(ROUTE_125_EAST)]  = {25, 4},
    [MARINE_CAVE_COORD(ROUTE_127_NORTH)] = {25, 6},
    [MARINE_CAVE_COORD(ROUTE_127_SOUTH)] = {25, 7},
    [MARINE_CAVE_COORD(ROUTE_129_WEST)]  = {24, 10},
    [MARINE_CAVE_COORD(ROUTE_129_EAST)]  = {24, 10}
};

static const u8 sMapSecAquaHideoutOld[] =
{
    MAPSEC_AQUA_HIDEOUT_OLD
};

static const struct OamData sRegionMapCursorOam =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 2
};

static const union AnimCmd sRegionMapCursorAnim1[] =
{
    ANIMCMD_FRAME(0, 20),
    ANIMCMD_FRAME(4, 20),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sRegionMapCursorAnimTable[] = {
    sRegionMapCursorAnim1
};

static const struct SpritePalette sRegionMapCursorSpritePalette =
{
    .data = sRegionMapCursorPal,
    .tag = 0
};

static const struct SpriteTemplate sRegionMapCursorSpriteTemplate =
{
    .tileTag = 0,
    .paletteTag = 0,
    .oam = &sRegionMapCursorOam,
    .anims = sRegionMapCursorAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_CursorMapFull
};

static const struct OamData sRegionMapPlayerIconOam =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 2
};

static const struct OamData sRegionMapDotsOam = {
    .priority = 2
};

static const union AnimCmd sRegionMapDotsAnim1[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

static const union AnimCmd sRegionMapDotsAnim2[] = {
    ANIMCMD_FRAME(1, 5),
    ANIMCMD_END
};

static const union AnimCmd *const sRegionMapDotsAnimTable[] = {
    sRegionMapDotsAnim1,
    sRegionMapDotsAnim2
};

static const struct OamData sRegionMapNameCurveOam = {
    .shape = ST_OAM_SQUARE, .size = 0, .priority = 2
};

static const struct SpriteTemplate sRegionMapNameCurveSpriteTemplate = {
    0,
    0,
    &sRegionMapNameCurveOam,
    gDummySpriteAnimTable,
    NULL,
    gDummySpriteAffineAnimTable,
    SpriteCallbackDummy
};

static const struct OamData sRegionMapNameOam = {
    .shape = ST_OAM_H_RECTANGLE, .size = 1, .priority = 2
};

static const union AnimCmd sRegionMapNameJohto[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

static const union AnimCmd sRegionMapNameKanto[] = {
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END
};

static const union AnimCmd sRegionMapNameSevii[] = {
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END
};

static const union AnimCmd *const sRegionMapNameAnimTable[] = {
    sRegionMapNameJohto,
    sRegionMapNameKanto,
    sRegionMapNameSevii
};

static const struct SpriteTemplate sRegionMapNameSpriteTemplate = {
    0,
    0,
    &sRegionMapNameOam,
    sRegionMapNameAnimTable,
    NULL,
    gDummySpriteAffineAnimTable,
    SpriteCallbackDummy
};

// Event islands that don't appear on map. (Southern Island does)
static const u8 sMapSecIdsOffMap[] =
{
    MAPSEC_BIRTH_ISLAND,
    MAPSEC_FARAWAY_ISLAND,
    MAPSEC_NAVEL_ROCK
};

const u16 gRegionMapFramePal[] = INCBIN_U16("graphics/region_map/map_frame.gbapal");

const u32 gRegionMapFrameGfxLZ[] = INCBIN_U32("graphics/region_map/map_frame.4bpp.lz");

const u32 gRegionMapFrameTilemapLZ[] = INCBIN_U32("graphics/region_map/map_frame.bin.lz");

static const u32 sFlyTargetIcons_Gfx[] = INCBIN_U32("graphics/region_map/fly_target_icon.4bpp.lz");

static const u8 sMapHealLocations[][3] = {
    {MAP_GROUP(NEW_BARK_TOWN), MAP_NUM(NEW_BARK_TOWN), HEAL_LOCATION_NEW_BARK_TOWN},
    {MAP_GROUP(CHERRYGROVE_CITY), MAP_NUM(CHERRYGROVE_CITY), HEAL_LOCATION_CHERRYGROVE_CITY},
    {MAP_GROUP(AZALEA_TOWN), MAP_NUM(AZALEA_TOWN), HEAL_LOCATION_AZALEA_TOWN},
    {MAP_GROUP(LAVARIDGE_TOWN), MAP_NUM(LAVARIDGE_TOWN), HEAL_LOCATION_LAVARIDGE_TOWN},
    {MAP_GROUP(FALLARBOR_TOWN), MAP_NUM(FALLARBOR_TOWN), HEAL_LOCATION_FALLARBOR_TOWN},
    {MAP_GROUP(VERDANTURF_TOWN), MAP_NUM(VERDANTURF_TOWN), HEAL_LOCATION_VERDANTURF_TOWN},
    {MAP_GROUP(PACIFIDLOG_TOWN), MAP_NUM(PACIFIDLOG_TOWN), HEAL_LOCATION_PACIFIDLOG_TOWN},
    {MAP_GROUP(VIOLET_CITY), MAP_NUM(VIOLET_CITY), HEAL_LOCATION_VIOLET_CITY},
    {MAP_GROUP(SLATEPORT_CITY), MAP_NUM(SLATEPORT_CITY), HEAL_LOCATION_ROUTE32},
    {MAP_GROUP(MAUVILLE_CITY), MAP_NUM(MAUVILLE_CITY), HEAL_LOCATION_MAUVILLE_CITY},
    {MAP_GROUP(GOLDENROD_CITY), MAP_NUM(GOLDENROD_CITY), HEAL_LOCATION_GOLDENROD_CITY},
    {MAP_GROUP(FORTREE_CITY), MAP_NUM(FORTREE_CITY), HEAL_LOCATION_FORTREE_CITY},
    {MAP_GROUP(LILYCOVE_CITY), MAP_NUM(LILYCOVE_CITY), HEAL_LOCATION_LILYCOVE_CITY},
    {MAP_GROUP(MOSSDEEP_CITY), MAP_NUM(MOSSDEEP_CITY), HEAL_LOCATION_MOSSDEEP_CITY},
    {MAP_GROUP(SOOTOPOLIS_CITY), MAP_NUM(SOOTOPOLIS_CITY), HEAL_LOCATION_SOOTOPOLIS_CITY},
    {MAP_GROUP(EVER_GRANDE_CITY), MAP_NUM(EVER_GRANDE_CITY), HEAL_LOCATION_EVER_GRANDE_CITY},
    {MAP_GROUP(ROUTE29), MAP_NUM(ROUTE29), 0},
    {MAP_GROUP(ROUTE30), MAP_NUM(ROUTE30), 0},
    {MAP_GROUP(ROUTE31), MAP_NUM(ROUTE31), 0},
    {MAP_GROUP(ROUTE32), MAP_NUM(ROUTE32), 0},
    {MAP_GROUP(ROUTE33), MAP_NUM(ROUTE33), 0},
    {MAP_GROUP(ROUTE34), MAP_NUM(ROUTE34), 0},
    {MAP_GROUP(ROUTE35), MAP_NUM(ROUTE35), 0},
    {MAP_GROUP(ROUTE36), MAP_NUM(ROUTE36), 0},
    {MAP_GROUP(ROUTE109), MAP_NUM(ROUTE109), 0},
    {MAP_GROUP(ROUTE110), MAP_NUM(ROUTE110), 0},
    {MAP_GROUP(ROUTE111), MAP_NUM(ROUTE111), 0},
    {MAP_GROUP(ROUTE112), MAP_NUM(ROUTE112), 0},
    {MAP_GROUP(ROUTE113), MAP_NUM(ROUTE113), 0},
    {MAP_GROUP(ROUTE114), MAP_NUM(ROUTE114), 0},
    {MAP_GROUP(ROUTE115), MAP_NUM(ROUTE115), 0},
    {MAP_GROUP(ROUTE116), MAP_NUM(ROUTE116), 0},
    {MAP_GROUP(ROUTE45), MAP_NUM(ROUTE45), 0},
    {MAP_GROUP(ROUTE46), MAP_NUM(ROUTE46), 0},
    {MAP_GROUP(ROUTE119), MAP_NUM(ROUTE119), 0},
    {MAP_GROUP(ROUTE120), MAP_NUM(ROUTE120), 0},
    {MAP_GROUP(ROUTE121), MAP_NUM(ROUTE121), 0},
    {MAP_GROUP(ROUTE32), MAP_NUM(ROUTE32), HEAL_LOCATION_ROUTE32},
    {MAP_GROUP(ROUTE123), MAP_NUM(ROUTE123), 0},
    {MAP_GROUP(ROUTE124), MAP_NUM(ROUTE124), 0},
    {MAP_GROUP(ROUTE125), MAP_NUM(ROUTE125), 0},
    {MAP_GROUP(ROUTE126), MAP_NUM(ROUTE126), 0},
    {MAP_GROUP(ROUTE127), MAP_NUM(ROUTE127), 0},
    {MAP_GROUP(ROUTE128), MAP_NUM(ROUTE128), 0},
    {MAP_GROUP(ROUTE129), MAP_NUM(ROUTE129), 0},
    {MAP_GROUP(ROUTE130), MAP_NUM(ROUTE130), 0},
    {MAP_GROUP(ROUTE131), MAP_NUM(ROUTE131), 0},
    {MAP_GROUP(ROUTE132), MAP_NUM(ROUTE132), 0},
    {MAP_GROUP(ROUTE133), MAP_NUM(ROUTE133), 0},
    {MAP_GROUP(ROUTE134), MAP_NUM(ROUTE134), 0}
};

static const u8 *const sEverGrandeCityNames[] =
{
    gText_PokemonLeague,
    gText_PokemonCenter
};

static const struct MultiNameFlyDest sMultiNameFlyDestinations[] =
{
    {
        .name = sEverGrandeCityNames,
        .mapSecId = MAPSEC_EVER_GRANDE_CITY,
        .flag = FLAG_LANDMARK_POKEMON_LEAGUE
    }
};

static const struct BgTemplate sFlyMapBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2
    },
    {
        .bg = 3,
        .charBaseIndex = 3,
        .mapBaseIndex = 28,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3
    }
};

static const struct WindowTemplate sFlyMapWindowTemplates[] =
{
    {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 2,
        .paletteNum = 14,
        .baseBlock = 0x3D
    },
    DUMMY_WIN_TEMPLATE
};

static const u16 sRedOutlineFlyDestinations[][2] =
{
    {
        FLAG_LANDMARK_BATTLE_FRONTIER,
        MAPSEC_BATTLE_FRONTIER
    },
    {
        -1,
        MAPSEC_NONE
    }
};

static const struct OamData sFlyDestIcon_OamData =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 2
};

static const union AnimCmd sFlyDestIcon_Anim[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_FRAME(4, 60),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sFlyDestIcon_Anims[] =
{
    sFlyDestIcon_Anim,
};

static const struct SpriteTemplate sFlyDestIconSpriteTemplate =
{
    .tileTag = 5,
    .paletteTag = 5,
    .oam = &sFlyDestIcon_OamData,
    .anims = sFlyDestIcon_Anims,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const u8 whiteTextColor[] = {
	0x00, 0x01, 0x02
};

static const struct WindowCoords blankWindowCoords = {
    .x1 = 0,
    .y1 = 0,
    .x2 = 0,
    .y2 = 0,
};

static const struct WindowCoords windowCoords[] = {
    {
        .x1 = 24,
        .y1 = 16,
        .x2 = 144,
        .y2 = 32,
    },
    {
        .x1 = 24,
        .y1 = 32,
        .x2 = 144,
        .y2 = 48,
    },
};

static const bool8 sRegionMapPermissions[3][4] = {
    {FALSE, TRUE , TRUE , FALSE},
    {TRUE,  FALSE, FALSE, FALSE},
    {TRUE,  FALSE, FALSE, TRUE }
};

// .text

void InitRegionMap(struct RegionMap *regionMap, u8 mode, s8 xOffset)
{
    InitRegionMapData(regionMap, NULL, mode, xOffset);
    while (LoadRegionMapGfx(gRegionMap->bgManaged));
    while (LoadRegionMapGfx_Pt2());
}

void InitRegionMapData(struct RegionMap *regionMap, const struct BgTemplate *template, u8 mapMode, s8 xOffset)
{
    u8 i;
    
    gRegionMap = regionMap;
    gRegionMap->initStep = 0;
    gRegionMap->xOffset = xOffset;
    gRegionMap->mapMode = mapMode;
    gRegionMap->currentRegion = mapMode == MAPMODE_FLY ? sFlyMapRegion : GetCurrentRegion();
    gRegionMap->inputCallback = ProcessRegionMapInput_Full;

    for (i = 0; i < 4; i++)
    {
        gRegionMap->permissions[i] = sRegionMapPermissions[gRegionMap->mapMode][i];
    }

    //TODO: Make conditional on visiting Kanto once
    gRegionMap->permissions[MAPPERM_SWITCH] = FALSE;
    
    for (i = 0; i < sizeof(gRegionMap->spriteIds); i++)
    {
        gRegionMap->spriteIds[i] = 0xFF;
    }

    if (template != NULL)
    {
        gRegionMap->bgNum = template->bg;
        gRegionMap->charBaseIdx = template->charBaseIndex;
        gRegionMap->mapBaseIdx = template->mapBaseIndex;
        gRegionMap->bgManaged = TRUE;
    }
    else
    {
        gRegionMap->bgNum = 2;
        gRegionMap->charBaseIdx = 2;
        gRegionMap->mapBaseIdx = 29;
        gRegionMap->bgManaged = FALSE;
    }
}

void ShowRegionMapForPokedexAreaScreen(struct RegionMap *regionMap)
{
    gRegionMap = regionMap;
    // InitMapBasedOnPlayerLocation looks the player's place up on this
    // region's map: unset, a player in Kanto was put at Johto's corner.
    gRegionMap->currentRegion = GetCurrentRegion();
    InitMapBasedOnPlayerLocation();
    gRegionMap->playerIconSpritePosX = gRegionMap->cursorPosX;
    gRegionMap->playerIconSpritePosY = gRegionMap->cursorPosY;
}

bool8 LoadRegionMapGfx(bool8 shouldBuffer)
{
    const u8 *regionTilemap;
    u8 i;
    u16 *ptr;

    switch (gRegionMap->initStep)
    {
        case 0:
            if (shouldBuffer)
            {
                DecompressAndCopyTileDataToVram(gRegionMap->bgNum, sRegionMapTileset, 0, 0, 0);
            }
            else
            {
                LZ77UnCompVram(sRegionMapTileset, (u16 *)BG_CHAR_ADDR(gRegionMap->charBaseIdx));
            }
            break;
        case 1:
            /*regionTilemap = GetRegionMapTilemap(gRegionMap->currentRegion);
            if (gRegionMap->bgManaged)
            {
                if (!FreeTempTileDataBuffersIfPossible())
                {
                    DecompressAndCopyTileDataToVram(gRegionMap->bgNum, regionTilemap, 0, 0, 1);
                }
            }
            else
            {
                LZ77UnCompVram(regionTilemap, (u16 *)BG_SCREEN_ADDR(28));
            }*/
            {
                u32 size;
                u8 x, y;
                u16 *ptr = malloc_and_decompress(GetRegionMapTilemap(gRegionMap->currentRegion), &size);
                
                if (gRegionMap->permissions[MAPPERM_SWITCH])
                {
                    ptr[25 + 17 * 32] = 0x90F4;
                }
                else if (!gRegionMap->permissions[MAPPERM_CLOSE])
                {
                    for (y = 16; y < 19; y++)
                    {
                        for (x = 24; x < 27; x++)
                        {
                            ptr[x + y * 32] = 0x9096;
                        }
                    }
                }

                if (shouldBuffer)
                {
                    if (!FreeTempTileDataBuffersIfPossible())
                    {
                        copy_decompressed_tile_data_to_vram(gRegionMap->bgNum, ptr, size, gRegionMap->xOffset, 1);
                    }
                }
                else
                {
                    CpuFastCopy(ptr, (u16 *)BG_SCREEN_ADDR(gRegionMap->mapBaseIdx) + gRegionMap->xOffset, size);
                }

                FREE_AND_SET_NULL(ptr);
            }
            break;
        case 2:
            if (!FreeTempTileDataBuffersIfPossible())
            {
                LoadPalette(sRegionMapPal, 0x70, sizeof(sRegionMapPal));
                LoadPalette(sRegionMapTownNames_Pal, 0xE0, sizeof(sRegionMapTownNames_Pal));
            }
            gRegionMap->initStep++;
        default:
            return FALSE;
    }
    gRegionMap->initStep++;
    return TRUE;
}

bool8 LoadRegionMapGfx_Pt2(void)
{
    const struct WindowTemplate layerTemplates[] = {
        {0, 3, 2, 15, 2, 14, 1},
        {0, 3, 4, 15, 2, 14, 31}
    };

    struct WindowTemplate window;

    switch (gRegionMap->initStep)
    {
        case 3:
            SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_EFFECT_NONE);
            SetGpuReg(REG_OFFSET_BLDY, 6);
            SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG0 |
                                        WININ_WIN0_BG1 |
                                        WININ_WIN0_BG2 |
                                        WININ_WIN0_BG3 |
                                        WININ_WIN0_OBJ |
                                        WININ_WIN0_CLR |
                                        WININ_WIN1_BG0 |
                                        WININ_WIN1_BG1 |
                                        WININ_WIN1_BG2 |
                                        WININ_WIN1_BG3 |
                                        WININ_WIN1_OBJ |
                                        WININ_WIN1_CLR);
            SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 |
                                         WINOUT_WIN01_BG1 |
                                         WINOUT_WIN01_BG2 |
                                         WINOUT_WIN01_BG3 |
                                         WINOUT_WIN01_OBJ);
            SetupShadowBoxes(0, &windowCoords[0]);
            SetupShadowBoxes(1, &windowCoords[1]);

            window = layerTemplates[0];
            window.tilemapLeft += gRegionMap->xOffset;
            gRegionMap->primaryWindowId = AddWindow(&window);

            window = layerTemplates[1];
            window.tilemapLeft += gRegionMap->xOffset;
            gRegionMap->secondaryWindowId = AddWindow(&window);
        case 4:
            LZ77UnCompWram(sRegionMapCursorGfxLZ, gRegionMap->cursorImage);
            break;
        case 5:
            InitMapBasedOnPlayerLocation();
            SetShadowBoxState(0, FALSE);

            if (gRegionMap->secondaryMapSecId != MAPSEC_NONE)
                SetShadowBoxState(1, FALSE);
            
            gRegionMap->playerIconSpritePosX = gRegionMap->cursorPosX;
            gRegionMap->playerIconSpritePosY = gRegionMap->cursorPosY;
            gRegionMap->primaryMapSecId = CorrectSpecialMapSecId_Internal(gRegionMap->primaryMapSecId);
            gRegionMap->primaryMapSecStatus = GetMapsecType(gRegionMap->primaryMapSecId);
            gRegionMap->secondaryMapSecId = CorrectSpecialMapSecId_Internal(gRegionMap->secondaryMapSecId);
            gRegionMap->secondaryMapSecStatus = GetMapsecType(gRegionMap->secondaryMapSecId);

            ScheduleBgCopyTilemapToVram(0);
            break;
        case 6:
            GetPositionOfCursorWithinMapSec();
            SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG2 | BLDCNT_TGT1_OBJ | BLDCNT_EFFECT_DARKEN);

            LoadPrimaryLayerMapSec();
            LoadSecondaryLayerMapSec();

            gRegionMap->cursorMovementFrameCounter = 0;
            gRegionMap->blinkPlayerIcon = FALSE;
            gRegionMap->initStep++;
        default:
            return FALSE;
    }
    gRegionMap->initStep++;
    return TRUE;
}

static const u32 *GetRegionMapTilemap(u8 region)
{
    const u32 *const tilemaps[] = {
        sRegionMapJohtoTilemap,
        sRegionMapKantoTilemap,
        sRegionMapJohtoTilemap,
        sRegionMapJohtoTilemap,
        sRegionMapJohtoTilemap,
    };

    return tilemaps[region];
}

void sub_8123030(u16 color, u32 coeff)
{
    BlendPalettes(0x380, coeff, color);
    CpuCopy16(gPlttBufferFaded + 0x70, gPlttBufferUnfaded + 0x70, 0x60);
}

void FreeRegionMapResources(void)
{
    u8 i;

    if (gRegionMap->spriteIds[0] != 0xFF)
    {
        DestroySprite(&gSprites[gRegionMap->spriteIds[0]]);
        FreeSpriteTilesByTag(gRegionMap->cursorTileTag);
        FreeSpritePaletteByTag(gRegionMap->cursorPaletteTag);
    }
    if (gRegionMap->spriteIds[1] != 0xFF)
    {
        DestroySprite(&gSprites[gRegionMap->spriteIds[1]]);
        FreeSpriteTilesByTag(gRegionMap->playerIconTileTag);
        FreeSpritePaletteByTag(gRegionMap->playerIconPaletteTag);
    }
    if (gRegionMap->spriteIds[2] != 0xFF)
    {
        DestroySprite(&gSprites[gRegionMap->spriteIds[2]]);
        FreeSpriteTilesByTag(gRegionMap->regionNameCurveTileTag);
    }
    if (gRegionMap->spriteIds[3] != 0xFF)
    {
        DestroySprite(&gSprites[gRegionMap->spriteIds[3]]);
        FreeSpriteTilesByTag(gRegionMap->regionNameMainTileTag);
    }

    for (i = 4; i < sizeof(gRegionMap->spriteIds); i++)
    {
        if (gRegionMap->spriteIds[i] != 0xFF)
        {
            DestroySprite(&gSprites[gRegionMap->spriteIds[i]]);
        }
    }
    
    FreeSpriteTilesByTag(gRegionMap->dotsTileTag);
    FreeSpritePaletteByTag(gRegionMap->miscSpritesPaletteTag);
    
    FillWindowPixelBuffer(gRegionMap->primaryWindowId, 0);
    ClearWindowTilemap(gRegionMap->primaryWindowId);
    CopyWindowToVram(gRegionMap->primaryWindowId, 2);
    RemoveWindow(gRegionMap->primaryWindowId);

    FillWindowPixelBuffer(gRegionMap->secondaryWindowId, 0);
    ClearWindowTilemap(gRegionMap->secondaryWindowId);
    CopyWindowToVram(gRegionMap->secondaryWindowId, 2);
    RemoveWindow(gRegionMap->secondaryWindowId);

    ScheduleBgCopyTilemapToVram(0);

    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_WIN1_ON);

    // The Fly map and the wall map keep the struct inside their own block:
    // freeing it here handed the allocator a pointer into the middle of one.
    if (gRegionMap->mapMode == MAPMODE_POKEGEAR)
    {
        FREE_AND_SET_NULL(gRegionMap);
    }
    else
    {
        gRegionMap = NULL;
    }
}

u8 DoRegionMapInputCallback(void)
{
    return gRegionMap->inputCallback();
}

static u8 ProcessRegionMapInput_Full(void)
{
    u8 input;

    input = MAP_INPUT_NONE;
    gRegionMap->cursorDeltaX = 0;
    gRegionMap->cursorDeltaY = 0;

    if (JOY_HELD(DPAD_UP) && gRegionMap->cursorPosY > 0)
    {
        gRegionMap->cursorDeltaY = -1;
        input = MAP_INPUT_MOVE_START;
    }

    if (JOY_HELD(DPAD_DOWN) && gRegionMap->cursorPosY < MAP_HEIGHT - 1)
    {
        gRegionMap->cursorDeltaY = +1;
        input = MAP_INPUT_MOVE_START;
    }

    if (JOY_HELD(DPAD_LEFT) && gRegionMap->cursorPosX > 0)
    {
        gRegionMap->cursorDeltaX = -1;
        input = MAP_INPUT_MOVE_START;
    }

    if (JOY_HELD(DPAD_RIGHT) && gRegionMap->cursorPosX < MAP_WIDTH - 1)
    {
        gRegionMap->cursorDeltaX = +1;
        input = MAP_INPUT_MOVE_START;
    }

    if (JOY_NEW(A_BUTTON))
    {
        input = MAP_INPUT_A_BUTTON;
        if (gRegionMap->cursorPosX == CORNER_BUTTON_X && gRegionMap->cursorPosY == CORNER_BUTTON_Y)
        {
            if (gRegionMap->permissions[MAPPERM_CLOSE])
            {
                PlaySE(SE_M_HYPER_BEAM2);
                input = MAP_INPUT_CANCEL;
            }
            else if (gRegionMap->permissions[MAPPERM_SWITCH])
            {
                PlaySE(SE_M_HYPER_BEAM2);
                input = MAP_INPUT_SWITCH;
            }
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        input = MAP_INPUT_CANCEL;
    }

    if (input == MAP_INPUT_MOVE_START)
    {
        gRegionMap->cursorMovementFrameCounter = 4;
        gRegionMap->inputCallback = MoveRegionMapCursor_Full;
    }
    return input;
}

static void LoadMapLayersFromPosition(u16 x, u16 y)
{
    u8 mapSecId = GetMapSecIdAt(x, y, gRegionMap->currentRegion, FALSE);

    gRegionMap->enteredSecondary = FALSE;
    gRegionMap->primaryMapSecStatus = GetMapsecType(mapSecId);

    if (mapSecId != gRegionMap->primaryMapSecId)
    {
        gRegionMap->primaryMapSecId = mapSecId;
        LoadPrimaryLayerMapSec();
    }

    mapSecId = GetMapSecIdAt(x, y, gRegionMap->currentRegion, TRUE);
    gRegionMap->secondaryMapSecStatus = GetMapsecType(mapSecId);
    if (mapSecId != gRegionMap->secondaryMapSecId)
    {
        gRegionMap->secondaryMapSecId = mapSecId;
        gRegionMap->enteredSecondary = TRUE;
        LoadSecondaryLayerMapSec();
    }

    ScheduleBgCopyTilemapToVram(0);
    SetupShadowBoxes(1, &windowCoords[1]);
}

static u8 MoveRegionMapCursor_Full(void)
{
    u8 inputEvent;

    if (gRegionMap->cursorMovementFrameCounter != 0)
        return MAP_INPUT_MOVE_CONT;

    if (gRegionMap->cursorDeltaX > 0)
    {
        gRegionMap->cursorPosX++;
    }
    if (gRegionMap->cursorDeltaX < 0)
    {
        gRegionMap->cursorPosX--;
    }
    if (gRegionMap->cursorDeltaY > 0)
    {
        gRegionMap->cursorPosY++;
    }
    if (gRegionMap->cursorDeltaY < 0)
    {
        gRegionMap->cursorPosY--;
    }

    LoadMapLayersFromPosition(gRegionMap->cursorPosX, gRegionMap->cursorPosY);
    
    if (gRegionMap->primaryMapSecStatus != MAPSECTYPE_NONE)
    {
        GetPositionOfCursorWithinMapSec();
    }

    gRegionMap->inputCallback = ProcessRegionMapInput_Full;
    return MAP_INPUT_MOVE_END;
}

static void LoadPrimaryLayerMapSec(void)
{
    ClearWindowTilemap(gRegionMap->primaryWindowId);
	FillWindowPixelBuffer(gRegionMap->primaryWindowId, 0);

	if (gRegionMap->primaryMapSecId != MAPSEC_NONE)
    {
		GetMapName(gRegionMap->primaryMapSecName, gRegionMap->primaryMapSecId, 0);
		AddTextPrinterParameterized3(gRegionMap->primaryWindowId, 2, 2, 2, whiteTextColor, 0, gRegionMap->primaryMapSecName);
		PutWindowTilemap(gRegionMap->primaryWindowId);
		CopyWindowToVram(gRegionMap->primaryWindowId, 3);
		SetupShadowBoxes(0, &windowCoords[0]);
    }
	else
    {
		SetupShadowBoxes(0, &blankWindowCoords);
	}
}

static void LoadSecondaryLayerMapSec(void)
{
    static const u8 mapNamePalDataPointerTable[][3] = {
        {0x00, 0x07, 0x02}, // green (visited)
        {0x00, 0x0A, 0x02}  // red (not yet visited)
    };

    SetShadowBoxState(1, TRUE);
    ClearWindowTilemap(gRegionMap->secondaryWindowId);

	if (gRegionMap->secondaryMapSecId != MAPSEC_NONE)
    {
        SetShadowBoxState(1, FALSE);
	    FillWindowPixelBuffer(gRegionMap->secondaryWindowId, 0);
		GetMapName(gRegionMap->secondaryMapSecName, gRegionMap->secondaryMapSecId, 0);
		AddTextPrinterParameterized3(gRegionMap->secondaryWindowId, 2, 12, 2, mapNamePalDataPointerTable[GetMapSecStatusByLayer(1) - 2], 0, gRegionMap->secondaryMapSecName);
		PutWindowTilemap(gRegionMap->secondaryWindowId);
		CopyWindowToVram(gRegionMap->secondaryWindowId, 3);
	}
}

static void SetupShadowBoxes(u8 layerNum, const struct WindowCoords *coords)
{
    static const u8 windowIORegs[2][2] = {
        { REG_OFFSET_WIN0V, REG_OFFSET_WIN0H },
        { REG_OFFSET_WIN1V, REG_OFFSET_WIN1H }
    };

	SetGpuReg(windowIORegs[layerNum][0], WIN_RANGE(coords->y1, coords->y2));
	SetGpuReg(windowIORegs[layerNum][1], WIN_RANGE(coords->x1 + gRegionMap->xOffset * 8, coords->x2 + gRegionMap->xOffset * 8));
}

static void SetShadowBoxState(u8 offset, bool8 hide)
{
    static const u16 windowBits[2] = {
        0x2000, 0x4000
    };

	if (!hide)
    {
		SetGpuRegBits(REG_OFFSET_DISPCNT, windowBits[offset]);
	}
	else
    {
		ClearGpuRegBits(REG_OFFSET_DISPCNT, windowBits[offset]);
	}
}

static u8 GetMapSecStatusByLayer(u8 layer)
{
	if (layer == 1)
        return gRegionMap->secondaryMapSecStatus;
	else
        return gRegionMap->primaryMapSecStatus;
}

void SetRegionMapDataForZoom(void)
{

}

bool8 UpdateRegionMapZoom(void)
{
    return FALSE;
}

void UpdateRegionMapVideoRegs(void)
{

}

void PokedexAreaScreen_UpdateRegionMapVariablesAndVideoRegs(s16 x, s16 y)
{

}

static u8 GetMapSecIdAt(s16 x, s16 y, u8 region, bool8 secondary)
{
    static const u8 *const layouts[][2] = {
        {sMapSectionLayout_JohtoPrimary, sMapSectionLayout_JohtoSecondary},
        {sMapSectionLayout_KantoPrimary, sMapSectionLayout_KantoSecondary},
        {sMapSectionLayout_JohtoPrimary, sMapSectionLayout_JohtoSecondary},
        {sMapSectionLayout_JohtoPrimary, sMapSectionLayout_JohtoSecondary},
        {sMapSectionLayout_JohtoPrimary, sMapSectionLayout_JohtoSecondary}
    };

    if (y < 0 || y >= MAP_HEIGHT || x < 0 || x >= MAP_WIDTH)
    {
        return MAPSEC_NONE;
    }
    return layouts[gRegionMap->currentRegion][secondary][x + y * MAP_WIDTH];
}

static void InitMapBasedOnPlayerLocation(void)
{
    // map group, map num, x, y
    static const u8 cursorPosOverrides[][4] = {
        {MAP_GROUP(ROUTE29_GATEHOUSE), MAP_NUM(ROUTE29_GATEHOUSE), 18, 10},
        {MAP_GROUP(ROUTE31_GATEHOUSE), MAP_NUM(ROUTE31_GATEHOUSE), 12, 5},
        {MAP_GROUP(ROUTE32_GATEHOUSE), MAP_NUM(ROUTE32_GATEHOUSE), 11, 6},
        {MAP_GROUP(ROUTE34_ILEX_EAST_GATEHOUSE), MAP_NUM(ROUTE34_ILEX_EAST_GATEHOUSE), 8, 13},
        {MAP_GROUP(ROUTE34_ILEX_NORTH_GATEHOUSE), MAP_NUM(ROUTE34_ILEX_NORTH_GATEHOUSE), 7, 12},
        {MAP_GROUP(ROUTE35_GOLDENROD_GATEHOUSE), MAP_NUM(ROUTE35_GOLDENROD_GATEHOUSE), 7, 8},
        {MAP_GROUP(ROUTE35_NATIONAL_PARK_GATEHOUSE), MAP_NUM(ROUTE35_NATIONAL_PARK_GATEHOUSE), 7, 6},
        {MAP_GROUP(ROUTE36_RUINS_OF_ALPH_GATEHOUSE), MAP_NUM(ROUTE36_RUINS_OF_ALPH_GATEHOUSE), 10, 5},
        {MAP_GROUP(ROUTE36_NATIONAL_PARK_GATEHOUSE), MAP_NUM(ROUTE36_NATIONAL_PARK_GATEHOUSE), 8, 5},
        // The Fast Ship is on Johto's map wherever it was boarded (Crystal's
        // RegionCheck): shown at Olivine's harbour.
        {MAP_GROUP(FAST_SHIP_1F), MAP_NUM(FAST_SHIP_1F), 4, 6},
        {MAP_GROUP(FAST_SHIP_B1F), MAP_NUM(FAST_SHIP_B1F), 4, 6},
        {MAP_GROUP(FAST_SHIP_CABINS_NNW_NNE_NE), MAP_NUM(FAST_SHIP_CABINS_NNW_NNE_NE), 4, 6},
        {MAP_GROUP(FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN), MAP_NUM(FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN), 4, 6},
        {MAP_GROUP(FAST_SHIP_CABINS_SW_SSW_NW), MAP_NUM(FAST_SHIP_CABINS_SW_SSW_NW), 4, 6},
        // The Battle Tower has no section of its own: shown on Route 40,
        // where Crystal's map has it.
        {MAP_GROUP(BATTLE_TOWER_OUTSIDE), MAP_NUM(BATTLE_TOWER_OUTSIDE), 3, 6},
        {MAP_GROUP(BATTLE_TOWER_1F), MAP_NUM(BATTLE_TOWER_1F), 3, 6},
        {MAP_GROUP(BATTLE_TOWER_BATTLE_ROOM), MAP_NUM(BATTLE_TOWER_BATTLE_ROOM), 3, 6},
        {MAP_GROUP(BATTLE_TOWER_ELEVATOR), MAP_NUM(BATTLE_TOWER_ELEVATOR), 3, 6},
        {MAP_GROUP(BATTLE_TOWER_HALLWAY), MAP_NUM(BATTLE_TOWER_HALLWAY), 3, 6},
        {MAP_GROUP(ROUTE_40_BATTLE_TOWER_GATE), MAP_NUM(ROUTE_40_BATTLE_TOWER_GATE), 3, 6},
        {MAP_GROUP(UNDEFINED), MAP_NUM(UNDEFINED), 0, 0},
    };

    int i;
    bool8 sectionFound = FALSE;

    // The Fly map turned to the region the player is not in: start on New
    // Bark Town, or on Kanto's first place that can be flown to.
    if (gRegionMap->mapMode == MAPMODE_FLY && gRegionMap->currentRegion != GetCrystalFlyRegion())
    {
        s16 x, y;
        bool8 found = FALSE;

        gRegionMap->cursorPosX = gRegionMapEntries[MAPSEC_NEW_BARK_TOWN].x;
        gRegionMap->cursorPosY = gRegionMapEntries[MAPSEC_NEW_BARK_TOWN].y;
        if (gRegionMap->currentRegion == REGION_KANTO)
        {
            for (i = 0; i < 2 && !found; i++)
            {
                for (y = 0; y < MAP_HEIGHT && !found; y++)
                {
                    for (x = 0; x < MAP_WIDTH && !found; x++)
                    {
                        u16 mapSecId = GetMapSecIdAt(x, y, REGION_KANTO, FALSE);

                        // Vermilion City (the harbour) if it was visited, else any
                        if (GetMapsecType(mapSecId) == MAPSECTYPE_VISITED && (i == 1 || mapSecId == MAPSEC_VERMILION_CITY))
                        {
                            gRegionMap->cursorPosX = x;
                            gRegionMap->cursorPosY = y;
                            found = TRUE;
                        }
                    }
                }
            }
        }
        gRegionMap->primaryMapSecId = GetMapSecIdAt(gRegionMap->cursorPosX, gRegionMap->cursorPosY, gRegionMap->currentRegion, FALSE);
        gRegionMap->secondaryMapSecId = GetMapSecIdAt(gRegionMap->cursorPosX, gRegionMap->cursorPosY, gRegionMap->currentRegion, TRUE);
        return;
    }

    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(SS_TIDAL_CORRIDOR)
        && (gSaveBlock1Ptr->location.mapNum == MAP_NUM(SS_TIDAL_CORRIDOR)
            || gSaveBlock1Ptr->location.mapNum == MAP_NUM(SS_TIDAL_LOWER_DECK)
            || gSaveBlock1Ptr->location.mapNum == MAP_NUM(SS_TIDAL_ROOMS)))
    {
        RegionMap_InitializeStateBasedOnSSTidalLocation();
    }
    else
    {
        for (i = 0; cursorPosOverrides[i][0] != MAP_GROUP(UNDEFINED); i++)
        {
            if (gSaveBlock1Ptr->location.mapGroup == cursorPosOverrides[i][0] &&
                gSaveBlock1Ptr->location.mapNum == cursorPosOverrides[i][1])
            {
                gRegionMap->cursorPosX = cursorPosOverrides[i][2];
                gRegionMap->cursorPosY = cursorPosOverrides[i][3];
                break;
            }
        }

        if (cursorPosOverrides[i][0] == MAP_GROUP(UNDEFINED))
        {
            InitMapBasedOnPlayerLocation_();
            sectionFound = TRUE;
        }
    }

    // Kanto's sections have no squares in gRegionMapEntries: find the
    // player's section on the map shown (towns and routes first, then the
    // landmarks on them: Victory Road, Rock Tunnel...), else start on the
    // Indigo Plateau.
    if (gRegionMap->currentRegion == REGION_KANTO)
    {
        // The map's own section first (a cave is shown on its landmark), then
        // the one it was entered from, then the Indigo Plateau.
        u16 mapSecIds[3];
        s16 x, y;
        bool8 found = FALSE;

        mapSecIds[0] = gMapHeader.regionMapSectionId;
        mapSecIds[1] = sectionFound ? gRegionMap->primaryMapSecId : MAPSEC_NONE;
        mapSecIds[2] = MAPSEC_INDIGO_PLATEAU;
        // i: section, then layer (towns and routes, then landmarks)
        for (i = 0; i < 6 && !found; i++)
        {
            u16 mapSecId = mapSecIds[i / 2];

            for (y = 0; y < MAP_HEIGHT && !found && mapSecId != MAPSEC_NONE; y++)
            {
                for (x = 0; x < MAP_WIDTH && !found; x++)
                {
                    if (GetMapSecIdAt(x, y, REGION_KANTO, i % 2) == mapSecId)
                    {
                        gRegionMap->cursorPosX = x;
                        gRegionMap->cursorPosY = y;
                        found = TRUE;
                    }
                }
            }
        }
    }
    else if (gRegionMap->cursorPosX < 0 || gRegionMap->cursorPosX >= MAP_WIDTH
          || gRegionMap->cursorPosY < 0 || gRegionMap->cursorPosY >= MAP_HEIGHT)
    {
        // A section that is not on Johto's map: start on New Bark Town.
        gRegionMap->cursorPosX = gRegionMapEntries[MAPSEC_NEW_BARK_TOWN].x;
        gRegionMap->cursorPosY = gRegionMapEntries[MAPSEC_NEW_BARK_TOWN].y;
    }

    gRegionMap->primaryMapSecId = GetMapSecIdAt(gRegionMap->cursorPosX, gRegionMap->cursorPosY, gRegionMap->currentRegion, FALSE);
    gRegionMap->secondaryMapSecId = GetMapSecIdAt(gRegionMap->cursorPosX, gRegionMap->cursorPosY, gRegionMap->currentRegion, TRUE);
}

static void InitMapBasedOnPlayerLocation_(void)
{
    const struct MapHeader *mapHeader;
    u16 mapWidth;
    u16 mapHeight;
    u16 x;
    u16 y;
    u16 dimensionScale;
    u16 xOnMap;
    struct WarpData *warp;

    switch (GetMapTypeByGroupAndId(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum))
    {
        default:
        case MAP_TYPE_TOWN:
        case MAP_TYPE_CITY:
        case MAP_TYPE_ROUTE:
        case MAP_TYPE_UNDERWATER:
        case MAP_TYPE_OCEAN_ROUTE:
            gRegionMap->primaryMapSecId = gMapHeader.regionMapSectionId;
            gRegionMap->playerIsInCave = FALSE;
            mapWidth = gMapHeader.mapLayout->width;
            mapHeight = gMapHeader.mapLayout->height;
            x = gSaveBlock1Ptr->pos.x;
            y = gSaveBlock1Ptr->pos.y;
            if (gRegionMap->primaryMapSecId == MAPSEC_UNDERWATER_SEAFLOOR_CAVERN || gRegionMap->primaryMapSecId == MAPSEC_UNDERWATER_MARINE_CAVE)
            {
                gRegionMap->playerIsInCave = TRUE;
            }
            break;
        case MAP_TYPE_UNDERGROUND:
        case MAP_TYPE_UNKNOWN:
            if (gMapHeader.flags & MAP_ALLOW_ESCAPING)
            {
                mapHeader = Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->escapeWarp.mapGroup, gSaveBlock1Ptr->escapeWarp.mapNum);
                gRegionMap->primaryMapSecId = mapHeader->regionMapSectionId;
                gRegionMap->playerIsInCave = TRUE;
                mapWidth = mapHeader->mapLayout->width;
                mapHeight = mapHeader->mapLayout->height;
                x = gSaveBlock1Ptr->escapeWarp.x;
                y = gSaveBlock1Ptr->escapeWarp.y;
            }
            else
            {
                gRegionMap->primaryMapSecId = gMapHeader.regionMapSectionId;
                gRegionMap->playerIsInCave = TRUE;
                mapWidth = 1;
                mapHeight = 1;
                x = 1;
                y = 1;
            }
            break;
        case MAP_TYPE_SECRET_BASE:
            mapHeader = Overworld_GetMapHeaderByGroupAndId((u16)gSaveBlock1Ptr->dynamicWarp.mapGroup, (u16)gSaveBlock1Ptr->dynamicWarp.mapNum);
            gRegionMap->primaryMapSecId = mapHeader->regionMapSectionId;
            gRegionMap->playerIsInCave = TRUE;
            mapWidth = mapHeader->mapLayout->width;
            mapHeight = mapHeader->mapLayout->height;
            x = gSaveBlock1Ptr->dynamicWarp.x;
            y = gSaveBlock1Ptr->dynamicWarp.y;
            break;
        case MAP_TYPE_INDOOR:
            gRegionMap->primaryMapSecId = gMapHeader.regionMapSectionId;
            if (gRegionMap->primaryMapSecId != MAPSEC_DYNAMIC)
            {
                warp = &gSaveBlock1Ptr->escapeWarp;
                mapHeader = Overworld_GetMapHeaderByGroupAndId(warp->mapGroup, warp->mapNum);
            }
            else
            {
                warp = &gSaveBlock1Ptr->dynamicWarp;
                mapHeader = Overworld_GetMapHeaderByGroupAndId(warp->mapGroup, warp->mapNum);
                gRegionMap->primaryMapSecId = mapHeader->regionMapSectionId;
            }

            if (IsPlayerInAquaHideout(gRegionMap->primaryMapSecId))
                gRegionMap->playerIsInCave = TRUE;
            else
                gRegionMap->playerIsInCave = FALSE;

            mapWidth = mapHeader->mapLayout->width;
            mapHeight = mapHeader->mapLayout->height;
            x = warp->x;
            y = warp->y;
            break;
    }

    // Maps with no section of their own (a Pokemon Center's 2F, the Burned
    // Tower, the Battle Tower, Lavender's Radio Tower, Tohjo Falls): the
    // section and the spot of the map they were entered from, as Crystal's
    // LANDMARK_SPECIAL does.
    if (gRegionMap->primaryMapSecId == MAPSEC_NONE)
    {
        warp = &gSaveBlock1Ptr->escapeWarp;
        mapHeader = Overworld_GetMapHeaderByGroupAndId(warp->mapGroup, warp->mapNum);
        gRegionMap->primaryMapSecId = mapHeader->regionMapSectionId;
        mapWidth = mapHeader->mapLayout->width;
        mapHeight = mapHeader->mapLayout->height;
        x = warp->x;
        y = warp->y;
    }
    // Still none: gRegionMapEntries has no row for it.
    if (gRegionMap->primaryMapSecId == MAPSEC_NONE)
    {
        gRegionMap->cursorPosX = 0;
        gRegionMap->cursorPosY = 0;
        return;
    }

    xOnMap = x;

    dimensionScale = mapWidth / gRegionMapEntries[gRegionMap->primaryMapSecId].width;
    if (dimensionScale == 0)
    {
        dimensionScale = 1;
    }
    x /= dimensionScale;
    if (x >= gRegionMapEntries[gRegionMap->primaryMapSecId].width)
    {
        x = gRegionMapEntries[gRegionMap->primaryMapSecId].width - 1;
    }

    dimensionScale = mapHeight / gRegionMapEntries[gRegionMap->primaryMapSecId].height;
    if (dimensionScale == 0)
    {
        dimensionScale = 1;
    }
    y /= dimensionScale;
    if (y >= gRegionMapEntries[gRegionMap->primaryMapSecId].height)
    {
        y = gRegionMapEntries[gRegionMap->primaryMapSecId].height - 1;
    }

    switch (gRegionMap->primaryMapSecId)
    {
        case MAPSEC_ROUTE_33:
            x = 0;
            if (gSaveBlock1Ptr->pos.x > 8)
                x = 1;
            break;
    }
    gRegionMap->cursorPosX = gRegionMapEntries[gRegionMap->primaryMapSecId].x + x;
    gRegionMap->cursorPosY = gRegionMapEntries[gRegionMap->primaryMapSecId].y + y;
}

static void RegionMap_InitializeStateBasedOnSSTidalLocation(void)
{
    u16 y;
    u16 x;
    u8 mapGroup;
    u8 mapNum;
    u16 dimensionScale;
    s16 xOnMap;
    s16 yOnMap;
    const struct MapHeader *mapHeader;

    y = 0;
    x = 0;
    switch (GetSSTidalLocation(&mapGroup, &mapNum, &xOnMap, &yOnMap))
    {
        case SS_TIDAL_LOCATION_SLATEPORT:
            gRegionMap->primaryMapSecId = MAPSEC_ECRUTEAK_CITY;
            break;
        case SS_TIDAL_LOCATION_LILYCOVE:
            gRegionMap->primaryMapSecId = MAPSEC_BLACKTHORN_CITY;
            break;
        case SS_TIDAL_LOCATION_ROUTE124:
            gRegionMap->primaryMapSecId = MAPSEC_ROUTE_124;
            break;
        case SS_TIDAL_LOCATION_ROUTE131:
            gRegionMap->primaryMapSecId = MAPSEC_ROUTE_131;
            break;
        default:
        case SS_TIDAL_LOCATION_CURRENTS:
            mapHeader = Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum);

            gRegionMap->primaryMapSecId = mapHeader->regionMapSectionId;
            dimensionScale = mapHeader->mapLayout->width / gRegionMapEntries[gRegionMap->primaryMapSecId].width;
            if (dimensionScale == 0)
                dimensionScale = 1;
            x = xOnMap / dimensionScale;
            if (x >= gRegionMapEntries[gRegionMap->primaryMapSecId].width)
                x = gRegionMapEntries[gRegionMap->primaryMapSecId].width - 1;

            dimensionScale = mapHeader->mapLayout->height / gRegionMapEntries[gRegionMap->primaryMapSecId].height;
            if (dimensionScale == 0)
                dimensionScale = 1;
            y = yOnMap / dimensionScale;
            if (y >= gRegionMapEntries[gRegionMap->primaryMapSecId].height)
                y = gRegionMapEntries[gRegionMap->primaryMapSecId].height - 1;
            break;
    }
    gRegionMap->playerIsInCave = FALSE;
    gRegionMap->cursorPosX = gRegionMapEntries[gRegionMap->primaryMapSecId].x + x;
    gRegionMap->cursorPosY = gRegionMapEntries[gRegionMap->primaryMapSecId].y + y;
}


// Crystal's fly points (data/maps/flypoints.asm): the town map square, the
// flag its map's callback sets on arrival (ENGINE_FLYPOINT_*; the first five
// share Emerald's FLAG_VISITED_* numbers, see porting/crystal_port/gen_flags.py)
// and where the player lands (Crystal's spawn point). Crystal's Rock Tunnel
// fly point is left out: no script in Crystal ever sets its flag.
static const struct {
    u8 mapSecId;
    u8 healLocation;
    u16 flag;
} sCrystalFlyPoints[] = {
    {MAPSEC_NEW_BARK_TOWN,    HEAL_LOCATION_NEW_BARK_TOWN,       FLAG_VISITED_NEW_BARK_TOWN},
    {MAPSEC_CHERRYGROVE_CITY, HEAL_LOCATION_CHERRYGROVE_CITY,    FLAG_VISITED_CHERRYGROVE_CITY},
    {MAPSEC_VIOLET_CITY,      HEAL_LOCATION_VIOLET_CITY,         FLAG_VISITED_VIOLET_CITY},
    {MAPSEC_AZALEA_TOWN,      HEAL_LOCATION_AZALEA_TOWN,         FLAG_VISITED_AZALEA_TOWN},
    {MAPSEC_GOLDENROD_CITY,   HEAL_LOCATION_GOLDENROD_CITY,      FLAG_VISITED_GOLDENROD_CITY},
    {MAPSEC_ECRUTEAK_CITY,    HEAL_LOCATION_ECRUTEAK_CITY,       FLAG_ENGINE_FLYPOINT_ECRUTEAK},
    {MAPSEC_OLIVINE_CITY,     HEAL_LOCATION_OLIVINE_CITY,        FLAG_ENGINE_FLYPOINT_OLIVINE},
    {MAPSEC_CIANWOOD_CITY,    HEAL_LOCATION_CIANWOOD_CITY,       FLAG_ENGINE_FLYPOINT_CIANWOOD},
    {MAPSEC_MAHOGANY_TOWN,    HEAL_LOCATION_MAHOGANY_TOWN,       FLAG_ENGINE_FLYPOINT_MAHOGANY},
    {MAPSEC_LAKE_OF_RAGE,     HEAL_LOCATION_LAKE_OF_RAGE,        FLAG_ENGINE_FLYPOINT_LAKE_OF_RAGE},
    {MAPSEC_BLACKTHORN_CITY,  HEAL_LOCATION_BLACKTHORN_CITY,     FLAG_ENGINE_FLYPOINT_BLACKTHORN},
    {MAPSEC_SILVER_CAVE,      HEAL_LOCATION_SILVER_CAVE_OUTSIDE, FLAG_ENGINE_FLYPOINT_SILVER_CAVE},
    {MAPSEC_PALLET_TOWN,      HEAL_LOCATION_PALLET_TOWN,         FLAG_ENGINE_FLYPOINT_PALLET},
    {MAPSEC_VIRIDIAN_CITY,    HEAL_LOCATION_VIRIDIAN_CITY,       FLAG_ENGINE_FLYPOINT_VIRIDIAN},
    {MAPSEC_PEWTER_CITY,      HEAL_LOCATION_PEWTER_CITY,         FLAG_ENGINE_FLYPOINT_PEWTER},
    {MAPSEC_CERULEAN_CITY,    HEAL_LOCATION_CERULEAN_CITY,       FLAG_ENGINE_FLYPOINT_CERULEAN},
    {MAPSEC_VERMILION_CITY,   HEAL_LOCATION_VERMILION_CITY,      FLAG_ENGINE_FLYPOINT_VERMILION},
    {MAPSEC_LAVENDER_TOWN,    HEAL_LOCATION_LAVENDER_TOWN,       FLAG_ENGINE_FLYPOINT_LAVENDER},
    {MAPSEC_CELADON_CITY,     HEAL_LOCATION_CELADON_CITY,        FLAG_ENGINE_FLYPOINT_CELADON},
    {MAPSEC_SAFFRON_CITY,     HEAL_LOCATION_SAFFRON_CITY,        FLAG_ENGINE_FLYPOINT_SAFFRON},
    {MAPSEC_FUCHSIA_CITY,     HEAL_LOCATION_FUCHSIA_CITY,        FLAG_ENGINE_FLYPOINT_FUCHSIA},
    {MAPSEC_CINNABAR_ISLAND,  HEAL_LOCATION_CINNABAR_ISLAND,     FLAG_ENGINE_FLYPOINT_CINNABAR},
    {MAPSEC_INDIGO_PLATEAU,   HEAL_LOCATION_ROUTE_23,            FLAG_ENGINE_FLYPOINT_INDIGO_PLATEAU},
};

static s32 GetCrystalFlyPoint(u16 mapSecId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sCrystalFlyPoints); i++)
    {
        if (sCrystalFlyPoints[i].mapSecId == mapSecId)
            return i;
    }
    return -1;
}

// Crystal's FlyMap: the Kanto map once the Indigo Plateau has been visited,
// when the player stands on a Kanto landmark (Routes 26-28, Tohjo Falls and
// Victory Road included, as Radio_GetRegion knows them); the Johto map otherwise.
static u8 GetCrystalFlyRegion(void)
{
    if (Radio_GetRegion() == REGION_KANTO && FlagGet(FLAG_ENGINE_FLYPOINT_INDIGO_PLATEAU))
        return REGION_KANTO;
    return REGION_JOHTO;
}

// The other region's map is offered once a place on it can be flown to: Kanto
// from the first Kanto town reached, Johto always (New Bark Town).
static bool32 CanFlyMapSwitchRegion(void)
{
    u32 i;
    u8 other = sFlyMapRegion == REGION_KANTO ? REGION_JOHTO : REGION_KANTO;

    for (i = 0; i < ARRAY_COUNT(sCrystalFlyPoints); i++)
    {
        // (Kanto's fly points follow Johto's twelve in the table)
        if ((i >= 12 ? REGION_KANTO : REGION_JOHTO) == other && FlagGet(sCrystalFlyPoints[i].flag))
            return TRUE;
    }
    return FALSE;
}

static u8 GetMapsecType(u16 mapSecId)
{
    u8 mapSecStatus = MAPSECTYPE_NONE;
    s32 flyPoint = GetCrystalFlyPoint(mapSecId);

    if (flyPoint >= 0)
        return FlagGet(sCrystalFlyPoints[flyPoint].flag) ? MAPSECTYPE_VISITED : MAPSECTYPE_NOT_VISITED;
    // Only Crystal's fly points can be flown to
    if (gRegionMap != NULL && gRegionMap->mapMode == MAPMODE_FLY)
        return mapSecId == MAPSEC_NONE ? MAPSECTYPE_NONE : MAPSECTYPE_ROUTE;

    // ensure no landmark sound on any map besides fly map
    if (mapSecId != MAPSEC_NONE)
    {
        u16 flag = sMapSecFlags[mapSecId];
        mapSecStatus = MAPSECTYPE_ROUTE;

        if (flag != 0)
        {
            mapSecStatus = MAPSECTYPE_NOT_VISITED;
            if (FlagGet(flag))
            {
                mapSecStatus = MAPSECTYPE_VISITED;
            }
        }
    }

    return mapSecStatus;
}

// For the Pokédex AREA page, which shows the town map of one region with no
// gRegionMap set up yet: (x, y) is a square of that region's 22x15 map.
u16 GetRegionMapSectionIdAt(u16 x, u16 y, u8 region)
{
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT)
        return MAPSEC_NONE;
    if (region == REGION_KANTO)
        return sMapSectionLayout_KantoPrimary[x + y * MAP_WIDTH];
    return sMapSectionLayout_JohtoPrimary[x + y * MAP_WIDTH];
}

// The town map's own picture, for the Pokédex AREA page. The tilemap is one
// screen (32x20); map square (x, y) is its tile (x + MAPCURSOR_X_MIN,
// y + MAPCURSOR_Y_MIN). Its colours are palettes 7 to 9.
const u32 *GetRegionMapTilesetLZ(void)
{
    return sRegionMapTileset;
}

const u32 *GetRegionMapTilemapLZ(u8 region)
{
    return region == REGION_KANTO ? sRegionMapKantoTilemap : sRegionMapJohtoTilemap;
}

const u16 *GetRegionMapPalette(void)
{
    return sRegionMapPal;
}

static u16 CorrectSpecialMapSecId_Internal(u16 mapSecId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sMarineCaveMapSecIds); i++)
    {
        if (sMarineCaveMapSecIds[i] == mapSecId)
        {
            return GetTerraOrMarineCaveMapSecId();
        }
    }
    for (i = 0; sRegionMap_SpecialPlaceLocations[i][0] != MAPSEC_NONE; i++)
    {
        if (sRegionMap_SpecialPlaceLocations[i][0] == mapSecId)
        {
            return sRegionMap_SpecialPlaceLocations[i][1];
        }
    }
    return mapSecId;
}

static u16 GetTerraOrMarineCaveMapSecId(void)
{
    s16 idx;

    idx = VarGet(VAR_ABNORMAL_WEATHER_LOCATION) - 1;

    if (idx < 0 || idx > ABNORMAL_WEATHER_LOCATIONS - 1)
        idx = 0;

    return sTerraOrMarineCaveMapSecIds[idx];
}

static void GetMarineCaveCoords(u16 *x, u16 *y)
{
    u16 idx;

    idx = VarGet(VAR_ABNORMAL_WEATHER_LOCATION);
    if (idx < MARINE_CAVE_LOCATIONS_START || idx > ABNORMAL_WEATHER_LOCATIONS)
    {
        idx = MARINE_CAVE_LOCATIONS_START;
    }
    idx -= MARINE_CAVE_LOCATIONS_START;

    *x = sMarineCaveLocationCoords[idx].x;
    *y = sMarineCaveLocationCoords[idx].y;
}

// Probably meant to be an "IsPlayerInIndoorDungeon" function, but in practice it only has the one mapsec
// Additionally, because the mapsec doesnt exist in Emerald, this function always returns FALSE
static bool32 IsPlayerInAquaHideout(u8 mapSecId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sMapSecAquaHideoutOld); i++)
    {
        if (sMapSecAquaHideoutOld[i] == mapSecId)
            return TRUE;
    }
    return FALSE;
}

u16 CorrectSpecialMapSecId(u16 mapSecId)
{
    return CorrectSpecialMapSecId_Internal(mapSecId);
}

static void GetPositionOfCursorWithinMapSec(void)
{
    u16 x;
    u16 y;
    u16 posWithinMapSec;

    if (gRegionMap->primaryMapSecId == MAPSEC_NONE)
    {
        gRegionMap->posWithinMapSec = 0;
        return;
    }
    x = gRegionMap->cursorPosX;
    y = gRegionMap->cursorPosY;
    posWithinMapSec = 0;
    while (1)
    {
        if (x <= 0)
        {
            if (RegionMap_IsMapSecIdInNextRow(y))
            {
                y--;
                x = MAP_WIDTH;
            }
            else
            {
                break;
            }
        }
        else
        {
            x--;
            if (GetMapSecIdAt(x, y, gRegionMap->currentRegion, FALSE) == gRegionMap->primaryMapSecId)
            {
                posWithinMapSec++;
            }
        }
    }
    gRegionMap->posWithinMapSec = posWithinMapSec;
}

static bool8 RegionMap_IsMapSecIdInNextRow(u16 y)
{
    u16 x;

    if (y-- == 0)
    {
        return FALSE;
    }
    for (x = 0; x < MAP_WIDTH; x++)
    {
        if (GetMapSecIdAt(x, y, gRegionMap->currentRegion, FALSE) == gRegionMap->primaryMapSecId)
        {
            return TRUE;
        }
    }
    return FALSE;
}

static void SpriteCB_CursorMapFull(struct Sprite *sprite)
{
    if (gRegionMap->cursorMovementFrameCounter != 0)
    {
        sprite->pos1.x += 2 * gRegionMap->cursorDeltaX;
        sprite->pos1.y += 2 * gRegionMap->cursorDeltaY;
        gRegionMap->cursorMovementFrameCounter--;
    }
}

void CreateRegionMapCursor(u16 tileTag, u16 paletteTag, bool8 visible)
{
    u8 spriteId;
    struct Sprite *sprite;
    struct SpriteTemplate template;
    struct SpritePalette palette;
    struct SpriteSheet sheet;

    palette = sRegionMapCursorSpritePalette;
    template = sRegionMapCursorSpriteTemplate;
    sheet.tag = tileTag;
    template.tileTag = tileTag;
    gRegionMap->cursorTileTag = tileTag;
    palette.tag = paletteTag;
    template.paletteTag = paletteTag;
    gRegionMap->cursorPaletteTag = paletteTag;
    sheet.data = gRegionMap->cursorImage;
    sheet.size = sizeof(gRegionMap->cursorImage);
    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&palette);
    spriteId = CreateSprite(&template, 0x38, 0x48, 0);
    if (spriteId != MAX_SPRITES)
    {
        gRegionMap->spriteIds[0] = spriteId;
        sprite = &gSprites[spriteId];
        sprite->oam.size = 1;

        if (visible)
        {
            sprite->pos1.x = (gRegionMap->cursorPosX + gRegionMap->xOffset + MAPCURSOR_X_MIN) * 8 + 4;
            sprite->pos1.y = (gRegionMap->cursorPosY + MAPCURSOR_Y_MIN) * 8 + 4;
        }
        else
        {
            sprite->invisible = TRUE;
            sprite->callback = SpriteCallbackDummy;
        }

        sprite->data[1] = 2;
        sprite->data[2] = (IndexOfSpritePaletteTag(paletteTag) << 4) + 0x101;
        sprite->data[3] = TRUE;
    }
}

void ShowRegionMapCursorSprite(void)
{
    if (gRegionMap->spriteIds[0] != 0xFF)
    {
        struct Sprite *sprite = &gSprites[gRegionMap->spriteIds[0]];

        sprite->pos1.x = (gRegionMap->cursorPosX + gRegionMap->xOffset + MAPCURSOR_X_MIN) * 8 + 4;
        sprite->pos1.y = (gRegionMap->cursorPosY + MAPCURSOR_Y_MIN) * 8 + 4;
        sprite->callback = SpriteCB_CursorMapFull;
        StartSpriteAnim(sprite, 0);
        sprite->invisible = FALSE;
    }
}

void HideRegionMapCursorSprite(void)
{
    if (gRegionMap->spriteIds[0] != 0xFF)
    {
        struct Sprite *sprite = &gSprites[gRegionMap->spriteIds[0]];

        gRegionMap->cursorPosX = gRegionMap->playerIconSpritePosX;
        gRegionMap->cursorPosY = gRegionMap->playerIconSpritePosY;
        LoadMapLayersFromPosition(gRegionMap->cursorPosX, gRegionMap->cursorPosY);

        sprite->invisible = TRUE;
        sprite->callback = SpriteCallbackDummy;
    }
}

// Unused
static void SetUnkCursorSpriteData(void)
{
    gSprites[gRegionMap->spriteIds[0]].data[3] = TRUE;
}

// Unused
static void ClearUnkCursorSpriteData(void)
{
    gSprites[gRegionMap->spriteIds[0]].data[3] = FALSE;
}

void CreateRegionMapPlayerIcon(u16 tileTag, u16 paletteTag)
{
    struct Sprite *sprite;
    struct SpriteSheet sheet = {sRegionMapPlayerIcon_GoldGfx, 0x80, tileTag};
    struct SpritePalette palette = {sRegionMapPlayerIcon_GoldPal, paletteTag};
    struct SpriteTemplate template = {tileTag, paletteTag, &sRegionMapPlayerIconOam, gDummySpriteAnimTable, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy};

    if (IsEventIslandMapSecId(gMapHeader.regionMapSectionId))
    {
        gRegionMap->spriteIds[1] = 0xFF;
        return;
    }
    if (gSaveBlock2Ptr->playerGender == FEMALE)
    {
        sheet.data = sRegionMapPlayerIcon_KrisGfx;
        palette.data = sRegionMapPlayerIcon_KrisPal;
    }
    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&palette);
    gRegionMap->spriteIds[1] = CreateSprite(&template, 0, 0, 2);
    sprite = &gSprites[gRegionMap->spriteIds[1]];
    sprite->pos1.x = (gRegionMap->playerIconSpritePosX + gRegionMap->xOffset + MAPCURSOR_X_MIN) * 8 + 4;
    sprite->pos1.y = (gRegionMap->playerIconSpritePosY + MAPCURSOR_Y_MIN) * 8 + 4;
    //sprite->callback = SpriteCB_PlayerIcon;
}

static void HideRegionMapPlayerIcon(void)
{
    if (gRegionMap->spriteIds[1] != 0xFF)
    {
        struct Sprite *sprite = &gSprites[gRegionMap->spriteIds[1]];

        sprite->invisible = TRUE;
        sprite->callback = SpriteCallbackDummy;
    }
}

static void UnhideRegionMapPlayerIcon(void)
{
    if (gRegionMap->spriteIds[1] != 0xFF)
    {
        struct Sprite *sprite = &gSprites[gRegionMap->spriteIds[1]];

        sprite->pos1.x = (gRegionMap->playerIconSpritePosX + gRegionMap->xOffset + MAPCURSOR_X_MIN) * 8 + 4;
        sprite->pos1.y = (gRegionMap->playerIconSpritePosY + MAPCURSOR_Y_MIN) * 8 + 4;
        sprite->pos2.x = 0;
        sprite->pos2.y = 0;
        //sprite->callback = SpriteCB_PlayerIcon;
        sprite->invisible = FALSE;
    }
}

static void SpriteCB_PlayerIcon(struct Sprite *sprite)
{
    if (gRegionMap->blinkPlayerIcon)
    {
        if (++sprite->data[7] > 16)
        {
            sprite->data[7] = 0;
            sprite->invisible = sprite->invisible ? FALSE : TRUE;
        }
    }
    else
    {
        sprite->invisible = FALSE;
    }
}

void TrySetPlayerIconBlink(void)
{
    if (gRegionMap->playerIsInCave)
        gRegionMap->blinkPlayerIcon = TRUE;
}

void CreateRegionMapName(u16 tileTagCurve, u16 tileTagMain)
{
    u8 nameToDisplay;

    struct SpriteTemplate template;
    struct SpriteSheet curveSheet = {sRegionMapNamesCurve_Gfx, sizeof(sRegionMapNamesCurve_Gfx), tileTagCurve};
    struct SpriteSheet mainSheet = {sRegionMapNames_Gfx, sizeof(sRegionMapNames_Gfx), tileTagMain};

    template = sRegionMapNameCurveSpriteTemplate;
    template.tileTag = tileTagCurve;
    template.paletteTag = gRegionMap->miscSpritesPaletteTag;
    LoadSpriteSheet(&curveSheet);
    gRegionMap->spriteIds[2] = CreateSprite(&template, 180 + gRegionMap->xOffset * 8, 20, 0);
    gRegionMap->regionNameCurveTileTag = tileTagCurve;
    
    template = sRegionMapNameSpriteTemplate;
    template.tileTag = tileTagMain;
    template.paletteTag = gRegionMap->miscSpritesPaletteTag;
    LoadSpriteSheet(&mainSheet);
    gRegionMap->spriteIds[3] = CreateSprite(&template, 200 + gRegionMap->xOffset * 8, 20, 0);
    gRegionMap->regionNameMainTileTag = tileTagMain;

    if (gRegionMap->currentRegion >= REGION_SEVII1)
    {
        nameToDisplay = REGION_SEVII1;
    }
    else
    {
        nameToDisplay = gRegionMap->currentRegion;
    }

    StartSpriteAnim(&gSprites[gRegionMap->spriteIds[3]], gRegionMap->currentRegion);
}

void CreateSecondaryLayerDots(u16 tileTag, u16 paletteTag)
{
    u8 i = 0;
    u16 x, y, newX, newY;

    struct SpriteSheet sheet = {sRegionMapDots_Gfx, sizeof(sRegionMapDots_Gfx), tileTag};
    struct SpritePalette palette = {sRegionMapDots_Pal, paletteTag};
    struct SpriteTemplate template = {tileTag, paletteTag, &sRegionMapDotsOam, sRegionMapDotsAnimTable, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy};

    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&palette);
    gRegionMap->dotsTileTag = tileTag;
    gRegionMap->miscSpritesPaletteTag = paletteTag;

    for (y = 0; y < MAP_HEIGHT; y++)
    {
        for (x = 0; x < MAP_WIDTH; x++)
        {
            u8 secondaryMapSec = GetMapSecIdAt(x, y, gRegionMap->currentRegion, TRUE);
            
            if (secondaryMapSec != MAPSEC_NONE)
            {
                u8 spriteId;

                if ((gRegionMapEntries[secondaryMapSec].width > 1 || gRegionMapEntries[secondaryMapSec].height > 1))
                {
                    if (x == gRegionMapEntries[secondaryMapSec].x && y == gRegionMapEntries[secondaryMapSec].y)
                    {
                        newX = (gRegionMapEntries[secondaryMapSec].width * 8) / 2 + (gRegionMapEntries[secondaryMapSec].x + MAPCURSOR_X_MIN + gRegionMap->xOffset) * 8;
                        newY = (gRegionMapEntries[secondaryMapSec].height * 8) / 2 + (gRegionMapEntries[secondaryMapSec].y + MAPCURSOR_Y_MIN) * 8;
                        spriteId = CreateSprite(&template, newX, newY, 3);
                    }
                    else
                    {
                        continue;
                    }
                }
                else
                {
                    u8 offset = 0;

                    if (GetMapsecType(GetMapSecIdAt(x, y, gRegionMap->currentRegion, FALSE)) >= MAPSECTYPE_VISITED)
                    {
                        offset = 2;
                    }

                    spriteId = CreateSprite(&template, (x + MAPCURSOR_X_MIN + gRegionMap->xOffset) * 8 + offset + 4, (y + MAPCURSOR_Y_MIN) * 8 + offset + 4, 3);
                }

                if (GetMapsecType(secondaryMapSec) == MAPSECTYPE_VISITED)
                {
                    StartSpriteAnim(&gSprites[spriteId], 1);
                }

                gRegionMap->spriteIds[i++ + 4] = spriteId;
                
                if (i + 4 > sizeof(gRegionMap->spriteIds))
                {
                    return;
                }
            }
        }
    }
}

u8 *GetMapName(u8 *dest, u16 regionMapId, u16 padLength)
{
    u8 *str;
    u16 i;

    if (regionMapId == MAPSEC_SECRET_BASE || regionMapId == MAPSECEM_SECRET_BASE)
    {
        str = GetSecretBaseMapName(dest);
    }
    else if (regionMapId < MAPSEC_NONE)
    {
        str = StringCopy(dest, gRegionMapEntries[regionMapId].name);
    }
    else if (regionMapId >= EMERALD_MAPSEC_START && regionMapId < EMERALD_MAPSEC_END)
    {
        str = StringCopy(dest, gRegionMapNames_Emerald[regionMapId - EMERALD_MAPSEC_START]);
    }
    else
    {
        if (padLength == 0)
        {
            padLength = 18;
        }
        return StringFill(dest, CHAR_SPACE, padLength);
    }
    if (padLength != 0)
    {
        for (i = str - dest; i < padLength; i++)
        {
            *str++ = CHAR_SPACE;
        }
        *str = EOS;
    }
    return str;
}

u8 *GetMapNameHandleFerrySecretBase(u8 *dest, u16 mapSecId)
{
    switch (mapSecId)
    {
    case MAPSEC_DYNAMIC:
    case MAPSECEM_DYNAMIC:
        return StringCopy(dest, gText_Ferry);
    case MAPSEC_SECRET_BASE:
    case MAPSECEM_SECRET_BASE:
        return StringCopy(dest, gText_SecretBase);
    default:
        return GetMapName(dest, mapSecId, 0);
    }
}

u8 *GetMapNameForSummaryScreen(u8 *dest, u16 mapSecId)
{
    if (mapSecId == MAPSECEM_AQUA_HIDEOUT_OLD)
        return StringCopy(dest, gText_Hideout);
    else
        return GetMapNameHandleFerrySecretBase(dest, mapSecId);
}

bool8 IsGoldenrodDeptStore(u16 mapSec)
{
    if (mapSec != MAPSEC_GOLDENROD_CITY)
        return FALSE;
    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(GOLDENROD_CITY_DEPT_STORE_1F))
        return FALSE;
    if (gSaveBlock1Ptr->location.mapNum != MAP_NUM(GOLDENROD_CITY_DEPT_STORE_1F)
     && gSaveBlock1Ptr->location.mapNum != MAP_NUM(GOLDENROD_CITY_DEPT_STORE_2F)
     && gSaveBlock1Ptr->location.mapNum != MAP_NUM(GOLDENROD_CITY_DEPT_STORE_3F)
     && gSaveBlock1Ptr->location.mapNum != MAP_NUM(GOLDENROD_CITY_DEPT_STORE_4F)
     && gSaveBlock1Ptr->location.mapNum != MAP_NUM(GOLDENROD_CITY_DEPT_STORE_5F)
     && gSaveBlock1Ptr->location.mapNum != MAP_NUM(GOLDENROD_CITY_DEPT_STORE_6F)
     && gSaveBlock1Ptr->location.mapNum != MAP_NUM(GOLDENROD_CITY_DEPT_STORE_ROOFTOP)
     && gSaveBlock1Ptr->location.mapNum != MAP_NUM(GOLDENROD_CITY_DEPT_STORE_ELEVATOR))
        return FALSE;
    return TRUE;
}

u8 *GetMapNameHandleSpecialMaps(u8 *dest, u16 mapSec)
{
    if (IsGoldenrodDeptStore(mapSec))
    {
        return StringCopy(dest, gText_GoldenrodDept);
    }
    else
    {
        return GetMapNameForSummaryScreen(dest, mapSec);
    }
}

// Crystal landmarks that have no region map section here (MAPSEC_NONE): they
// are not on the town map and are no met location, but the name popup and
// the save screen still name them as Crystal's landmark sign does.
static const u8 sUnlistedName_BurnedTower[] = _("BURNED TOWER");
static const u8 sUnlistedName_BattleTower[] = _("BATTLE TOWER");
static const u8 sUnlistedName_TohjoFalls[] = _("TOHJO FALLS");
static const u8 sUnlistedName_FastShip[] = _("FAST SHIP");
static const u8 sUnlistedName_LavRadioTower[] = _("LAV RADIO TOWER");

static const struct
{
    u16 map;
    const u8 *name;
} sUnlistedMapNames[] = {
    {MAP_BURNED_TOWER_1F, sUnlistedName_BurnedTower},
    {MAP_BURNED_TOWER_B1F, sUnlistedName_BurnedTower},
    {MAP_BATTLE_TOWER_OUTSIDE, sUnlistedName_BattleTower},
    {MAP_ROUTE_40_BATTLE_TOWER_GATE, sUnlistedName_BattleTower},
    {MAP_BATTLE_TOWER_1F, sUnlistedName_BattleTower},
    {MAP_BATTLE_TOWER_BATTLE_ROOM, sUnlistedName_BattleTower},
    {MAP_BATTLE_TOWER_ELEVATOR, sUnlistedName_BattleTower},
    {MAP_BATTLE_TOWER_HALLWAY, sUnlistedName_BattleTower},
    {MAP_TOHJO_FALLS, sUnlistedName_TohjoFalls},
    {MAP_FAST_SHIP_1F, sUnlistedName_FastShip},
    {MAP_FAST_SHIP_B1F, sUnlistedName_FastShip},
    {MAP_FAST_SHIP_CABINS_NNW_NNE_NE, sUnlistedName_FastShip},
    {MAP_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN, sUnlistedName_FastShip},
    {MAP_FAST_SHIP_CABINS_SW_SSW_NW, sUnlistedName_FastShip},
    {MAP_LAV_RADIO_TOWER_1F, sUnlistedName_LavRadioTower},
};

// The name of a map that has no region map section, or NULL.
const u8 *GetUnlistedMapName(s8 mapGroup, s8 mapNum)
{
    u32 i;
    u16 map = (u8)mapNum | ((u8)mapGroup << 8);

    if (Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum)->regionMapSectionId != MAPSEC_NONE)
        return NULL;
    for (i = 0; i < ARRAY_COUNT(sUnlistedMapNames); i++)
    {
        if (sUnlistedMapNames[i].map == map)
            return sUnlistedMapNames[i].name;
    }
    return NULL;
}

// The name of the map the player is on, for the popup and the save screen.
u8 *GetCurrentMapName(u8 *dest)
{
    u16 mapSec = gMapHeader.regionMapSectionId;

    if (mapSec == MAPSEC_NONE)
    {
        const u8 *name = GetUnlistedMapName(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);

        if (name != NULL)
            return StringCopy(dest, name);
        // The rest (a Pokemon Center's 2F is Crystal's LANDMARK_SPECIAL) are
        // part of the place they were entered from.
        mapSec = Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->escapeWarp.mapGroup, gSaveBlock1Ptr->escapeWarp.mapNum)->regionMapSectionId;
    }
    return GetMapNameHandleSpecialMaps(dest, mapSec);
}

// Crystal shows a landmark's sign on coming into the landmark, not again on
// moving between its rooms. Maps with a section of their own keep Emerald's
// rule (the map's own show flag).
bool8 MapNamePopupEnabledForWarp(void)
{
    const u8 *name;

    if (!(gMapHeader.flags & MAP_SHOW_MAP_NAME))
        return FALSE;
    name = GetUnlistedMapName(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
    if (name != NULL && name == GetUnlistedMapName(gLastUsedWarp.mapGroup, gLastUsedWarp.mapNum))
        return FALSE;
    return TRUE;
}

static void GetMapSecDimensions(u16 mapSecId, u16 *x, u16 *y, u16 *width, u16 *height)
{
    *x = gRegionMapEntries[mapSecId].x;
    *y = gRegionMapEntries[mapSecId].y;
    *width = gRegionMapEntries[mapSecId].width;
    *height = gRegionMapEntries[mapSecId].height;
}

bool8 IsRegionMapZoomed(void)
{
    return FALSE;
}

bool32 IsEventIslandMapSecId(u8 mapSecId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sMapSecIdsOffMap); i++)
    {
        if (mapSecId == sMapSecIdsOffMap[i])
            return TRUE;
    }
    return FALSE;
}

void CB2_OpenFlyMap(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetGpuReg(REG_OFFSET_BG0HOFS, 0);
        SetGpuReg(REG_OFFSET_BG0VOFS, 0);
        SetGpuReg(REG_OFFSET_BG1HOFS, 0);
        SetGpuReg(REG_OFFSET_BG1VOFS, 0);
        SetGpuReg(REG_OFFSET_BG2VOFS, 0);
        SetGpuReg(REG_OFFSET_BG2HOFS, 0);
        SetGpuReg(REG_OFFSET_BG3HOFS, 0);
        SetGpuReg(REG_OFFSET_BG3VOFS, 0);
        if (!sFlyMapSwitchingRegion)
            sFlyMapRegion = GetCrystalFlyRegion();
        sFlyMapSwitchingRegion = FALSE;
        sFlyMap = malloc(sizeof(*sFlyMap));
        if (sFlyMap == NULL)
        {
            SetMainCallback2(CB2_ReturnToFieldWithOpenMenu);
        }
        else
        {
            ResetPaletteFade();
            ResetSpriteData();
            FreeSpriteTileRanges();
            FreeAllSpritePalettes();
            gMain.state++;
        }
        break;
    case 1:
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sFlyMapBgTemplates, ARRAY_COUNT(sFlyMapBgTemplates));
        gMain.state++;
        break;
    case 2:
        InitWindows(sFlyMapWindowTemplates);
        DeactivateAllTextPrinters();
        gMain.state++;
        break;
    case 3:
        ClearScheduledBgCopiesToVram();
        gMain.state++;
        break;
    case 4:
        InitRegionMap(&sFlyMap->regionMap, MAPMODE_FLY, 0);
        CreateRegionMapCursor(0, 0, TRUE);
        // (the player is not on the other region's map)
        if (sFlyMapRegion == GetCrystalFlyRegion())
            CreateRegionMapPlayerIcon(1, 1);
        CreateSecondaryLayerDots(2, 2);
        CreateRegionMapName(3, 4);
        ShowHelpBar(FALSE);
        sFlyMap->mapSecId = sFlyMap->regionMap.primaryMapSecId;
        gUnknown_03001180 = TRUE;
        gMain.state++;
        break;
    case 5:
        LZ77UnCompVram(gRegionMapFrameGfxLZ, (u16 *)BG_CHAR_ADDR(3));
        gMain.state++;
        break;
    case 6:
        LZ77UnCompVram(gRegionMapFrameTilemapLZ, (u16 *)BG_SCREEN_ADDR(28));
        gMain.state++;
        break;
    case 7:
        LoadPalette(gRegionMapFramePal, 0x10, 0x20);
        gMain.state++;
        break;
    case 8:
        LoadFlyDestIcons();
        gMain.state++;
        break;
    case 9:
        BlendPalettes(-1, 16, 0);
        SetVBlankCallback(VBlankCB_FlyMap);
        gMain.state++;
        break;
    case 10:
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        ShowBg(0);
        ShowBg(2);
        ShowBg(3);
        SetFlyMapCallback(CB_FadeInFlyMap);
        SetMainCallback2(CB2_FlyMap);
        gMain.state++;
        break;
    }
}

static void VBlankCB_FlyMap(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_FlyMap(void)
{
    sFlyMap->callback();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
}

static void SetFlyMapCallback(void callback(void))
{
    sFlyMap->callback = callback;
    sFlyMap->state = 0;
}

static void ShowHelpBar(bool8 onButton)
{
    const u8 color[3] = { 15, 1, 2 };

    FillWindowPixelBuffer(0, PIXEL_FILL(15));
    AddTextPrinterParameterized3(0, 0, 144, 0, color, 0, gText_DpadMove);
    if (CanFlyMapSwitchRegion())
        AddTextPrinterParameterized3(0, 0, 2, 0, color, 0, sFlyMapRegion == REGION_KANTO ? gText_SelectJohto : gText_SelectKanto);

    if (sFlyMap->regionMap.primaryMapSecStatus == MAPSECTYPE_VISITED || sFlyMap->regionMap.primaryMapSecStatus == MAPSECTYPE_BATTLE_FRONTIER)
    {
        AddTextPrinterParameterized3(0, 0, 192, 0, color, 0, gText_AOK);
    }
    else if (onButton)
    {
        AddTextPrinterParameterized3(0, 0, 192, 0, color, 0, gText_ACancel);
    }

    PutWindowTilemap(0);
    CopyWindowToVram(0, 3);
}

static void LoadFlyDestIcons(void)
{
    struct SpriteSheet sheet;

    LZ77UnCompWram(sFlyTargetIcons_Gfx, sFlyMap->tileBuffer);
    sheet.data = sFlyMap->tileBuffer;
    sheet.size = sizeof(sFlyMap->tileBuffer);
    sheet.tag = 5;
    LoadSpriteSheet(&sheet);
    CreateFlyDestIcons();
}

// Sprite data for SpriteCB_FlyDestIcon
#define sIconMapSec   data[0]
#define sFlickerTimer data[1]

static void CreateFlyDestIcons(void)
{
    u16 mapSecId;
    u16 x;
    u16 y;
    u8 spriteId;

    struct SpriteTemplate template = sFlyDestIconSpriteTemplate;
    template.paletteTag = sFlyMap->regionMap.miscSpritesPaletteTag;

    for (y = 0; y < MAP_HEIGHT; y++)
    {
        for (x = 0; x < MAP_WIDTH; x++)
        {
            if (GetMapsecType(GetMapSecIdAt(x, y, gRegionMap->currentRegion, FALSE)) == MAPSECTYPE_VISITED)
            {
                spriteId = CreateSprite(&template, (x + MAPCURSOR_X_MIN + gRegionMap->xOffset) * 8 + 4, (y + MAPCURSOR_Y_MIN) * 8 + 4, 1);
            }
        }
    }
    /*for (mapSecId = MAPSEC_LITTLEROOT_TOWN; mapSecId <= MAPSEC_EVER_GRANDE_CITY; mapSecId++)
    {
        GetMapSecDimensions(mapSecId, &x, &y, &width, &height);
        x = (x + MAPCURSOR_X_MIN) * 8 + 4;
        y = (y + MAPCURSOR_Y_MIN) * 8 + 4;

        if (width == 2)
            shape = SPRITE_SHAPE(16x8);
        else if (height == 2)
            shape = SPRITE_SHAPE(8x16);
        else
            shape = SPRITE_SHAPE(8x8);

        spriteId = CreateSprite(&sFlyDestIconSpriteTemplate, x, y, 10);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].oam.shape = shape;

            if (FlagGet(canFlyFlag))
                gSprites[spriteId].callback = SpriteCB_FlyDestIcon;
            else
                shape += 3;

            StartSpriteAnim(&gSprites[spriteId], shape);
            gSprites[spriteId].sIconMapSec = mapSecId;
        }
        canFlyFlag++;
    }*/
}

// Draw a red outline box on the mapsec if its corresponding flag has been set
// Only used for Battle Frontier, but set up to handle more
static void TryCreateRedOutlineFlyDestIcons(void)
{
    u16 i;
    u16 x;
    u16 y;
    u16 width;
    u16 height;
    u16 mapSecId;
    u8 spriteId;

    for (i = 0; sRedOutlineFlyDestinations[i][1] != MAPSEC_NONE; i++)
    {
        if (FlagGet(sRedOutlineFlyDestinations[i][0]))
        {
            mapSecId = sRedOutlineFlyDestinations[i][1];
            GetMapSecDimensions(mapSecId, &x, &y, &width, &height);
            x = (x + MAPCURSOR_X_MIN) * 8;
            y = (y + MAPCURSOR_Y_MIN) * 8;
            spriteId = CreateSprite(&sFlyDestIconSpriteTemplate, x, y, 10);
            if (spriteId != MAX_SPRITES)
            {
                gSprites[spriteId].oam.size = SPRITE_SIZE(16x16);
                gSprites[spriteId].callback = SpriteCB_FlyDestIcon;
                StartSpriteAnim(&gSprites[spriteId], FLYDESTICON_RED_OUTLINE);
                gSprites[spriteId].sIconMapSec = mapSecId;
            }
        }
    }
}

// Flickers fly destination icon color (by hiding the fly icon sprite) if the cursor is currently on it
static void SpriteCB_FlyDestIcon(struct Sprite *sprite)
{
    if (sFlyMap->regionMap.primaryMapSecId == sprite->sIconMapSec)
    {
        if (++sprite->sFlickerTimer > 16)
        {
            sprite->sFlickerTimer = 0;
            sprite->invisible = sprite->invisible ? FALSE : TRUE;
        }
    }
    else
    {
        sprite->sFlickerTimer = 16;
        sprite->invisible = FALSE;
    }
}

#undef sIconMapSec
#undef sFlickerTimer

static void CB_FadeInFlyMap(void)
{
    switch (sFlyMap->state)
    {
    case 0:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB_BLACK);
        sFlyMap->state++;
        break;
    case 1:
        if (!UpdatePaletteFade())
        {
            SetFlyMapCallback(CB_HandleFlyMapInput);
        }
        break;
    }
}

static void CB_HandleFlyMapInput(void)
{
    u8 mapInput;

    if (sFlyMap->state == 0)
    {
        // SELECT turns to the other region's map (not while the cursor moves)
        if (JOY_NEW(SELECT_BUTTON) && gRegionMap->inputCallback == ProcessRegionMapInput_Full && CanFlyMapSwitchRegion())
        {
            PlaySE(SE_DEX_PAGE);
            SetFlyMapCallback(CB_SwitchFlyMapRegion);
            return;
        }
        mapInput = DoRegionMapInputCallback();
        switch (mapInput)
        {
            case MAP_INPUT_NONE:
            case MAP_INPUT_MOVE_START:
            case MAP_INPUT_MOVE_CONT:
                break;
            case MAP_INPUT_MOVE_END:
                if (sFlyMap->regionMap.primaryMapSecStatus == MAPSECTYPE_VISITED)
                    PlaySE(SE_DEX_PAGE);
                else
                    PlaySEForSelectedMapsec();

                if (sFlyMap->regionMap.cursorPosX == CORNER_BUTTON_X && sFlyMap->regionMap.cursorPosY == CORNER_BUTTON_Y)
                {
                    ShowHelpBar(TRUE);
                }
                else
                {
                    ShowHelpBar(FALSE);
                }
                break;
            case MAP_INPUT_A_BUTTON:
                if (sFlyMap->regionMap.primaryMapSecStatus == MAPSECTYPE_VISITED || sFlyMap->regionMap.primaryMapSecStatus == MAPSECTYPE_BATTLE_FRONTIER)
                {
                    PlaySE(SE_USE_ITEM);
                    sFlyMap->choseFlyLocation = TRUE;
                    SetFlyMapCallback(CB_ExitFlyMap);
                }
                break;
            case MAP_INPUT_CANCEL:
                sFlyMap->choseFlyLocation = FALSE;
                SetFlyMapCallback(CB_ExitFlyMap);
                break;
        }
    }
}

static void CB_ExitFlyMap(void)
{
    switch (sFlyMap->state)
    {
    case 0:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
        sFlyMap->state++;
        break;
    case 1:
        if (!UpdatePaletteFade())
        {
            FreeRegionMapResources();
            if (sFlyMap->choseFlyLocation)
            {
                s32 flyPoint = GetCrystalFlyPoint(sFlyMap->regionMap.primaryMapSecId);

                if (flyPoint >= 0)
                    SetWarpDestinationToHealLocation(sCrystalFlyPoints[flyPoint].healLocation);
                else switch (sFlyMap->regionMap.primaryMapSecId)
                {
                    case MAPSEC_SOUTHERN_ISLAND:
                        SetWarpDestinationToHealLocation(HEAL_LOCATION_SOUTHERN_ISLAND_EXTERIOR);
                        break;
                    case MAPSEC_BATTLE_FRONTIER:
                        SetWarpDestinationToHealLocation(HEAL_LOCATION_BATTLE_FRONTIER_OUTSIDE_EAST);
                        break;
                    case MAPSEC_EVER_GRANDE_CITY:
                        SetWarpDestinationToHealLocation(FlagGet(FLAG_LANDMARK_POKEMON_LEAGUE) && sFlyMap->regionMap.posWithinMapSec == 0 ? HEAL_LOCATION_EVER_GRANDE_CITY_POKEMON_LEAGUE : HEAL_LOCATION_EVER_GRANDE_CITY);
                        break;
                    default:
                        if (sMapHealLocations[sFlyMap->regionMap.primaryMapSecId][2] != 0)
                        {
                            SetWarpDestinationToHealLocation(sMapHealLocations[sFlyMap->regionMap.primaryMapSecId][2]);
                        }
                        else
                        {
                            SetWarpDestinationToMapWarp(sMapHealLocations[sFlyMap->regionMap.primaryMapSecId][0], sMapHealLocations[sFlyMap->regionMap.primaryMapSecId][1], -1);
                        }
                        break;
                }
                ReturnToFieldFromFlyMapSelect();
            }
            else
            {
                SetMainCallback2(CB2_ReturnToPartyMenuFromFlyMap);
            }
            FreeFlyMap();
        }
        break;
    }
}

static void FreeFlyMap(void)
{
    if (sFlyMap != NULL)
    {
        free(sFlyMap);
        sFlyMap = NULL;
    }
    FreeAllWindowBuffers();
}

// Fades out, then opens the Fly map again on the other region's map, by the
// same steps as the first time.
static void CB_SwitchFlyMapRegion(void)
{
    switch (sFlyMap->state)
    {
    case 0:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
        sFlyMap->state++;
        break;
    case 1:
        if (!UpdatePaletteFade())
        {
            SetVBlankCallback(NULL);
            FreeRegionMapResources();
            FreeFlyMap();
            sFlyMapRegion = sFlyMapRegion == REGION_KANTO ? REGION_JOHTO : REGION_KANTO;
            sFlyMapSwitchingRegion = TRUE;
            gMain.state = 0;
            SetMainCallback2(CB2_OpenFlyMap);
        }
        break;
    }
}

// The region the player stands in, as Crystal's RegionCheck works it out
// (engine/pokegear/pokegear.asm): Kanto from Pallet Town on in the landmark
// list, with Routes 26-28, Tohjo Falls, Victory Road and Indigo Plateau; Johto
// for Silver Cave and the Fast Ship. The Pokegear's map card and the town map
// open on that region's map, as PokegearMap_Init does.
u8 GetCurrentRegion(void)
{
    return Radio_GetRegion();
}

static bool32 SelectedMapsecSEEnabled(void)
{
    if (gRegionMap->primaryMapSecId == MAPSEC_ROUTE_32_FLYDUP)
        return FALSE;
    else
        return TRUE;
}

void PlaySEForSelectedMapsec(void)
{
    if (SelectedMapsecSEEnabled())
    {
        if ((gRegionMap->primaryMapSecStatus != MAPSECTYPE_ROUTE && gRegionMap->primaryMapSecStatus != MAPSECTYPE_NONE) 
         || (gRegionMap->secondaryMapSecStatus != MAPSECTYPE_ROUTE && gRegionMap->secondaryMapSecStatus != MAPSECTYPE_NONE && gRegionMap->enteredSecondary))
            PlaySE(SE_DEX_SCROLL);
        else if ((gRegionMap->permissions[MAPPERM_CLOSE] || gRegionMap->permissions[MAPPERM_SWITCH]) &&
                  gRegionMap->cursorPosX == CORNER_BUTTON_X && gRegionMap->cursorPosY == CORNER_BUTTON_Y)
            PlaySE(SE_M_SPIT_UP);
    }
}

u8 GetSelectedMapsecLandmarkState(void)
{
    if (gRegionMap->secondaryMapSecId != MAPSEC_NONE)
    {
        if (gRegionMap->permissions[MAPPERM_LANDMARKINFO] == TRUE && gRegionMap->secondaryMapSecStatus == MAPSECTYPE_VISITED)
        {
            return LANDMARK_STATE_INFO;
        }
    }
    else if (gRegionMap->cursorPosX == CORNER_BUTTON_X && gRegionMap->cursorPosY == CORNER_BUTTON_Y)
    {
        if (gRegionMap->permissions[MAPPERM_SWITCH])
        {
            return LANDMARK_STATE_SWITCH;
        }
        else if (gRegionMap->permissions[MAPPERM_CLOSE])
        {
            return LANDMARK_STATE_CLOSE;
        }
    }

    return LANDMARK_STATE_NONE;
}
