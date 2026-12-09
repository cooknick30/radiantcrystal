#include "global.h"
#include "battle_pyramid.h"
#include "bg.h"
#include "day_night.h"
#include "fieldmap.h"
#include "fldeff.h"
#include "fldeff_misc.h"
#include "frontier_util.h"
#include "fruit_tree.h"
#include "menu.h"
#include "mirage_tower.h"
#include "overworld.h"
#include "palette.h"
#include "pokenav.h"
#include "script.h"
#include "secret_base.h"
#include "trainer_hill.h"
#include "tv.h"
#include "constants/rgb.h"
#include "constants/layouts.h"

// Interior maps converted from Crystal have one-square back walls; FireRed's
// are two squares tall, and its rooms have side walls and a door frame
// around them. A layout listed here gets a frame of squares drawn around it
// in place of the border: the row above it (the upper half of the back
// wall), the columns beside it and the row below it (porting/crystal_art:
// the specs' frame art, written by rebuild.py). The frame is outside the
// map, so it is never walkable, like the border it replaces. It is only in
// gBackupMapLayout, which the game rebuilds on every map load, and never in
// save data.
#include "data/layout_frames.h"

struct ConnectionFlags
{
    u8 south:1;
    u8 north:1;
    u8 west:1;
    u8 east:1;
};

EWRAM_DATA static u16 gBackupMapData[MAX_MAP_DATA_SIZE] = {0};
EWRAM_DATA struct MapHeader gMapHeader = {0};
EWRAM_DATA struct Camera gCamera = {0};
EWRAM_DATA static struct ConnectionFlags gMapConnectionFlags = {0};
EWRAM_DATA static u32 sFiller_02037344 = 0; // without this, the next file won't align properly

struct BackupMapLayout gBackupMapLayout;

static const struct ConnectionFlags sDummyConnectionFlags = {0};

static void InitMapLayoutData(struct MapHeader *mapHeader);
static void InitBackupMapLayoutData(u16 *map, u16 width, u16 height);
static void FillSouthConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset);
static void FillNorthConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset);
static void FillWestConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset);
static void FillEastConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset);
static void InitBackupMapLayoutConnections(struct MapHeader *mapHeader);
static void FillBordersOfNearestMaps(struct MapHeader const *mapHeader);
#define MAX_MAP_RECTS 9

struct MapRect
{
    s16 x0, y0, x1, y1;     // in the backup grid; x1 and y1 are past the end
};
static int GetMapAndConnectionRects(struct MapRect *rects);
static void GetMapSquaresOfView(u16 *rows, int x, int y);
static void InitBackupMapLayoutFrame(u16 layoutId, int width, int height);
static void ClearSavedMapView(void);

struct MapHeader const *const GetMapHeaderFromConnection(struct MapConnection *connection)
{
    return Overworld_GetMapHeaderByGroupAndId(connection->mapGroup, connection->mapNum);
}

void InitMap(void)
{
    InitMapLayoutData(&gMapHeader);
    SetOccupiedSecretBaseEntranceMetatiles(gMapHeader.events);
    SetFruitTreeMetatiles(FALSE);
    RunOnLoadMapScript();
}

void InitMapFromSavedGame(void)
{
    InitMapLayoutData(&gMapHeader);
    InitSecretBaseAppearance(FALSE);
    SetOccupiedSecretBaseEntranceMetatiles(gMapHeader.events);
    SetFruitTreeMetatiles(FALSE);
    // Emerald copied the map view saved around the player back over the map
    // here. It holds raw metatile ids, so after any update that redraws a map
    // it painted old tiles (and their collision) onto the new art. Crystal's
    // maps keep their lasting changes in flags that the map scripts reapply,
    // so CONTINUE always draws the map as built, like a fresh visit.
    ClearSavedMapView();
    RunOnLoadMapScript();
    //UpdateTVScreensOnMap(gBackupMapLayout.width, gBackupMapLayout.height);
}

void InitBattlePyramidMap(bool8 setPlayerPosition)
{
    CpuFastFill(0x03ff03ff, gBackupMapData, sizeof(gBackupMapData));
    GenerateBattlePyramidFloorLayout(gBackupMapData, setPlayerPosition);
}

void InitTrainerHillMap(void)
{
    CpuFastFill(0x03ff03ff, gBackupMapData, sizeof(gBackupMapData));
    GenerateTrainerHillFloorLayout(gBackupMapData);
}

static void InitMapLayoutData(struct MapHeader *mapHeader)
{
    struct MapLayout const *mapLayout;
    int width;
    int height;
    mapLayout = mapHeader->mapLayout;
    CpuFastFill16(0x03ff, gBackupMapData, sizeof(gBackupMapData));
    gBackupMapLayout.map = gBackupMapData;
    width = mapLayout->width + 15;
    gBackupMapLayout.width = width;
    height = mapLayout->height + 14;
    gBackupMapLayout.height = height;
    if (width * height <= MAX_MAP_DATA_SIZE)
    {
        InitBackupMapLayoutData(mapLayout->map, mapLayout->width, mapLayout->height);
        InitBackupMapLayoutConnections(mapHeader);
        InitBackupMapLayoutFrame(mapHeader->mapLayoutId, mapLayout->width, mapLayout->height);
    }
}

static void SetFrameSquare(u16 *dest, u16 metatileId)
{
    if (metatileId != METATILE_ID_UNDEFINED)
        *dest = metatileId | METATILE_COLLISION_MASK;
}

static void InitBackupMapLayoutFrame(u16 layoutId, int width, int height)
{
    u32 i;
    int x, y;
    const u16 *ring;
    // the map starts 7 squares in (InitBackupMapLayoutData)
    u16 *topLeft = gBackupMapLayout.map + gBackupMapLayout.width * (7 - 1) + (7 - 1);
    u16 *bottomLeft = gBackupMapLayout.map + gBackupMapLayout.width * (7 + height) + (7 - 1);

    for (i = 0; i < ARRAY_COUNT(sLayoutFrames); i++)
    {
        if (sLayoutFrames[i].layoutId != layoutId || sLayoutFrames[i].ring == NULL)
            continue;
        ring = sLayoutFrames[i].ring;
        for (x = 0; x < width + 2; x++)
            SetFrameSquare(&topLeft[x], *ring++);
        for (x = 0; x < width + 2; x++)
            SetFrameSquare(&bottomLeft[x], *ring++);
        for (y = 1; y <= height; y++)
            SetFrameSquare(&topLeft[gBackupMapLayout.width * y], *ring++);
        for (y = 1; y <= height; y++)
            SetFrameSquare(&topLeft[gBackupMapLayout.width * y + width + 1], *ring++);
        return;
    }
}

static void InitBackupMapLayoutData(u16 *map, u16 width, u16 height)
{
    u16 *dest;
    int y;
    dest = gBackupMapLayout.map;
    dest += gBackupMapLayout.width * 7 + 7;
    for (y = 0; y < height; y++)
    {
        CpuCopy16(map, dest, width * 2);
        dest += width + 15;
        map += width;
    }
}

static void InitBackupMapLayoutConnections(struct MapHeader *mapHeader)
{
    int count;
    struct MapConnection *connection;
    int i;

    if (mapHeader->connections)
    {
        count = mapHeader->connections->count;
        connection = mapHeader->connections->connections;
        gMapConnectionFlags = sDummyConnectionFlags;
        for (i = 0; i < count; i++, connection++)
        {
            struct MapHeader const *cMap = GetMapHeaderFromConnection(connection);
            u32 offset = connection->offset;
            switch (connection->direction)
            {
            case CONNECTION_SOUTH:
                FillSouthConnection(mapHeader, cMap, offset);
                gMapConnectionFlags.south = 1;
                break;
            case CONNECTION_NORTH:
                FillNorthConnection(mapHeader, cMap, offset);
                gMapConnectionFlags.north = 1;
                break;
            case CONNECTION_WEST:
                FillWestConnection(mapHeader, cMap, offset);
                gMapConnectionFlags.west = 1;
                break;
            case CONNECTION_EAST:
                FillEastConnection(mapHeader, cMap, offset);
                gMapConnectionFlags.east = 1;
                break;
            }
        }
        FillBordersOfNearestMaps(mapHeader);
    }
}

// Past the maps' own squares the game used to draw the border block of the
// map the player stands on, so everything out there changed the moment the
// player crossed into the next map (trees to sea, say). Now every empty square
// around the map belongs to the map nearest to it: this map, the maps
// connected to it and the maps connected to those, within BORDER_REACH
// squares. A square inside one of those further maps shows that map's own
// square there; any other shows the nearest map's border block, laid out as
// that map lays it out. The answer is the same from either side of a map
// edge, so nothing changes on crossing. All of these squares are walls, as the
// border always was. The converter puts those squares into this map's
// tileset under the same ids (convert_maps.py, _plan_slots).
#define MAX_BORDER_OWNERS 16
#define BORDER_REACH 8      // a map further than this from the grid owns nothing in it

struct BorderOwner
{
    const struct MapLayout *layout;
    s16 x, y;               // where its top left square lies in the backup grid
};

// A town whose border block is sea, with a route coming in from the north that
// is narrower than the town: straight above the town's corners the town's sea
// lay behind its own trees and houses and squared off against the route's
// forest. Above a map listed here those squares show the route's border block
// instead (laid out from the town's corner; the same from whichever map they
// are seen). The converter draws the town's top row to match
// (convert_maps.py, FILLER_ABOVE: keep the two lists the same).
static const u16 sFillerAbove[][2] =
{
    // above this map,        the border block of
    {LAYOUT_CHERRYGROVE_CITY, LAYOUT_ROUTE30},
    {LAYOUT_GOLDENROD_CITY,   LAYOUT_ROUTE35},
    {LAYOUT_OLIVINE_CITY,     LAYOUT_ROUTE_39},
    {LAYOUT_VERMILION_CITY,   LAYOUT_ROUTE_6},
};

extern const struct MapLayout *const gMapLayouts[];

static const struct MapLayout *FillerAbove(const struct MapLayout *layout)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sFillerAbove); i++)
    {
        if (gMapLayouts[sFillerAbove[i][0] - 1] == layout)
            return gMapLayouts[sFillerAbove[i][1] - 1];
    }
    return NULL;
}

static int AddBorderOwner(struct BorderOwner *owners, int count, const struct MapLayout *layout, int x, int y)
{
    int i;

    if (count >= MAX_BORDER_OWNERS || layout == NULL || layout->border == NULL
     || layout->borderWidth == 0 || layout->borderHeight == 0
     || layout->primaryTileset != owners[0].layout->primaryTileset)
        return count;
    // too far away to be the nearest map of any square in the grid
    if (x - BORDER_REACH >= gBackupMapLayout.width || x + layout->width + BORDER_REACH <= 0
     || y - BORDER_REACH >= gBackupMapLayout.height || y + layout->height + BORDER_REACH <= 0)
        return count;
    for (i = 0; i < count; i++)
    {
        if (owners[i].layout == layout)
            return count;
    }
    owners[count].layout = layout;
    owners[count].x = x;
    owners[count].y = y;
    return count + 1;
}

// Adds the maps connected to the map with this layout at (x, y).
static int AddConnectedBorderOwners(struct BorderOwner *owners, int count, struct MapHeader const *mapHeader, int x, int y)
{
    int i, n;
    struct MapConnection *connection;

    if (mapHeader->connections == NULL)
        return count;
    n = mapHeader->connections->count;
    connection = mapHeader->connections->connections;
    for (i = 0; i < n; i++, connection++)
    {
        struct MapHeader const *cMap = GetMapHeaderFromConnection(connection);
        s32 offset = connection->offset;
        if (cMap == NULL || cMap->mapLayout == NULL)
            continue;
        switch (connection->direction)
        {
        case CONNECTION_SOUTH:
            count = AddBorderOwner(owners, count, cMap->mapLayout, x + offset, y + mapHeader->mapLayout->height);
            break;
        case CONNECTION_NORTH:
            count = AddBorderOwner(owners, count, cMap->mapLayout, x + offset, y - cMap->mapLayout->height);
            break;
        case CONNECTION_WEST:
            count = AddBorderOwner(owners, count, cMap->mapLayout, x - cMap->mapLayout->width, y + offset);
            break;
        case CONNECTION_EAST:
            count = AddBorderOwner(owners, count, cMap->mapLayout, x + mapHeader->mapLayout->width, y + offset);
            break;
        }
    }
    return count;
}

static void FillBordersOfNearestMaps(struct MapHeader const *mapHeader)
{
    struct BorderOwner owners[MAX_BORDER_OWNERS];
    const struct MapLayout *above[MAX_BORDER_OWNERS];
    int count, i, n, x, y;
    struct MapConnection *connection;
    u16 *dest;

    owners[0].layout = mapHeader->mapLayout;
    owners[0].x = 7;
    owners[0].y = 7;
    count = AddConnectedBorderOwners(owners, 1, mapHeader, 7, 7);
    // and the maps connected to those: found again from each of them, placed
    // by the same sums
    n = mapHeader->connections->count;
    connection = mapHeader->connections->connections;
    for (i = 0; i < n; i++, connection++)
    {
        struct MapHeader const *cMap = GetMapHeaderFromConnection(connection);
        s32 offset = connection->offset;
        if (cMap == NULL || cMap->mapLayout == NULL)
            continue;
        switch (connection->direction)
        {
        case CONNECTION_SOUTH:
            count = AddConnectedBorderOwners(owners, count, cMap, 7 + offset, 7 + mapHeader->mapLayout->height);
            break;
        case CONNECTION_NORTH:
            count = AddConnectedBorderOwners(owners, count, cMap, 7 + offset, 7 - cMap->mapLayout->height);
            break;
        case CONNECTION_WEST:
            count = AddConnectedBorderOwners(owners, count, cMap, 7 - cMap->mapLayout->width, 7 + offset);
            break;
        case CONNECTION_EAST:
            count = AddConnectedBorderOwners(owners, count, cMap, 7 + mapHeader->mapLayout->width, 7 + offset);
            break;
        }
    }
    if (count == 1)
        return;
    for (i = 0; i < count; i++)
        above[i] = FillerAbove(owners[i].layout);

    // Row by row. The answer for one square holds for a run of squares, up
    // to where a map starts, ends, or comes in or goes out of reach, so the
    // search runs a few times per row and not for every square: this is
    // called when the player walks onto a connected map and must not stall.
    for (y = 0; y < gBackupMapLayout.height; y++)
    {
        u8 active[MAX_BORDER_OWNERS];
        u8 activeDy[MAX_BORDER_OWNERS];
        int numActive = 0;
        int numLevel = 0;       // maps this row runs through or straight beside
        bool32 ownRow = (y >= 7 && y < 7 + mapHeader->mapLayout->height);

        for (i = 0; i < count; i++)
        {
            int dy = owners[i].y - y;

            if (dy <= 0)
            {
                dy = y - (owners[i].y + owners[i].layout->height - 1);
                if (dy < 0)
                    dy = 0;
            }
            if (dy > BORDER_REACH)
                continue;
            active[numActive] = i;
            activeDy[numActive] = dy;
            numActive++;
            if (dy == 0)
                numLevel++;
        }

        dest = &gBackupMapLayout.map[y * gBackupMapLayout.width];
        x = 0;
        while (x < gBackupMapLayout.width)
        {
            int best, bestDist, until, j;
            const struct MapLayout *layout;

            if (ownRow && x == 7)
            {
                x += mapHeader->mapLayout->width;   // the map itself
                continue;
            }
            if (dest[x] != METATILE_ID_UNDEFINED)
            {
                x++;
                continue;
            }
            best = 0;
            bestDist = 0x7FFFFFFF;
            until = gBackupMapLayout.width;
            for (j = 0; j < numActive; j++)
            {
                int left, right, dx, dy, dist, edge;

                layout = owners[active[j]].layout;
                left = owners[active[j]].x;
                right = left + layout->width;
                if (x < left)
                {
                    dx = left - x;
                    edge = (dx > BORDER_REACH) ? left - BORDER_REACH : left;
                }
                else if (x < right)
                {
                    dx = 0;
                    edge = right;
                }
                else
                {
                    dx = x - right + 1;
                    edge = (dx > BORDER_REACH) ? until : right + BORDER_REACH;
                }
                if (edge < until)
                    until = edge;
                if (dx > BORDER_REACH)
                    continue;
                dy = activeDy[j];
                // A square straight above or below a map goes with that map
                // first, then one straight beside a map, then the corners: the
                // lines between two maps' scenery run straight, not in steps.
                if (dx == 0)
                    dist = dy;
                else if (dy == 0)
                    dist = 0x100 + dx;
                else
                    dist = 0x200 + dy * 0x10 + dx;
                // equally near: always the same one of them, from whichever map it is seen
                if (dist < bestDist || (dist == bestDist && layout < owners[best].layout))
                {
                    best = active[j];
                    bestDist = dist;
                }
            }
            // Above or below a map the answer holds up to the next edge, and
            // so it does beside the only map on this row. Elsewhere the
            // distances change with every square.
            if (bestDist >= 0x200 || (bestDist >= 0x100 && numLevel != 1))
                until = x + 1;
            layout = owners[best].layout;
            // straight above a town of sFillerAbove: the route's border block
            if (bestDist > 0 && bestDist < 0x100 && y < owners[best].y && above[best] != NULL)
                layout = above[best];
            else if (best == 0)
            {
                x = until;      // this map's own border block: drawn as ever
                continue;
            }
            for (; x < until; x++)
            {
                if (dest[x] != METATILE_ID_UNDEFINED)
                    continue;
                if (bestDist == 0 && x < gBackupMapLayout.width - 1 && y > 0 && y < gBackupMapLayout.height - 1)
                {
                    // inside a neighbour's neighbour, where the screen can
                    // reach (7 squares to the sides, 6 up and down: the map
                    // converter gives this map's tileset those squares).
                    // Never to walk on: the player is not on that map.
                    dest[x] = layout->map[(x - owners[best].x) + (y - owners[best].y) * layout->width] | METATILE_COLLISION_MASK;
                }
                else
                {
                    int bx = x - owners[best].x;
                    int by = y - owners[best].y;

                    if (layout->borderWidth == 2 && layout->borderHeight == 2)
                    {
                        bx &= 1;
                        by &= 1;
                    }
                    else
                    {
                        bx %= layout->borderWidth;
                        by %= layout->borderHeight;
                        if (bx < 0)
                            bx += layout->borderWidth;
                        if (by < 0)
                            by += layout->borderHeight;
                    }
                    dest[x] = layout->border[bx + by * layout->borderWidth] | METATILE_COLLISION_MASK;
                }
            }
        }
    }
}

static void sub_8087F54(int x, int y, struct MapHeader const *connectedMapHeader, int x2, int y2, int width, int height)
{
    int i;
    u16 *src;
    u16 *dest;
    int mapWidth;

    mapWidth = connectedMapHeader->mapLayout->width;
    src = &connectedMapHeader->mapLayout->map[mapWidth * y2 + x2];
    dest = &gBackupMapLayout.map[gBackupMapLayout.width * y + x];

    for (i = 0; i < height; i++)
    {
        CpuCopy16(src, dest, width * 2);
        dest += gBackupMapLayout.width;
        src += mapWidth;
    }
    
    SetFruitTreeMetatilesOnConnectedMap(x, y, connectedMapHeader, x2, y2, width, height);
}

static void FillSouthConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset)
{
    int x, y;
    int x2;
    int width;
    int cWidth;

    if (connectedMapHeader)
    {
        cWidth = connectedMapHeader->mapLayout->width;
        x = offset + 7;
        y = mapHeader->mapLayout->height + 7;
        if (x < 0)
        {
            x2 = -x;
            x += cWidth;
            if (x < gBackupMapLayout.width)
            {
                width = x;
            }
            else
            {
                width = gBackupMapLayout.width;
            }
            x = 0;
        }
        else
        {
            x2 = 0;
            if (x + cWidth < gBackupMapLayout.width)
            {
                width = cWidth;
            }
            else
            {
                width = gBackupMapLayout.width - x;
            }
        }

        sub_8087F54(
            x, y,
            connectedMapHeader,
            x2, /*y2*/ 0,
            width, /*height*/ 7);
    }
}

static void FillNorthConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset)
{
    int x;
    int x2, y2;
    int width;
    int cWidth, cHeight;

    if (connectedMapHeader)
    {
        cWidth = connectedMapHeader->mapLayout->width;
        cHeight = connectedMapHeader->mapLayout->height;
        x = offset + 7;
        y2 = cHeight - 7;
        if (x < 0)
        {
            x2 = -x;
            x += cWidth;
            if (x < gBackupMapLayout.width)
            {
                width = x;
            }
            else
            {
                width = gBackupMapLayout.width;
            }
            x = 0;
        }
        else
        {
            x2 = 0;
            if (x + cWidth < gBackupMapLayout.width)
            {
                width = cWidth;
            }
            else
            {
                width = gBackupMapLayout.width - x;
            }
        }

        sub_8087F54(
            x, /*y*/ 0,
            connectedMapHeader,
            x2, y2,
            width, /*height*/ 7);

    }
}

static void FillWestConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset)
{
    int y;
    int x2, y2;
    int height;
    int cWidth, cHeight;
    if (connectedMapHeader)
    {
        cWidth = connectedMapHeader->mapLayout->width;
        cHeight = connectedMapHeader->mapLayout->height;
        y = offset + 7;
        x2 = cWidth - 7;
        if (y < 0)
        {
            y2 = -y;
            if (y + cHeight < gBackupMapLayout.height)
            {
                height = y + cHeight;
            }
            else
            {
                height = gBackupMapLayout.height;
            }
            y = 0;
        }
        else
        {
            y2 = 0;
            if (y + cHeight < gBackupMapLayout.height)
            {
                height = cHeight;
            }
            else
            {
                height = gBackupMapLayout.height - y;
            }
        }

        sub_8087F54(
            /*x*/ 0, y,
            connectedMapHeader,
            x2, y2,
            /*width*/ 7, height);
    }
}

static void FillEastConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset)
{
    int x, y;
    int y2;
    int height;
    int cHeight;
    if (connectedMapHeader)
    {
        cHeight = connectedMapHeader->mapLayout->height;
        x = mapHeader->mapLayout->width + 7;
        y = offset + 7;
        if (y < 0)
        {
            y2 = -y;
            if (y + cHeight < gBackupMapLayout.height)
            {
                height = y + cHeight;
            }
            else
            {
                height = gBackupMapLayout.height;
            }
            y = 0;
        }
        else
        {
            y2 = 0;
            if (y + cHeight < gBackupMapLayout.height)
            {
                height = cHeight;
            }
            else
            {
                height = gBackupMapLayout.height - y;
            }
        }

        sub_8087F54(
            x, y,
            connectedMapHeader,
            /*x2*/ 0, y2,
            /*width*/ 8, height);
    }
}

union Block
{
    struct
    {
        u16 block:10;
        u16 collision:2;
        u16 elevation:4;
    } block;
    u16 value;
};

#define MapGridGetBorderTileAt(x, y) ({                                \
    u16 block;                                                         \
    s32 xprime;                                                        \
    s32 yprime;                                                        \
                                                                       \
    const struct MapLayout *mapLayout = gMapHeader.mapLayout;          \
                                                                       \
    xprime = x - 7;                                                    \
    xprime += 8 * mapLayout->borderWidth;                              \
    xprime %= mapLayout->borderWidth;                                  \
                                                                       \
    yprime = y - 7;                                                    \
    yprime += 8 * mapLayout->borderHeight;                             \
    yprime %= mapLayout->borderHeight;                                 \
                                                                       \
    block = mapLayout->border[xprime + yprime * mapLayout->borderWidth] | METATILE_COLLISION_MASK; \
    block;                                                             \
})

#define AreCoordsWithinMapGridBounds(x, y) (x >= 0 && x < gBackupMapLayout.width && y >= 0 && y < gBackupMapLayout.height)

#define MapGridGetTileAt(x, y) (AreCoordsWithinMapGridBounds(x, y) ? gBackupMapLayout.map[x + gBackupMapLayout.width * y] : MapGridGetBorderTileAt(x, y))

u8 MapGridGetZCoordAt(int x, int y)
{
    u16 block = MapGridGetTileAt(x, y);

    if (block == METATILE_ID_UNDEFINED)
    {
        return 0;
    }

    return block >> METATILE_ELEVATION_SHIFT;
}

u8 MapGridIsImpassableAt(int x, int y)
{
    u16 block = MapGridGetTileAt(x, y);

    if (block == METATILE_ID_UNDEFINED)
    {
        return 1;
    }
    return (block & METATILE_COLLISION_MASK) >> METATILE_COLLISION_SHIFT;
}

u32 MapGridGetMetatileIdAt(int x, int y)
{
    u16 block = MapGridGetTileAt(x, y);

    if (block == METATILE_ID_UNDEFINED)
    {
        return MapGridGetBorderTileAt(x, y) & METATILE_ID_MASK;
    }
    return block & METATILE_ID_MASK;
}

u32 MapGridGetMetatileBehaviorAt(int x, int y)
{
    u16 metatile;
    metatile = MapGridGetMetatileIdAt(x, y);
    return GetBehaviorByMetatileId(metatile) & 0xff;
}

u8 MapGridGetMetatileLayerTypeAt(int x, int y)
{
    u16 metatile;
    metatile = MapGridGetMetatileIdAt(x, y);
    return (GetBehaviorByMetatileId(metatile) & METATILE_ELEVATION_MASK) >> METATILE_ELEVATION_SHIFT;
}

void MapGridSetMetatileIdAt(int x, int y, u16 metatile)
{
    int i;
    if (x >= 0 && x < gBackupMapLayout.width
     && y >= 0 && y < gBackupMapLayout.height)
    {
        i = x + y * gBackupMapLayout.width;
        gBackupMapLayout.map[i] = (gBackupMapLayout.map[i] & METATILE_ELEVATION_MASK) | (metatile & ~METATILE_ELEVATION_MASK);
    }
}

void MapGridSetMetatileEntryAt(int x, int y, u16 metatile)
{
    int i;
    if (x >= 0 && x < gBackupMapLayout.width
     && y >= 0 && y < gBackupMapLayout.height)
    {
        i = x + gBackupMapLayout.width * y;
        gBackupMapLayout.map[i] = metatile;
    }
}

u16 GetBehaviorByMetatileId(u16 metatile)
{
    u16 *attributes;
    if (metatile < NUM_METATILES_IN_PRIMARY)
    {
        attributes = gMapHeader.mapLayout->primaryTileset->metatileAttributes;
        return attributes[metatile];
    }
    else if (metatile < NUM_METATILES_TOTAL)
    {
        attributes = gMapHeader.mapLayout->secondaryTileset->metatileAttributes;
        return attributes[metatile - NUM_METATILES_IN_PRIMARY];
    }
    else
    {
        return 0xFF;
    }
}

void save_serialize_map(void)
{
    int i, j;
    int x, y;
    u16 *mapView;
    int width;
    mapView = gSaveBlock1Ptr->mapView;
    width = gBackupMapLayout.width;
    x = gSaveBlock1Ptr->pos.x;
    y = gSaveBlock1Ptr->pos.y;
    for (i = y; i < y + 14; i++)
    {
        for (j = x; j < x + 15; j++)
        {
            *mapView++ = gBackupMapData[width * i + j];
        }
    }
}

// The saved map view holds raw metatile ids. When a save made by an older build is
// loaded after a map's tiles were renumbered, copying those ids back garbles the
// screen around the player (and its collision). The view only exists to keep small
// temporary changes such as cut trees, so if it disagrees with the map as built by
// more than that, drop it and draw the map fresh.

static void ClearSavedMapView(void)
{
    CpuFill16(0, gSaveBlock1Ptr->mapView, sizeof(gSaveBlock1Ptr->mapView));
}

void sub_80885C4(u8 a1)
{
    int width;
    u16 *mapView;
    int x0, y0;
    int x2, y2;
    u16 *src, *dest;
    int srci, desti;
    int r9, r8;
    int x, y;
    int i, j;
    u16 rows[14];
    mapView = gSaveBlock1Ptr->mapView;
    width = gBackupMapLayout.width;
    r9 = 0;
    r8 = 0;
    x0 = gSaveBlock1Ptr->pos.x;
    y0 = gSaveBlock1Ptr->pos.y;
    x2 = 15;
    y2 = 14;
    switch (a1)
    {
    case CONNECTION_NORTH:
        y0 += 1;
        y2 = 13;
        break;
    case CONNECTION_SOUTH:
        r8 = 1;
        y2 = 13;
        break;
    case CONNECTION_WEST:
        x0 += 1;
        x2 = 14;
        break;
    case CONNECTION_EAST:
        r9 = 1;
        x2 = 14;
        break;
    }
    GetMapSquaresOfView(rows, x0, y0);
    for (y = 0; y < y2; y++)
    {
        i = 0;
        j = 0;
        for (x = 0; x < x2; x++)
        {
            desti = width * (y + y0);
            srci = (y + r8) * 15 + r9;
            src = &mapView[srci + i];
            dest = &gBackupMapData[x0 + desti + j];
            // An undefined square is one the old map had filled in around
            // itself, or left to its border block (CameraMove,
            // ForgetFilledSquaresInSavedView): this map's grid already
            // holds what belongs there.
            // Nor is a square copied to where this map has only filling:
            // it stays the wall it is on any other way into this map.
            if ((*src & METATILE_ID_MASK) != METATILE_ID_UNDEFINED
             && (rows[y] >> x & 1))
                *dest = *src;
            i++;
            j++;
        }
    }
    ClearSavedMapView();
}

int GetMapBorderIdAt(int x, int y)
{
    if (MapGridGetTileAt(x, y) == METATILE_ID_UNDEFINED)
    {
        return -1;
    }

    if (x >= (gBackupMapLayout.width - 8))
    {
        if (!gMapConnectionFlags.east)
        {
            return -1;
        }
        return CONNECTION_EAST;
    }
    else if (x < 7)
    {
        if (!gMapConnectionFlags.west)
        {
            return -1;
        }
        return CONNECTION_WEST;
    }
    else if (y >= (gBackupMapLayout.height - 7))
    {
        if (!gMapConnectionFlags.south)
        {
            return -1;
        }
        return CONNECTION_SOUTH;
    }
    else if (y < 7)
    {
        if (!gMapConnectionFlags.north)
        {
            return -1;
        }
        return CONNECTION_NORTH;
    }
    else
    {
        return 0;
    }
}

int GetPostCameraMoveMapBorderId(int x, int y)
{
    return GetMapBorderIdAt(gSaveBlock1Ptr->pos.x + 7 + x, gSaveBlock1Ptr->pos.y + 7 + y);
}

int CanCameraMoveInDirection(int direction)
{
    int x, y;
    x = gSaveBlock1Ptr->pos.x + 7 + gDirectionToVectors[direction].x;
    y = gSaveBlock1Ptr->pos.y + 7 + gDirectionToVectors[direction].y;
    if (GetMapBorderIdAt(x, y) == -1)
    {
        return 0;
    }
    return 1;
}

void sub_80887F8(struct MapConnection *connection, int direction, int x, int y)
{
    struct MapHeader const *mapHeader;
    mapHeader = GetMapHeaderFromConnection(connection);
    switch (direction)
    {
    case CONNECTION_EAST:
        gSaveBlock1Ptr->pos.x = -x;
        gSaveBlock1Ptr->pos.y -= connection->offset;
        break;
    case CONNECTION_WEST:
        gSaveBlock1Ptr->pos.x = mapHeader->mapLayout->width;
        gSaveBlock1Ptr->pos.y -= connection->offset;
        break;
    case CONNECTION_SOUTH:
        gSaveBlock1Ptr->pos.x -= connection->offset;
        gSaveBlock1Ptr->pos.y = -y;
        break;
    case CONNECTION_NORTH:
        gSaveBlock1Ptr->pos.x -= connection->offset;
        gSaveBlock1Ptr->pos.y = mapHeader->mapLayout->height;
        break;
    }
}

// The view saved at a step onto the next map is copied into that map's grid,
// to keep what changed on screen (a cut tree). Only squares of this map and
// of the maps connected to it are such map data. The rest of the view was
// filled in around them (FillBordersOfNearestMaps), walls every one, and the
// next map has its own for the same places: its own connected maps' squares,
// which can be walked on, or the same filling. Those are left out of the view.
// Where this map and the maps connected to it lie in the backup grid.
static int GetMapAndConnectionRects(struct MapRect *rects)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    const struct MapConnections *connections = gMapHeader.connections;
    int i, cx, cy, n = 1;

    rects[0].x0 = 7;
    rects[0].y0 = 7;
    rects[0].x1 = 7 + layout->width;
    rects[0].y1 = 7 + layout->height;
    if (connections == NULL)
        return n;
    for (i = 0; i < connections->count && n < MAX_MAP_RECTS; i++)
    {
        struct MapConnection *connection = &connections->connections[i];
        struct MapHeader const *cMap = GetMapHeaderFromConnection(connection);
        s32 offset = connection->offset;

        if (cMap == NULL || cMap->mapLayout == NULL)
            continue;
        switch (connection->direction)
        {
        case CONNECTION_SOUTH:
            cx = offset, cy = layout->height;
            break;
        case CONNECTION_NORTH:
            cx = offset, cy = -cMap->mapLayout->height;
            break;
        case CONNECTION_WEST:
            cx = -cMap->mapLayout->width, cy = offset;
            break;
        case CONNECTION_EAST:
            cx = layout->width, cy = offset;
            break;
        default:
            continue;
        }
        rects[n].x0 = 7 + cx;
        rects[n].y0 = 7 + cy;
        rects[n].x1 = 7 + cx + cMap->mapLayout->width;
        rects[n].y1 = 7 + cy + cMap->mapLayout->height;
        n++;
    }
    return n;
}

// For each of the 14 rows of the 15 wide view whose top left square is
// (x, y) in the backup grid: a bit for every square of this map or of a map
// connected to it.
static void GetMapSquaresOfView(u16 *rows, int x, int y)
{
    struct MapRect rects[MAX_MAP_RECTS];
    int n = GetMapAndConnectionRects(rects);
    int i, k, x0, x1;

    for (i = 0; i < 14; i++)
        rows[i] = 0;
    for (k = 0; k < n; k++)
    {
        x0 = rects[k].x0 - x;
        x1 = rects[k].x1 - x;
        if (x0 < 0)
            x0 = 0;
        if (x1 > 15)
            x1 = 15;
        if (x0 >= x1)
            continue;
        for (i = 0; i < 14; i++)
        {
            if (y + i >= rects[k].y0 && y + i < rects[k].y1)
                rows[i] |= ((1 << x1) - 1) & ~((1 << x0) - 1);
        }
    }
}

static void ForgetFilledSquaresInSavedView(void)
{
    u16 rows[14];
    int i, j;
    u16 *mapView = gSaveBlock1Ptr->mapView;

    GetMapSquaresOfView(rows, gSaveBlock1Ptr->pos.x, gSaveBlock1Ptr->pos.y);
    for (i = 0; i < 14; i++)
    {
        for (j = 0; j < 15; j++, mapView++)
        {
            if (!(rows[i] >> j & 1))
                *mapView = METATILE_ID_UNDEFINED;
        }
    }
}

bool8 CameraMove(int x, int y)
{
    unsigned int direction;
    struct MapConnection *connection;
    int old_x, old_y;
    gCamera.active = FALSE;
    direction = GetPostCameraMoveMapBorderId(x, y);
    connection = NULL;
    if (direction + 1 > 1)
        connection = sub_8088950(direction, gSaveBlock1Ptr->pos.x, gSaveBlock1Ptr->pos.y);
    // No map lies that way: the squares past the maps are filled in now
    // (FillBordersOfNearestMaps) and no longer read as undefined, so a move
    // that ignores walls could come here with no connection to cross.
    if (connection == NULL)
    {
        gSaveBlock1Ptr->pos.x += x;
        gSaveBlock1Ptr->pos.y += y;
    }
    else
    {
        // The new map's tile art, colours and the redrawn view must reach the
        // screen in the same V-blank, or the squares in view are scrambled
        // for a few frames (this step takes several frames).
        gHoldVBlankTransfers = TRUE;
        save_serialize_map();
        ForgetFilledSquaresInSavedView();
        ClearMirageTowerPulseBlendEffect();
        old_x = gSaveBlock1Ptr->pos.x;
        old_y = gSaveBlock1Ptr->pos.y;
        sub_80887F8(connection, direction, x, y);
        LoadMapFromCameraTransition(connection->mapGroup, connection->mapNum);
        gCamera.active = TRUE;
        gCamera.x = old_x - gSaveBlock1Ptr->pos.x;
        gCamera.y = old_y - gSaveBlock1Ptr->pos.y;
        gSaveBlock1Ptr->pos.x += x;
        gSaveBlock1Ptr->pos.y += y;
        sub_80885C4(direction);
    }
    return gCamera.active;
}

struct MapConnection *sub_8088950(u8 direction, int x, int y)
{
    int count;
    int i;
    struct MapConnection *connection;
    const struct MapConnections *connections = gMapHeader.connections;
    // UB: Multiple possible null dereferences
#ifdef UBFIX
    if (connections != NULL)
    {
        count = connections->count;
        connection = connections->connections;
        if (connection != NULL)
        {
            for (i = 0; i < count; i++, connection++)
            {
                if (connection->direction == direction && sub_80889A8(direction, x, y, connection) == TRUE)
                    return connection;
            }
        }
    }
#else
    count = gMapHeader.connections->count;
    connection = gMapHeader.connections->connections;
    for (i = 0; i < count; i++, connection++)
    {
        if (connection->direction == direction && sub_80889A8(direction, x, y, connection) == TRUE)
            return connection;
    }
#endif
    return NULL;
}

bool8 sub_80889A8(u8 direction, int x, int y, struct MapConnection *connection)
{
    struct MapHeader const *mapHeader;
    mapHeader = GetMapHeaderFromConnection(connection);
    switch (direction)
    {
    case CONNECTION_SOUTH:
    case CONNECTION_NORTH:
        return sub_8088A0C(x, gMapHeader.mapLayout->width, mapHeader->mapLayout->width, connection->offset);
    case CONNECTION_WEST:
    case CONNECTION_EAST:
        return sub_8088A0C(y, gMapHeader.mapLayout->height, mapHeader->mapLayout->height, connection->offset);
    }
    return FALSE;
}

bool8 sub_8088A0C(int x, int src_width, int dest_width, int offset)
{
    int offset2;
    offset2 = offset;

    if (offset2 < 0)
        offset2 = 0;

    if (dest_width + offset < src_width)
        src_width = dest_width + offset;

    if (offset2 <= x && x <= src_width)
        return TRUE;

    return FALSE;
}

int sub_8088A38(int x, int width)
{
    if (x >= 0 && x < width)
        return TRUE;

    return FALSE;
}

int sub_8088A4C(struct MapConnection *connection, int x, int y)
{
    struct MapHeader const *mapHeader;
    mapHeader = GetMapHeaderFromConnection(connection);
    switch (connection->direction)
    {
    case CONNECTION_SOUTH:
    case CONNECTION_NORTH:
        return sub_8088A38(x - connection->offset, mapHeader->mapLayout->width);
    case CONNECTION_WEST:
    case CONNECTION_EAST:
        return sub_8088A38(y - connection->offset, mapHeader->mapLayout->height);
    }
    return FALSE;
}

struct MapConnection *GetConnectionAtCoords(s16 x, s16 y)
{
    int count;
    struct MapConnection *connection;
    int i;
    u8 direction;
    if (!gMapHeader.connections)
    {
        return NULL;
    }
    else
    {
        count = gMapHeader.connections->count;
        connection = gMapHeader.connections->connections;
        for (i = 0; i < count; i++, connection++)
        {
            direction = connection->direction;
            if ((direction == CONNECTION_DIVE || direction == CONNECTION_EMERGE)
             || (direction == CONNECTION_NORTH && y > 6)
             || (direction == CONNECTION_SOUTH && y < gMapHeader.mapLayout->height + 7)
             || (direction == CONNECTION_WEST && x > 6)
             || (direction == CONNECTION_EAST && x < gMapHeader.mapLayout->width + 7))
            {
                continue;
            }
            if (sub_8088A4C(connection, x - 7, y - 7) == TRUE)
            {
                return connection;
            }
        }
    }
    return NULL;
}

void SetCameraFocusCoords(u16 x, u16 y)
{
    gSaveBlock1Ptr->pos.x = x - 7;
    gSaveBlock1Ptr->pos.y = y - 7;
}

void GetCameraFocusCoords(u16 *x, u16 *y)
{
    *x = gSaveBlock1Ptr->pos.x + 7;
    *y = gSaveBlock1Ptr->pos.y + 7;
}

// Unused
static void SetCameraCoords(u16 x, u16 y)
{
    gSaveBlock1Ptr->pos.x = x;
    gSaveBlock1Ptr->pos.y = y;
}

void GetCameraCoords(u16 *x, u16 *y)
{
    *x = gSaveBlock1Ptr->pos.x;
    *y = gSaveBlock1Ptr->pos.y;
}

void MapGridSetMetatileImpassabilityAt(int x, int y, bool32 impassable)
{
    if (x >= 0 && x < gBackupMapLayout.width && y >= 0 && y < gBackupMapLayout.height)
    {
        if (impassable)
            gBackupMapLayout.map[x + gBackupMapLayout.width * y] |= METATILE_COLLISION_MASK;
        else
            gBackupMapLayout.map[x + gBackupMapLayout.width * y] &= ~METATILE_COLLISION_MASK;
    }
}

static void CopyTilesetToVram(struct Tileset const *tileset, u16 numTiles, u16 offset)
{
    if (tileset)
    {
        if (!tileset->isCompressed)
            LoadBgTiles(2, tileset->tiles, numTiles * 32, offset);
        else
            DecompressAndCopyTileDataToVram(2, tileset->tiles, numTiles * 32, offset, 0);
    }
}

static void CopyTilesetToVramUsingHeap(struct Tileset const *tileset, u16 numTiles, u16 offset)
{
    if (tileset)
    {
        if (!tileset->isCompressed)
            LoadBgTiles(2, tileset->tiles, numTiles * 32, offset);
        else
            DecompressAndLoadBgGfxUsingHeap(2, tileset->tiles, numTiles * 32, offset, 0);
    }
}

void nullsub_3(u16 a0, u16 a1)
{

}

void nullsub_90(void)
{

}

void LoadTilesetPalette(struct Tileset const *tileset, u16 destOffset, u16 size)
{
    u16 black = RGB_BLACK;

    if (tileset)
    {
        if (tileset->isSecondary == FALSE)
        {
            gPaletteOverrides[0] = tileset->paletteOverrides;
            LoadPalette(&black, destOffset, 2);
            LoadPaletteDayNight(((u16*)tileset->palettes) + 1, destOffset + 1, size - 2);
            nullsub_3(destOffset + 1, (size - 2) >> 1);
        }
        else if (tileset->isSecondary == TRUE)
        {
            gPaletteOverrides[1] = tileset->paletteOverrides;
            LoadPaletteDayNight(((u16*)tileset->palettes) + (NUM_PALS_IN_PRIMARY * 16), destOffset, size);
            nullsub_3(destOffset, size >> 1);
        }
        else
        {
            gPaletteOverrides[2] = tileset->paletteOverrides;
            LoadCompressedPaletteDayNight((u32*)tileset->palettes, destOffset, size);
            nullsub_3(destOffset, size >> 1);
        }
    }
}

void CopyPrimaryTilesetToVram(struct MapLayout const *mapLayout)
{
    CopyTilesetToVram(mapLayout->primaryTileset, NUM_TILES_IN_PRIMARY, 0);
}

void CopySecondaryTilesetToVram(struct MapLayout const *mapLayout)
{
    CopyTilesetToVram(mapLayout->secondaryTileset, NUM_TILES_TOTAL - NUM_TILES_IN_PRIMARY, NUM_TILES_IN_PRIMARY);
}

void CopySecondaryTilesetToVramUsingHeap(struct MapLayout const *mapLayout)
{
    CopyTilesetToVramUsingHeap(mapLayout->secondaryTileset, NUM_TILES_TOTAL - NUM_TILES_IN_PRIMARY, NUM_TILES_IN_PRIMARY);
}

static void LoadPrimaryTilesetPalette(struct MapLayout const *mapLayout)
{
    LoadTilesetPalette(mapLayout->primaryTileset, 0, NUM_PALS_IN_PRIMARY * 16 * 2);
}

void LoadSecondaryTilesetPalette(struct MapLayout const *mapLayout)
{
    LoadTilesetPalette(mapLayout->secondaryTileset, NUM_PALS_IN_PRIMARY * 16, (NUM_PALS_TOTAL - NUM_PALS_IN_PRIMARY) * 16 * 2);
}

void CopyMapTilesetsToVram(struct MapLayout const *mapLayout)
{
    if (mapLayout)
    {
        CopyTilesetToVramUsingHeap(mapLayout->primaryTileset, NUM_TILES_IN_PRIMARY, 0);
        CopyTilesetToVramUsingHeap(mapLayout->secondaryTileset, NUM_TILES_TOTAL - NUM_TILES_IN_PRIMARY, NUM_TILES_IN_PRIMARY);
    }
}

void LoadMapTilesetPalettes(struct MapLayout const *mapLayout)
{
    if (mapLayout)
    {
        LoadPrimaryTilesetPalette(mapLayout);
        LoadSecondaryTilesetPalette(mapLayout);
    }
}
