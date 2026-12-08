#ifndef GUARD_GAME_BUILD_H
#define GUARD_GAME_BUILD_H

// 8 bits major, 8 bits minor, 16 bits patch (cannot go beyond 999)
// Crystal Recolored demo 0.1: five 16-bit stat-experience fields.
// This save interpretation is incompatible with the old GBA foundation.
#define GAME_VER_MAJOR      0
#define GAME_VER_MINOR      1
#define GAME_VER_PATCH      4
#define GAME_BUILD          ((GAME_VER_MAJOR << 24) | (GAME_VER_MINOR << 16) | GAME_VER_PATCH)

// byteswapped CRD1; do not reinterpret old Emerald EV bytes as Crystal statEXP.
#define SAVE_BLOCK_MAGIC    0x31445243

// Save format. A player's save has to keep working across every update, so:
//  - never move, resize or reorder anything in SaveBlock1, SaveBlock2 or
//    PokemonStorage (game_build.c fails the build if their sizes change);
//    new data goes into a filler/unused field or an audited unused flag/var;
//  - never renumber a map, flag, var, item or species that a save can hold;
//  - when an update has to change what saved data means (moving a flag, say),
//    bump SAVE_FORMAT_VERSION and add a step to MigrateSaveData that converts
//    a save from the format before it. Steps run in order on CONTINUE, so a
//    save from any older release reaches the current format.
// porting/save_compat checks saves made by earlier releases on every build.
//   0: saves made before versioning (up to v0.1.4 builds of 2026-12-06)
//   1: FLAG_FORCED_CALL_ELM_SS_TICKET, FLAG_AUTO_RUN and
//      FLAG_CRYSTAL_DECO_INITIALIZED moved off the phone's flags 0x20-0x22
//   2: the Celadon Mansion moved to FireRed's floor plans; a save made inside
//      it re-enters the floor by a warp on CONTINUE
// Map art may change freely, a map's floor plan may not: a saved x,y and the
// saved people would land on different squares, so a migration step sends
// a save made in a rebuilt map back in through one of its warps.
// Map art may change freely: CONTINUE never restores the saved map view
// (InitMapFromSavedGame in fieldmap.c), it always draws the map as built.
#define SAVE_FORMAT_VERSION 2

#define GET_VER_MAJOR(x)    (((x) & 0xFF000000) >> 24)
#define GET_VER_MINOR(x)    (((x) & 0xFF0000) >> 16)
#define GET_VER_PATCH(x)    ((x) & 0xFFFF)

void SetBuildNumber(void);
bool32 CheckBuildNumber(void);
bool32 CheckSaveBlockMagic(void);
void MigrateSaveData(void);
u8 *GetGameVersionString(u8 *str);
u8 *GetSaveVersionString(u8 *str);

#endif // GUARD_GAME_BUILD_H
