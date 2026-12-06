// Crystal's Bug-Catching Contest specials (porting/crystal_port), as thin
// wrappers around the engine's contest in bug_catching_contest.c. The
// converted gatehouse and park scripts keep Crystal's flow and call these;
// the contest itself (park balls, timer, wild encounters, judging) is the
// engine's.
#include "global.h"
#include "bug_catching_contest.h"
#include "event_data.h"
#include "frontier_util.h"
#include "load_save.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "string_util.h"
#include "rtc.h"
#include "constants/flags.h"
#include "constants/frontier_util.h"
#include "constants/species.h"
#include "constants/vars.h"

#define CRYSTAL_NUM_BUG_CONTESTANTS 10
#define BUG_CONTEST_MINUTES 20

// Crystal's BUGCONTEST_* results for CheckPartyFullAfterContest
#define BUGCONTEST_CAUGHT_MON 0
#define BUGCONTEST_BOXED_MON  1
#define BUGCONTEST_NO_CATCH   2

extern u32 gBugCatchingContestStartSeconds;
void GiveCaughtBugCatchingContestMon(void);

// special CheckFirstMonIsEgg: also puts the first Pokémon's species name in
// STR_VAR_1 for "You'll have to use <MON>, the first #MON in your party."
u16 Crystal_CheckFirstMonIsEgg(void)
{
    GetSpeciesName(gStringVar1, GetMonData(&gPlayerParty[0], MON_DATA_SPECIES));
    return GetMonData(&gPlayerParty[0], MON_DATA_IS_EGG) ? TRUE : FALSE;
}

// special ContestDropOffMons: 1 if the first Pokémon has fainted, otherwise
// the rest of the party stays with the officer until ContestReturnMons.
u16 Crystal_ContestDropOffMons(void)
{
    int i;

    if (GetMonData(&gPlayerParty[0], MON_DATA_HP) == 0)
        return 1;
    SavePlayerParty();
    for (i = 1; i < PARTY_SIZE; i++)
        ZeroMonData(&gPlayerParty[i]);
    CalculatePlayerPartyCount();
    // The engine writes the contest Pokémon back over slot 1 when it restores the party.
    for (i = 0; i < MAX_FRONTIER_PARTY_SIZE; i++)
        gSaveBlock2Ptr->frontier.selectedPartyMons[i] = 0;
    gSaveBlock2Ptr->frontier.selectedPartyMons[0] = 1;
    FlagSet(FLAG_LEFT_MONS_WITH_CONTEST_OFFICER);
    return 0;
}

// special GiveParkBalls: starts the engine's contest (20 Park Balls, timer, rivals).
void Crystal_GiveParkBalls(void)
{
    FlagSet(FLAG_DAILY_BUG_CATCHING_CONTEST);
    FlagSet(FLAG_IN_BUG_CATCHING_CONTEST);
    VarSet(VAR_BUG_CATCHING_CONTEST_STATE, 1);
    EnterBugCatchingContest();
    FlagSet(FLAG_ENGINE_BUG_CONTEST_TIMER);
}

// special SelectRandomBugContestContestants: 5 of the 10 contestants take part;
// the event flags of the other 5 hide them in the park and at the ceremony.
void Crystal_SelectRandomBugContestContestants(void)
{
    int i, chosen;
    u8 inContest[5];

    for (i = 0; i < CRYSTAL_NUM_BUG_CONTESTANTS; i++)
        FlagClear(FLAG_BUG_CATCHING_CONTESTANT_1A + i);
    for (chosen = 0; chosen < 5;)
    {
        i = Random() % CRYSTAL_NUM_BUG_CONTESTANTS;
        if (!FlagGet(FLAG_BUG_CATCHING_CONTESTANT_1A + i))
        {
            FlagSet(FLAG_BUG_CATCHING_CONTESTANT_1A + i);
            chosen++;
        }
    }
    for (i = 0, chosen = 0; i < CRYSTAL_NUM_BUG_CONTESTANTS; i++)
    {
        if (!FlagGet(FLAG_BUG_CATCHING_CONTESTANT_1A + i))
            inContest[chosen++] = i;
    }
    SetBugCatchingContestNPCsByCrystalIndex(inContest);
}

// readvar VAR_CONTESTMINUTES
u16 Crystal_GetContestMinutes(void)
{
    s32 left;

    RtcCalcLocalTime();
    left = BUG_CONTEST_MINUTES * 60 - (s32)(GetTotalSeconds(&gLocalTime) - gBugCatchingContestStartSeconds);
    if (left <= 0)
        return 0;
    return left / 60;
}

// readvar VAR_BOXSPACE: free slots in the current PC box
u16 Crystal_GetBoxSpace(void)
{
    u8 box = StorageGetCurrentBox();
    u16 free = 0;
    int i;

    for (i = 0; i < IN_BOX_COUNT; i++)
    {
        if (GetBoxMonDataAt(box, i, MON_DATA_SPECIES) == SPECIES_NONE)
            free++;
    }
    return free;
}

// special ContestReturnMons
void Crystal_ContestReturnMons(void)
{
    if (FlagGet(FLAG_LEFT_MONS_WITH_CONTEST_OFFICER))
    {
        gSpecialVar_0x8004 = FRONTIER_UTIL_FUNC_SAVE_PARTY;
        CallFrontierUtilFunc();
        LoadPlayerParty();
        FlagClear(FLAG_LEFT_MONS_WITH_CONTEST_OFFICER);
    }
}

// special CheckPartyFullAfterContest: gives the caught Pokémon and ends the contest.
u16 Crystal_CheckPartyFullAfterContest(void)
{
    u16 result;

    GiveCaughtBugCatchingContestMon();
    switch (gSpecialVar_Result)
    {
    case MON_GIVEN_TO_PARTY:
        result = BUGCONTEST_CAUGHT_MON;
        break;
    case MON_GIVEN_TO_PC:
        result = BUGCONTEST_BOXED_MON;
        break;
    default:
        result = BUGCONTEST_NO_CATCH;
        break;
    }
    EndBugCatchingContest();
    VarSet(VAR_BUG_CATCHING_CONTEST_STATE, 0);
    FlagClear(FLAG_IN_BUG_CATCHING_CONTEST);
    FlagClear(FLAG_ENGINE_BUG_CONTEST_TIMER);
    return result;
}
