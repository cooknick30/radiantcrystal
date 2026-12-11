// Phone calls and rematches for the Crystal phone trainers beyond the first
// seven (src/crystal_phone.c). Rematch ladders come from the original map
// scripts (src/data/crystal_phone_rematches.h); the dialogue is new.
#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "crystal_phone.h"
#include "data.h"
#include "event_data.h"
#include "item.h"
#include "phone_contact.h"
#include "pokemon.h"
#include "random.h"
#include "string_util.h"
#include "trainer_see.h"
#include "constants/battle_setup.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/trainers.h"

#define CRYSTAL_PHONE_EXT_NO_MAP 0xFFFF

struct CrystalPhoneRematchContact
{
    u8 contact;
    u16 trainers[5];
    u16 gates[4];
    u8 tiers;
    u16 map;
    const u8 place[16];
};

#include "data/crystal_phone_rematches.h"

// Gifts, as in the original phone and map scripts.
//  - Found items (Jose, Alan, Dana, Tully, Tiffany, Wilton): a call says they
//    picked something up; talking to them hands it over.
//  - Rematch prizes (Huey, Vance, Parry, Erin): once, after winning their last
//    rematch; kept for the next talk if the bag is full.
struct CrystalPhoneRematchGift
{
    u16 item;       // ITEM_NONE: no gift. Wilton's is drawn when he finds it.
    u16 hasFlag;    // waiting to be handed over
    u16 gaveFlag;   // given at least once (found items get rarer; prizes stop)
    bool8 prize;
};

static const struct CrystalPhoneRematchGift sGifts[CRYSTAL_PHONE_EXT_COUNT] = {
    [CRYSTAL_PHONE_EXT_HUEY]    = {ITEM_PROTEIN,      FLAG_HUEY_PROTEIN,                 FLAG_GOT_PROTEIN_FROM_HUEY, TRUE},
    [CRYSTAL_PHONE_EXT_VANCE]   = {ITEM_CARBOS,       FLAG_VANCE_CARBOS,                 FLAG_GOT_CARBOS_FROM_VANCE, TRUE},
    [CRYSTAL_PHONE_EXT_PARRY]   = {ITEM_IRON,         FLAG_PARRY_IRON,                   FLAG_GOT_IRON_FROM_PARRY, TRUE},
    [CRYSTAL_PHONE_EXT_ERIN]    = {ITEM_CALCIUM,      FLAG_ERIN_CALCIUM,                 FLAG_GOT_CALCIUM_FROM_ERIN, TRUE},
    [CRYSTAL_PHONE_EXT_JOSE]    = {ITEM_STAR_PIECE,   FLAG_ENGINE_JOSE_HAS_STAR_PIECE,   0, FALSE},
    [CRYSTAL_PHONE_EXT_ALAN]    = {ITEM_FIRE_STONE,   FLAG_ENGINE_ALAN_HAS_FIRE_STONE,   FLAG_ALAN_GAVE_FIRE_STONE, FALSE},
    [CRYSTAL_PHONE_EXT_DANA]    = {ITEM_THUNDERSTONE, FLAG_ENGINE_DANA_HAS_THUNDERSTONE, FLAG_DANA_GAVE_THUNDERSTONE, FALSE},
    [CRYSTAL_PHONE_EXT_TULLY]   = {ITEM_WATER_STONE,  FLAG_ENGINE_TULLY_HAS_WATER_STONE, FLAG_TULLY_GAVE_WATER_STONE, FALSE},
    [CRYSTAL_PHONE_EXT_TIFFANY] = {ITEM_PINK_BOW,     FLAG_ENGINE_TIFFANY_HAS_PINK_BOW,  FLAG_TIFFANY_GAVE_PINK_BOW, FALSE},
    [CRYSTAL_PHONE_EXT_WILTON]  = {ITEM_POKE_BALL,    FLAG_ENGINE_WILTON_HAS_ITEM,       0, FALSE},
};

static const u8 sText_FoundItem[] = _("I found something you might like.\nCome and get it on {STR_VAR_3}!");
static const u8 sText_ComeGetItem[] = _("I still have that item for you.\nCome see me on {STR_VAR_3}!");
static const u8 sText_NpcGift[] = _("Here's the item I told you about.\nTake it!");
static const u8 sText_NpcPrize[] = _("You beat me again! I want you\nto have this.");
static const u8 sText_NpcGiftBagFull[] = _("Oh, your BAG is full. I'll hold\non to it for you.");

static bool8 HasGiftWaiting(u8 i)
{
    return sGifts[i].item != ITEM_NONE && FlagGet(sGifts[i].hasFlag);
}

// Which item is waiting. Wilton's ball was drawn when he found it.
static u16 WaitingGiftItem(u8 i)
{
    if (i == CRYSTAL_PHONE_EXT_WILTON)
    {
        if (FlagGet(FLAG_WILTON_HAS_ULTRA_BALL))
            return ITEM_ULTRA_BALL;
        if (FlagGet(FLAG_WILTON_HAS_GREAT_BALL))
            return ITEM_GREAT_BALL;
        return ITEM_POKE_BALL;
    }
    return sGifts[i].item;
}

// An incoming call when no rematch was arranged: Crystal rolls 1 in 2 for a found
// item the first time and 1 in 11 once the trainer has given it before; Jose and
// Wilton always 1 in 2. Wilton's ball: 1 in 5 Ultra, else 1 in 3 Great, else Poké.
static bool8 TryFindGift(u8 i)
{
    const struct CrystalPhoneRematchGift *g = &sGifts[i];

    if (g->item == ITEM_NONE || g->prize || FlagGet(g->hasFlag))
        return FALSE;
    if ((Random() % ((g->gaveFlag != 0 && FlagGet(g->gaveFlag)) ? 11 : 2)) != 0)
        return FALSE;
    FlagSet(g->hasFlag);
    if (i == CRYSTAL_PHONE_EXT_WILTON)
    {
        FlagClear(FLAG_WILTON_HAS_ULTRA_BALL);
        FlagClear(FLAG_WILTON_HAS_GREAT_BALL);
        FlagClear(FLAG_WILTON_HAS_POKE_BALL);
        if ((Random() % 5) == 0)
            FlagSet(FLAG_WILTON_HAS_ULTRA_BALL);
        else if ((Random() % 3) == 0)
            FlagSet(FLAG_WILTON_HAS_GREAT_BALL);
        else
            FlagSet(FLAG_WILTON_HAS_POKE_BALL);
    }
    return TRUE;
}

// Arnie's calls start the Route 35 Yanma swarm. The swarm itself lives with
// the wild-encounter port (crystal_phone.c there); these weak stand-ins keep
// the build working until it is merged, and the call only talks meanwhile.
asm(".weak CrystalPhoneActivateYanmaSwarm");
asm(".weak CrystalPhoneYanmaSwarmActive");
void CrystalPhoneActivateYanmaSwarm(void)
{
}

bool8 CrystalPhoneYanmaSwarmActive(void)
{
    return FALSE;
}

// One nibble per contact: bits 0-2 the fight count, bit 3 ready to battle.
static const u16 sStateVars[] = {
    VAR_CRYSTAL_PHONE_EXT_0, VAR_CRYSTAL_PHONE_EXT_1, VAR_CRYSTAL_PHONE_EXT_2,
    VAR_CRYSTAL_PHONE_EXT_3, VAR_CRYSTAL_PHONE_EXT_4,
};

static const u8 sText_Hello[] = _("Hi, it's {STR_VAR_1}!\nHow's your training going?");
static const u8 sText_ChatMon[] = _("My {STR_VAR_2} keeps getting\nstronger. You'll see!");
static const u8 sText_ChatGeneric[] = _("Nothing new here, really.\nJust wanted to say hi!");
static const u8 sText_WantBattle[] = _("I've been practicing a lot.\nWant a rematch?");
static const u8 sText_WhereToMeet[] = _("I'll wait for you on\n{STR_VAR_3}. Don't keep me waiting!");
static const u8 sText_Reminder[] = _("Hey, I'm still waiting on\n{STR_VAR_3} for our battle!");
static const u8 sText_Bye[] = _("Talk to you later!");
static const u8 sText_YanmaSwarm[] = _("Guess what? There are YANMA\nall over ROUTE 35 today!");

static const u8 sText_NpcAsk[] = _("You're pretty good! Want my number?\nI'll call when I'm ready to battle.");
static const u8 sText_NpcAccepted[] = _("Let's battle again sometime!");
static const u8 sText_NpcDeclined[] = _("Oh, OK. Maybe next time.");
static const u8 sText_NpcFull[] = _("Your phone is full! Make some room\nand ask me again.");
static const u8 sText_NpcRegistered[] = _("Registered {STR_VAR_1}'s number.");
static const u8 sText_NpcRematch[] = _("There you are! I've been waiting.\nLet's battle!");
static const u8 sText_NpcBeaten[] = _("You're still too strong for me!");

static EWRAM_DATA u8 sCall = 0;
static EWRAM_DATA u8 sCallStep = 0;
static EWRAM_DATA const u8 *sCallLines[4] = {NULL};
static EWRAM_DATA const u8 *sCallMessage = NULL;
static EWRAM_DATA u8 sNpc = 0;
static EWRAM_DATA u8 sNpcTier = 0;
static EWRAM_DATA bool8 sRematchRunning = FALSE;
static EWRAM_DATA u8 sBattleParams[9] = {0};

static u8 ExtIndex(u16 contact)
{
    u8 i;
    for (i = 0; i < CRYSTAL_PHONE_EXT_COUNT; i++)
        if (sCrystalPhoneRematchContacts[i].contact == contact)
            return i;
    return CRYSTAL_PHONE_EXT_COUNT;
}

// Also covers the gift-only callers of crystal_phone_gift.c, which share
// the call plumbing below.
bool8 CrystalPhoneIsRematchContact(u16 contact)
{
    return ExtIndex(contact) < CRYSTAL_PHONE_EXT_COUNT
        || CrystalPhoneGiftIndex(contact) < CRYSTAL_PHONE_GIFT_COUNT;
}

u16 CrystalPhoneRematchDisplayTrainer(u16 contact)
{
    u8 i = ExtIndex(contact);
    if (i >= CRYSTAL_PHONE_EXT_COUNT)
    {
        i = CrystalPhoneGiftIndex(contact);
        return i < CRYSTAL_PHONE_GIFT_COUNT ? CrystalPhoneGiftTrainer(i) : TRAINER_NONE;
    }
    return sCrystalPhoneRematchContacts[i].trainers[0];
}

bool8 CrystalPhoneRematchContactOnCurrentMap(u16 contact)
{
    u8 i = ExtIndex(contact);
    u16 map;
    if (i >= CRYSTAL_PHONE_EXT_COUNT)
    {
        i = CrystalPhoneGiftIndex(contact);
        return i < CRYSTAL_PHONE_GIFT_COUNT && CrystalPhoneGiftOnCurrentMap(i);
    }
    map = sCrystalPhoneRematchContacts[i].map;
    return map == ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum);
}

static u8 GetState(u8 i)
{
    return (VarGet(sStateVars[i / 4]) >> ((i % 4) * 4)) & 15;
}

static void SetState(u8 i, u8 state)
{
    u16 var = sStateVars[i / 4], shift = (i % 4) * 4;
    VarSet(var, (VarGet(var) & ~(15 << shift)) | ((state & 15) << shift));
}

static bool8 IsReady(u8 i)
{
    return (GetState(i) & 8) != 0;
}

static void SetReady(u8 i, bool8 ready)
{
    SetState(i, (GetState(i) & 7) | (ready ? 8 : 0));
}

// Crystal keeps "ready for a rematch" in its daily flags: an offer nobody
// took up is gone the next day, and the trainer can find an item or ask again.
void CrystalPhoneRematchNewDay(void)
{
    u8 i;

    if (VarGet(VAR_CRYSTAL_PHONE_FORMAT) == 0)
        return;     // phone storage not set up yet: nothing to clear
    for (i = 0; i < CRYSTAL_PHONE_EXT_COUNT; i++)
        if (IsReady(i))
            SetReady(i, FALSE);
}

// The highest tier whose gate is open, walking down from the fight count,
// as the original rematch scripts do.
static u8 SelectTier(u8 i)
{
    const struct CrystalPhoneRematchContact *c = &sCrystalPhoneRematchContacts[i];
    u8 count = GetState(i) & 7;
    if (count > c->tiers - 1)
        count = c->tiers - 1;
    while (count > 0 && !FlagGet(c->gates[count - 1]))
        count--;
    return count;
}

static void LoadNames(u8 i)
{
    const struct CrystalPhoneRematchContact *c = &sCrystalPhoneRematchContacts[i];
    const struct Trainer *trainer = &gTrainers[c->trainers[0]];
    u16 species;
    u8 slot;
    StringCopy(gStringVar1, trainer->trainerName);
    StringCopy(gStringVar3, c->place);
    slot = Random() % trainer->partySize;
    switch (trainer->partyFlags)
    {
    case 0:
        species = trainer->party.NoItemDefaultMoves[slot].species;
        break;
    case F_TRAINER_PARTY_CUSTOM_MOVESET:
        species = trainer->party.NoItemCustomMoves[slot].species;
        break;
    case F_TRAINER_PARTY_HELD_ITEM:
        species = trainer->party.ItemDefaultMoves[slot].species;
        break;
    default:
        species = trainer->party.ItemCustomMoves[slot].species;
        break;
    }
    GetSpeciesName(gStringVar2, species);
}

// Builds the lines of a call. Returns FALSE for contacts this file does not own.
bool8 CrystalPhoneRematchStartCall(const struct PhoneContact *contact, bool8 incoming)
{
    u8 i = contact == NULL ? CRYSTAL_PHONE_EXT_COUNT : ExtIndex(contact - gPhoneContacts);
    u8 n = 0;
    if (i >= CRYSTAL_PHONE_EXT_COUNT)
    {
        i = contact == NULL ? CRYSTAL_PHONE_GIFT_COUNT : CrystalPhoneGiftIndex(contact - gPhoneContacts);
        if (i >= CRYSTAL_PHONE_GIFT_COUNT)
            return FALSE;
        sCallStep = 0;
        n = CrystalPhoneGiftBuildCall(i, incoming, sCallLines, ARRAY_COUNT(sCallLines));
        while (n < ARRAY_COUNT(sCallLines))
            sCallLines[n++] = NULL;
        return TRUE;
    }
    sCall = i;
    sCallStep = 0;
    LoadNames(i);
    sCallLines[n++] = sText_Hello;
    if (IsReady(i))
    {
        sCallLines[n++] = sText_Reminder;
    }
    else if (HasGiftWaiting(i) && !sGifts[i].prize)
    {
        sCallLines[n++] = sText_ComeGetItem;
    }
    else if (incoming && (Random() % 3) != 0 && TryFindGift(i))
    {
        // Crystal: 1 in 3 calls ask for a battle first; the rest may find an item.
        sCallLines[n++] = sText_FoundItem;
    }
    else if (incoming && (Random() % 2) == 0)
    {
        SetReady(i, TRUE);
        sCallLines[n++] = sText_WantBattle;
        sCallLines[n++] = sText_WhereToMeet;
    }
    else if (incoming && i == CRYSTAL_PHONE_EXT_ARNIE && (Random() % 2) == 0
          && (CrystalPhoneActivateYanmaSwarm(), CrystalPhoneYanmaSwarmActive()))
    {
        sCallLines[n++] = sText_YanmaSwarm;
    }
    else
    {
        sCallLines[n++] = (Random() % 2) ? sText_ChatMon : sText_ChatGeneric;
    }
    if (n < ARRAY_COUNT(sCallLines))
        sCallLines[n++] = sText_Bye;
    while (n < ARRAY_COUNT(sCallLines))
        sCallLines[n++] = NULL;
    return TRUE;
}

// Sets VAR_RESULT to TRUE while there is another line to show.
void CrystalPhoneRematchNextMessage(void)
{
    gSpecialVar_Result = FALSE;
    sCallMessage = NULL;
    if (sCallStep >= ARRAY_COUNT(sCallLines) || sCallLines[sCallStep] == NULL)
        return;
    sCallMessage = sCallLines[sCallStep++];
    gSpecialVar_Result = TRUE;
}

const u8 *CrystalPhoneRematchCurrentMessage(void)
{
    return sCallMessage;
}

// ---------------------------------------------------------------------------
// Map script natives. VAR_0x8008 holds CRYSTAL_PHONE_EXT_*; results match
// CrystalPhoneNpcScript: 0 text only, 1 rematch, 4 ask for the number.
// ---------------------------------------------------------------------------
static void NpcText(const u8 *text)
{
    LoadNames(sNpc);
    StringExpandPlaceholders(gStringVar4, text);
}

void CrystalPhoneRematchNpcPrepare(void)
{
    u8 i = gSpecialVar_0x8008;
    gSpecialVar_Result = 0;
    sRematchRunning = FALSE;
    if (i >= CRYSTAL_PHONE_EXT_COUNT)
        return;
    sNpc = i;
    if (!CrystalPhoneEnsureInitialized())
    {
        NpcText(sText_NpcFull);
        return;
    }
    if (IsReady(i))
    {
        NpcText(sText_NpcRematch);
        gSpecialVar_Result = 1;
    }
    else if (HasGiftWaiting(i))
    {
        NpcText(sGifts[i].prize ? sText_NpcPrize : sText_NpcGift);
        gSpecialVar_Result = 3;
    }
    else if (CrystalPhoneHasContact(sCrystalPhoneRematchContacts[i].contact))
    {
        NpcText(sText_NpcAccepted);
    }
    else
    {
        NpcText(sText_NpcAsk);
        gSpecialVar_Result = 4;
    }
}

// VAR_RESULT in: the YES/NO answer. Out: 2 when the number was registered.
void CrystalPhoneRematchNpcRegister(void)
{
    bool8 accepted = gSpecialVar_Result != 0;
    gSpecialVar_Result = 0;
    if (!accepted)
        NpcText(sText_NpcDeclined);
    else if (!CrystalPhoneAddContact(sCrystalPhoneRematchContacts[sNpc].contact))
        NpcText(sText_NpcFull);
    else
    {
        NpcText(sText_NpcRegistered);
        gSpecialVar_Result = 2;
    }
}

void CrystalPhoneRematchNpcAccepted(void)
{
    NpcText(sText_NpcAccepted);
}

void CrystalPhoneRematchStartBattle(void)
{
    u16 trainer;
    u32 pointer;
    gSpecialVar_Result = FALSE;
    if (sNpc >= CRYSTAL_PHONE_EXT_COUNT || !IsReady(sNpc))
        return;
    sNpcTier = SelectTier(sNpc);
    trainer = sCrystalPhoneRematchContacts[sNpc].trainers[sNpcTier];
    sBattleParams[0] = TRAINER_BATTLE_SINGLE_NO_INTRO_TEXT;
    sBattleParams[1] = trainer;
    sBattleParams[2] = trainer >> 8;
    sBattleParams[3] = sBattleParams[4] = 0;
    pointer = (u32)sText_NpcBeaten;
    sBattleParams[5] = pointer;
    sBattleParams[6] = pointer >> 8;
    sBattleParams[7] = pointer >> 16;
    sBattleParams[8] = pointer >> 24;
    gNoOfApproachingTrainers = 1;
    gApproachingTrainerId = 0;
    BattleSetup_ConfigureTrainerBattle(sBattleParams);
    SetUpTrainerEncounterMusic();
    sRematchRunning = TRUE;
    gSpecialVar_Result = TRUE;
    BattleSetup_StartTrainerBattle();
}

void CrystalPhoneRematchFinishBattle(void)
{
    const struct CrystalPhoneRematchContact *c;
    gSpecialVar_Result = 0;
    if (!sRematchRunning)
        return;
    sRematchRunning = FALSE;
    if (gBattleOutcome != B_OUTCOME_WON)
        return;
    c = &sCrystalPhoneRematchContacts[sNpc];
    // The original stores the tier just fought plus one and clears ready.
    SetState(sNpc, sNpcTier + 1 < c->tiers ? sNpcTier + 1 : c->tiers - 1);
    // The last rematch earns the trainer's prize, once.
    if (sGifts[sNpc].prize && sNpcTier == c->tiers - 1 && !FlagGet(sGifts[sNpc].gaveFlag))
    {
        FlagSet(sGifts[sNpc].hasFlag);
        NpcText(sText_NpcPrize);
        gSpecialVar_Result = 3;
    }
}

// Hands over the waiting item: VAR_0x8009 = the item, VAR_RESULT = TRUE if it fit
// in the bag. The script shows the item fanfare or the bag-full line.
void CrystalPhoneRematchGiveGift(void)
{
    const struct CrystalPhoneRematchGift *g = &sGifts[sNpc];

    gSpecialVar_0x8009 = WaitingGiftItem(sNpc);
    gSpecialVar_Result = FALSE;
    if (!CheckBagHasSpace(gSpecialVar_0x8009, 1))
    {
        NpcText(sText_NpcGiftBagFull);
        return;
    }
    FlagClear(g->hasFlag);
    if (g->gaveFlag != 0)
        FlagSet(g->gaveFlag);
    gSpecialVar_Result = TRUE;
}
