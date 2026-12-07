#ifndef GUARD_WILD_ENCOUNTER_H
#define GUARD_WILD_ENCOUNTER_H

#include "constants/day_night.h"

#define LAND_WILD_COUNT     12
#define WATER_WILD_COUNT    5
#define ROCK_WILD_COUNT     5
#define FISH_WILD_COUNT     10

struct WildPokemon
{
    u8 minLevel;
    u8 maxLevel;
    u16 species;
};

struct WildPokemonInfo
{
    u8 encounterRate;
    const struct WildPokemon *wildPokemon[TIMES_OF_DAY_COUNT];
};

struct WildPokemonHeader
{
    u8 mapGroup;
    u8 mapNum;
    const struct WildPokemonInfo *landMonsInfo;
    const struct WildPokemonInfo *waterMonsInfo;
    const struct WildPokemonInfo *rockSmashMonsInfo;
    const struct WildPokemonInfo *fishingMonsInfo;
    const struct WildPokemonInfo *headbuttMonsInfo;
};

extern const struct WildPokemonHeader gWildMonHeaders[];

void DisableWildEncounters(bool8 disabled);
bool8 StandardWildEncounter(u16 currMetaTileBehavior, u16 previousMetaTileBehavior);
bool8 CrystalIsWhitneyLandMap(void);
bool8 CrystalMapIsNest(u8 group, u8 number, u16 species);
void CrystalForEachNest(u16 species, void (*mark)(u16 group, u16 number));
bool8 CrystalMapHasEncounterData(u8 group, u8 number);
void ScrSpecial_RockSmashWildEncounter(void);
bool8 SweetScentWildEncounter(void);
bool8 DoesCurrentMapHaveFishingMons(void);
void FishingWildEncounter(u8 rod);
bool8 CrystalFishingMapIsScoped(void);
#define CRYSTAL_FISHING_RESULT_BITE 2
u8 CrystalPrepareFishingEncounter(u8 rod);
u16 GetLocalWildMon(bool8 *isWaterMon);
u16 GetLocalWaterMon(void);
bool8 UpdateRepelCounter(void);

// VAR_REPEL_STEP_COUNT holds the steps left in its low byte and which Repel
// is active (1 Repel, 2 Super Repel, 3 Max Repel, 0 unknown) in its high
// byte, so the wore-off prompt can offer the same kind again. It is zero
// whenever no Repel is active.
#define REPEL_STEPS(var)        ((var) & 0xFF)
#define REPEL_KIND(var)         ((var) >> 8)
#define REPEL_VAR(kind, steps)  (((kind) << 8) | ((steps) & 0xFF))
u16 RepelKindFromItem(u16 itemId);
void UseRepelFromField(void);
u16 GetMapWildMonFromIndex(u8, u8, u8);
u8 ChooseWildMonIndex_Land(void);
u8 ChooseWildMonLevelWithAbility(const struct WildPokemon *wildPokemon, bool8 useAbility);
u8 GetUnownLetterByPersonalityLoByte(u32 personality);
void Debug_StartWildBattle(u16 species, u8 level, u32 flags, bool8 forceShiny);
void Debug_StartWildBattleWithMoves(u16 species, u8 level, u32 flags, bool8 forceShiny, u16 move1, u16 move2, u16 move3, u16 move4);

#endif // GUARD_WILD_ENCOUNTER_H
