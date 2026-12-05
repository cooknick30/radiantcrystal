#include "global.h"
#include "game_build.h"
#include "string_util.h"
#include "text.h"
#include "item.h"

void SetBuildNumber(void)
{
    gSaveBlock1Ptr->gameBuild = GAME_BUILD;
    gSaveBlock1Ptr->saveBlockMagic = SAVE_BLOCK_MAGIC;
    CrystalTryMigrateBag();
}

bool32 CheckBuildNumber(void)
{
    // only check most significant versions - patch can be changed arbitrarily
    return (gSaveBlock1Ptr->gameBuild & 0xFFFF0000) == (GAME_BUILD & 0xFFFF0000);
}

bool32 CheckSaveBlockMagic(void)
{
    return gSaveBlock1Ptr->saveBlockMagic == SAVE_BLOCK_MAGIC;
}

static u8 *GetVersionString(u8 *str, u32 version)
{
    u8 major = GET_VER_MAJOR(version);
    u8 minor = GET_VER_MINOR(version);
    u16 patch = GET_VER_PATCH(version);

    *(str++) = CHAR_v;
    str = ConvertIntToDecimalStringN(str, major, STR_CONV_MODE_LEFT_ALIGN, 3);
    *(str++) = CHAR_PERIOD;
    str = ConvertIntToDecimalStringN(str, minor, STR_CONV_MODE_LEFT_ALIGN, 3);
    *(str++) = CHAR_PERIOD;
    str = ConvertIntToDecimalStringN(str, patch, STR_CONV_MODE_LEFT_ALIGN, 4);

    return str;
}

u8 *GetGameVersionString(u8 *str)
{
    return GetVersionString(str, GAME_BUILD);
}

u8 *GetSaveVersionString(u8 *str)
{
    return GetVersionString(str, gSaveBlock1Ptr->gameBuild);
}
