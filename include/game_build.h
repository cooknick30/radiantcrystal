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

#define GET_VER_MAJOR(x)    (((x) & 0xFF000000) >> 24)
#define GET_VER_MINOR(x)    (((x) & 0xFF0000) >> 16)
#define GET_VER_PATCH(x)    ((x) & 0xFFFF)

void SetBuildNumber(void);
bool32 CheckBuildNumber(void);
bool32 CheckSaveBlockMagic(void);
u8 *GetGameVersionString(u8 *str);
u8 *GetSaveVersionString(u8 *str);

#endif // GUARD_GAME_BUILD_H
