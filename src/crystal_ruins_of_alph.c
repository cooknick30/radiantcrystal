// Crystal's Ruins of Alph specials (porting/crystal_port): the sliding panel
// puzzles (the engine's ruins_of_alph_puzzle.c), the hidden chamber walls
// (engine/events/unown_walls.asm) and the Unown caught count (wUnownDex).
#include "global.h"
#include "crystal_ruins_of_alph.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "ruins_of_alph_puzzle.h"
#include "wild_encounter.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/species.h"

#define NUM_CRYSTAL_UNOWN 26

// Crystal's UNOWNPUZZLE_* -> the engine's puzzle ids (kabuto, aerodactyl, omanyte, ho-oh)
static const u8 sCrystalToEnginePuzzle[] = {0, 2, 1, 3};

// special UnownPuzzle: VAR_RESULT holds Crystal's UNOWNPUZZLE_* and gets TRUE
// when the picture was completed. The script waits with waitstate.
void Crystal_UnownPuzzle(void)
{
    gSpecialVar_0x8004 = sCrystalToEnginePuzzle[gSpecialVar_Result & 3];
    DoRuinsOfAlphPuzzle();
}

// special HoOhChamber: the wall opens if Ho-Oh leads the party.
void Crystal_HoOhChamber(void)
{
    if (GetMonData(&gPlayerParty[0], MON_DATA_SPECIES2) == SPECIES_HO_OH)
        FlagSet(FLAG_WALL_OPENED_IN_HO_OH_CHAMBER);
}

// special OmanyteChamber: the wall opens if a Water Stone is in the bag or
// held by a party Pokémon.
void Crystal_OmanyteChamber(void)
{
    int i;

    if (FlagGet(FLAG_WALL_OPENED_IN_OMANYTE_CHAMBER))
        return;
    if (CheckBagHasItem(ITEM_WATER_STONE, 1))
    {
        FlagSet(FLAG_WALL_OPENED_IN_OMANYTE_CHAMBER);
        return;
    }
    for (i = 0; i < CalculatePlayerPartyCount(); i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM) == ITEM_WATER_STONE)
        {
            FlagSet(FLAG_WALL_OPENED_IN_OMANYTE_CHAMBER);
            return;
        }
    }
}

static bool8 OnMap(u8 group, u8 num)
{
    return gSaveBlock1Ptr->location.mapGroup == group && gSaveBlock1Ptr->location.mapNum == num;
}

// SpecialAerodactylChamber: Flash used in the Aerodactyl chamber opens its wall.
bool8 Crystal_TryAerodactylChamberFlash(void)
{
    if (!OnMap(MAP_GROUP(RUINS_OF_ALPH_AERODACTYL_CHAMBER), MAP_NUM(RUINS_OF_ALPH_AERODACTYL_CHAMBER)))
        return FALSE;
    // The map's CheckWallScene runs once the party menu closes (ON_RESUME).
    FlagSet(FLAG_WALL_OPENED_IN_AERODACTYL_CHAMBER);
    return TRUE;
}

// SpecialKabutoChamber: an Escape Rope used in the Kabuto chamber opens its wall.
void Crystal_TryKabutoChamberEscapeRope(void)
{
    if (OnMap(MAP_GROUP(RUINS_OF_ALPH_KABUTO_CHAMBER), MAP_NUM(RUINS_OF_ALPH_KABUTO_CHAMBER)))
        FlagSet(FLAG_WALL_OPENED_IN_KABUTO_CHAMBER);
}

// UpdateUnownDex: remember each Unown form the player catches.
void Crystal_RecordCaughtUnown(struct Pokemon *mon)
{
    u8 letter;
    u16 *var;

    if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_UNOWN)
        return;
    letter = GetUnownLetterByPersonalityLoByte(GetMonData(mon, MON_DATA_PERSONALITY));
    if (letter >= NUM_CRYSTAL_UNOWN)
        return;
    var = GetVarPointer(letter < 16 ? VAR_CRYSTAL_UNOWN_DEX_1 : VAR_CRYSTAL_UNOWN_DEX_2);
    *var |= 1 << (letter % 16);
}

// readvar VAR_UNOWNCOUNT
u16 Crystal_GetUnownCount(void)
{
    u32 bits = VarGet(VAR_CRYSTAL_UNOWN_DEX_1) | ((u32)VarGet(VAR_CRYSTAL_UNOWN_DEX_2) << 16);
    u16 count = 0;

    while (bits)
    {
        count += bits & 1;
        bits >>= 1;
    }
    return count;
}
