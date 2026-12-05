// Host-side checks for the generated Crystal wild data and selection rules.
// Build and run from the repo root:
//   gcc -std=gnu11 -Wall -Wno-missing-braces -iquote include -iquote gflib
//       -o /tmp/test_crystal_wild porting/crystal_wild/test_crystal_wild.c && /tmp/test_crystal_wild
#include <stdio.h>
#include <stdint.h>
#include <string.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef int16_t s16;
typedef uint32_t u32;
typedef u8 bool8;
#define TRUE 1
#define FALSE 0
#define GUARD_GBA_TYPES_H // crystal_headbutt_rules.h includes gba/types.h

#include "constants/maps.h"
#include "crystal_water_fishing.h"
#include "crystal_headbutt_rules.h"
const struct CrystalHeadbuttTreeMapping gCrystalHeadbuttTreeMappings[] = {{0xFF, 0xFF, 0, 0, 0, 0}};
const u16 gCrystalHeadbuttTreeMappingCount = 1;
#include "crystal_treemon_data.h"

static int sFailures;
#define CHECK(cond, ...) do { if (!(cond)) { sFailures++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static const u8 sCumulative[] = {30, 60, 80, 90, 95, 99, 100};
static u8 GrassSlot(u8 sample) // mirrors ChooseCrystalGrassSlot for one accepted byte
{
    u8 slot;
    for (slot = 0; slot < CRYSTAL_GRASS_SLOTS - 1; slot++)
        if (sample < sCumulative[slot])
            break;
    return slot;
}

static const struct CrystalGrassMap *FindGrass(const struct CrystalGrassMap *t, u16 mapId)
{
    for (; t->group != 0xFF; t++)
        if (t->group == (mapId >> 8) && t->number == (mapId & 0xFF))
            return t;
    return NULL;
}

int main(void)
{
    int i, j, counts[7] = {0}, n;
    const struct CrystalGrassMap *g;

    // Grass slot odds: 30/30/20/10/5/4/1 out of 100 accepted bytes.
    for (i = 0; i < 100; i++)
        counts[GrassSlot(i)]++;
    CHECK(counts[0] == 30 && counts[1] == 30 && counts[2] == 20 && counts[3] == 10
       && counts[4] == 5 && counts[5] == 4 && counts[6] == 1, "grass slot odds");

    // Existing maps resolve through the legacy ids.
    g = FindGrass(sCrystalGrassMaps, MAP_ROUTE29);
    CHECK(g && g->rates[0] == 25 && g->mons[0][0].species == SPECIES_PIDGEY && g->mons[0][0].level == 2,
          "Route 29 morning slot 0 should be Pidgey L2");
    CHECK(g && g->mons[2][0].species == SPECIES_HOOTHOOT, "Route 29 night slot 0 should be Hoothoot");
    g = FindGrass(sCrystalGrassMaps, MAP_ILEX_FOREST);
    CHECK(g && (g->flags & CRYSTAL_GRASS_CAVE), "Ilex Forest is CAVE environment");
    g = FindGrass(sCrystalSwarmGrassMaps, MAP_DARK_CAVE_SOUTH);
    CHECK(g && g->swarm == CRYSTAL_SWARM_DUNSPARCE && g->rates[1] == 10, "Dunsparce swarm in Dark Cave at 4%%");
    g = FindGrass(sCrystalSwarmGrassMaps, MAP_ROUTE35);
    CHECK(g && g->swarm == CRYSTAL_SWARM_YANMA && g->mons[0][2].species == SPECIES_YANMA, "Yanma swarm on Route 35");

    for (n = 0, g = sCrystalGrassMaps; g->group != 0xFF; g++, n++)
        for (i = 0; i < 3; i++)
            for (j = 0; j < 7; j++)
                CHECK(g->mons[i][j].species != SPECIES_NONE && g->mons[i][j].level > 0, "grass row %d", n);
    printf("grass maps attached now: %d\n", n);

    // Fishing groups: 13 groups, thresholds ascending and ending at 255.
    CHECK(sizeof(sCrystalFishingGroups) / sizeof(sCrystalFishingGroups[0]) == 13, "13 fish groups");
    for (i = 0; i < 13; i++)
    {
        const struct CrystalFishingGroup *fg = &sCrystalFishingGroups[i];
        CHECK(fg->id == i + 1 && fg->biteThreshold == 128, "group %d header", i);
        for (j = 0; j < 3; j++)
        {
            int k, last = -1;
            for (k = 0; k < fg->rods[j].count; k++)
            {
                CHECK(fg->rods[j].slots[k].threshold > last, "group %d rod %d ascending", i, j);
                last = fg->rods[j].slots[k].threshold;
                CHECK(fg->rods[j].slots[k].periods[0].species && fg->rods[j].slots[k].periods[1].species, "species");
            }
            CHECK(last == 255, "group %d rod %d ends at 255", i, j);
        }
    }
    // Time-based fishing: Shore Good Rod top slot is Corsola by day, Staryu at night.
    {
        struct CrystalWaterMon mon;
        CHECK(CrystalFishingMonForByte(CRYSTAL_FISHGROUP_SHORE, 1, 12, 255, &mon) && mon.species == SPECIES_CORSOLA, "day Corsola");
        CHECK(CrystalFishingMonForByte(CRYSTAL_FISHGROUP_SHORE, 1, 20, 255, &mon) && mon.species == SPECIES_STARYU, "night Staryu");
    }
    // Swarm group swaps.
    {
        struct CrystalWaterMap q = {0, 0, CRYSTAL_FISHGROUP_QWILFISH, 0};
        struct CrystalWaterMap r = {0, 0, CRYSTAL_FISHGROUP_REMORAID, 0};
        CHECK(CrystalFishingGroupForState(&q, TRUE, CRYSTAL_FISHSWARM_QWILFISH) == CRYSTAL_FISHGROUP_QWILFISH_SWARM, "qwilfish swarm");
        CHECK(CrystalFishingGroupForState(&r, TRUE, CRYSTAL_FISHSWARM_REMORAID) == CRYSTAL_FISHGROUP_REMORAID_SWARM, "remoraid swarm");
        CHECK(CrystalFishingGroupForState(&r, TRUE, CRYSTAL_FISHSWARM_QWILFISH) == CRYSTAL_FISHGROUP_REMORAID, "no cross swarm");
    }
    CHECK(CrystalWaterMapData(MAP_GROUP(ROUTE32), MAP_NUM(ROUTE32))->fishGroup == CRYSTAL_FISHGROUP_QWILFISH, "Route 32 Qwilfish group");

    // Headbutt and Rock Smash.
    {
        struct CrystalHeadbuttMon mon;
        int krabby = 0, shuckle = 0;
        for (i = 0; i < 100; i++)
        {
            CHECK(CrystalHeadbuttSelect(CRYSTAL_HEADBUTT_SET_ROCK, FALSE, i, &mon), "rock roll %d", i);
            krabby += mon.species == SPECIES_KRABBY;
            shuckle += mon.species == SPECIES_SHUCKLE;
        }
        CHECK(krabby == 90 && shuckle == 10 && mon.level == 15, "rock 90/10 at L15");
        CHECK(CrystalHeadbuttMapSet(MAP_GROUP(ILEX_FOREST), MAP_NUM(ILEX_FOREST)) == CRYSTAL_HEADBUTT_SET_FOREST, "Ilex forest set");
        CHECK(CrystalHeadbuttMapSet(MAP_GROUP(ROUTE32), MAP_NUM(ROUTE32)) == CRYSTAL_HEADBUTT_SET_KANTO, "Route 32 Kanto set");
        CHECK(CrystalHeadbuttMapSet(MAP_GROUP(VIOLET_CITY), MAP_NUM(VIOLET_CITY)) == CRYSTAL_HEADBUTT_SET_NONE, "Violet none");
        CHECK(CrystalHeadbuttSelect(CRYSTAL_HEADBUTT_SET_FOREST, TRUE, 99, &mon) && mon.species == SPECIES_KAKUNA, "forest rare last");
        CHECK(CrystalHeadbuttSelect(CRYSTAL_HEADBUTT_SET_CANYON, FALSE, 0, &mon) && mon.species == SPECIES_SPEAROW, "canyon");
    }

    // Bug Catching Contest weights add to 100.
    {
        int total = 0;
        for (i = 0; sCrystalContestMons[i].weight != 0xFF; i++)
            total += sCrystalContestMons[i].weight;
        CHECK(total == 100 && i == 10, "contest weights %d over %d mons", total, i);
        CHECK(sCrystalContestMons[8].species == SPECIES_SCYTHER && sCrystalContestMons[8].minLevel == 13, "Scyther 13-14");
    }

    if (sFailures)
        printf("%d check(s) failed\n", sFailures);
    else
        printf("all checks passed\n");
    return sFailures != 0;
}
