// Phone calls for the Crystal phone trainers who never ask for a rematch:
// Beverly and Derek (a Nugget found on a call), Kenji (a PP Up on his day
// off) and Irwin (gossip about the player's progress). The mechanics follow
// pokecrystal's engine/phone/scripts and map scripts; the dialogue is new.
#include "global.h"
#include "crystal_phone.h"
#include "data.h"
#include "day_night.h"
#include "event_data.h"
#include "phone_contact.h"
#include "pokemon.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/day_night.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/species.h"

#define NO_MAP 0xFFFF
#define NO_FLAG 0xFFFF

struct CrystalPhoneGiftContact
{
    u8 contact;
    u16 trainer;
    u16 map;
    u16 partnerSpecies; // Must be in the party before the number is offered.
    const u8 place[16];
};

#ifdef MAP_ROUTE39
#define GIFT_MAP_ROUTE39 MAP_ROUTE39
#else
#define GIFT_MAP_ROUTE39 NO_MAP
#endif

static const struct CrystalPhoneGiftContact sGiftContacts[CRYSTAL_PHONE_GIFT_COUNT] = {
    [CRYSTAL_PHONE_GIFT_BEVERLY] = {PHONE_CONTACT_BEVERLY, TRAINER_BEVERLY, MAP_NATIONAL_PARK, SPECIES_MARILL, _("NATIONAL PARK")},
    [CRYSTAL_PHONE_GIFT_IRWIN] = {PHONE_CONTACT_IRWIN, TRAINER_IRWIN, MAP_ROUTE35, SPECIES_NONE, _("ROUTE 35")},
    [CRYSTAL_PHONE_GIFT_DEREK] = {PHONE_CONTACT_DEREK, TRAINER_POKEFAN_M_DEREK_1, GIFT_MAP_ROUTE39, SPECIES_PIKACHU, _("ROUTE 39")},
    [CRYSTAL_PHONE_GIFT_KENJI] = {PHONE_CONTACT_KENJI, TRAINER_BLACKBELT_KENJI_3, MAP_ROUTE45, SPECIES_NONE, _("ROUTE 45")},
};

// State lives in the spare nibbles of VAR_CRYSTAL_PHONE_EXT_4 (the rematch
// module only uses its lowest nibble): bits 4-6 Kenji's break countdown
// (Crystal's wKenjiBreakTimer), bit 8 Beverly has a Nugget, bit 9 Derek has
// a Nugget, bit 10 Kenji is on break (EVENT_KENJI_ON_BREAK).
#define STATE_VAR VAR_CRYSTAL_PHONE_EXT_4
#define KENJI_TIMER_SHIFT 4
#define KENJI_TIMER_MASK (7 << KENJI_TIMER_SHIFT)
#define BIT_BEVERLY_NUGGET (1 << 8)
#define BIT_DEREK_NUGGET (1 << 9)
#define BIT_KENJI_ON_BREAK (1 << 10)

// Irwin's gossip, newest milestone first, as in irwin_gossip.asm. Kanto
// milestones stay silent until the Kanto port adds their flags.
#ifdef FLAG_CRYSTAL_OPENED_MT_SILVER
#define IRWIN_MT_SILVER FLAG_CRYSTAL_OPENED_MT_SILVER
#else
#define IRWIN_MT_SILVER NO_FLAG
#endif
#ifdef FLAG_CRYSTAL_FOUGHT_SNORLAX
#define IRWIN_SNORLAX FLAG_CRYSTAL_FOUGHT_SNORLAX
#else
#define IRWIN_SNORLAX NO_FLAG
#endif
#ifdef FLAG_CRYSTAL_GOT_PASS_FROM_COPYCAT
#define IRWIN_TRAIN_PASS FLAG_CRYSTAL_GOT_PASS_FROM_COPYCAT
#else
#define IRWIN_TRAIN_PASS NO_FLAG
#endif
#ifdef FLAG_CRYSTAL_MARSHBADGE
#define IRWIN_MARSHBADGE FLAG_CRYSTAL_MARSHBADGE
#else
#define IRWIN_MARSHBADGE NO_FLAG
#endif
#ifdef FLAG_VISITED_VERMILION_CITY
#define IRWIN_VERMILION FLAG_VISITED_VERMILION_CITY
#else
#define IRWIN_VERMILION NO_FLAG
#endif
#ifdef FLAG_CRYSTAL_JASMINE_RETURNED_TO_GYM
#define IRWIN_JASMINE FLAG_CRYSTAL_JASMINE_RETURNED_TO_GYM
#else
#define IRWIN_JASMINE NO_FLAG
#endif

static const u8 sText_Hello[] = _("Hello, it's {STR_VAR_1}!");
static const u8 sText_Chat[] = _("Nothing special today. I just\nfelt like chatting a bit!");
static const u8 sText_Bye[] = _("Bye for now!");

static const u8 sText_NuggetFound[] = _("I found something shiny, a NUGGET!\nI've got no use for it, though.");
static const u8 sText_NuggetPickUp[] = _("Swing by {STR_VAR_3} and\nthe NUGGET is yours!");
static const u8 sText_NuggetWaiting[] = _("That NUGGET is still waiting\nfor you on {STR_VAR_3}!");
static const u8 sText_BevChat[] = _("My MARILL loves the grass here.\nIt naps in the sun all day.");
static const u8 sText_DerekChat[] = _("My PIKACHU's cheeks spark when\nit's happy. Adorable!");
static const u8 sText_Contest[] = _("Oh, the Bug-Catching Contest is\non in NATIONAL PARK today!");

static const u8 sText_KenjiCalling[] = _("Training's going great. I've been\nat it from dawn till dusk!");
static const u8 sText_KenjiTraining[] = _("I'm in the middle of training.\nTomorrow's my day off, though.");
static const u8 sText_KenjiBreakMorning[] = _("I'm off today, but I'm out for\na morning run right now.");
static const u8 sText_KenjiBreakNight[] = _("It's my day off. I'm turning in\nearly tonight.");
static const u8 sText_KenjiBreakDay[] = _("I'm resting on {STR_VAR_3} today.\nCome by, I've got a present!");
static const u8 sText_KenjiBusy[] = _("Can't talk long. My master is\nwatching me train!");

static const u8 sText_IrwinRockets[] = _("Did you hear? Some crooks took\nover the RADIO TOWER! Scary!");
static const u8 sText_IrwinMtSilver[] = _("They opened MT. SILVER for you?\nYou're a living legend!");
static const u8 sText_IrwinSnorlax[] = _("You moved that huge SNORLAX\nout of the road? Amazing!");
static const u8 sText_IrwinTrainPass[] = _("I heard you got a MAGNET TRAIN\nPASS! Riding in style!");
static const u8 sText_IrwinMarsh[] = _("A MARSHBADGE now! I'm telling\neveryone I know you!");
static const u8 sText_IrwinVermilion[] = _("You sailed all the way to\nVERMILION? So cool!");
static const u8 sText_IrwinEliteFour[] = _("You beat the ELITE FOUR!\nI'm your number one fan!");
static const u8 sText_IrwinRising[] = _("The RISINGBADGE! That's the\ntoughest GYM of them all!");
static const u8 sText_IrwinRadioTower[] = _("You ran those crooks out of\nthe RADIO TOWER! My hero!");
static const u8 sText_IrwinHideout[] = _("Word is you broke up a secret\nhideout in MAHOGANY!");
static const u8 sText_IrwinJasmine[] = _("JASMINE is back at her GYM,\nall thanks to you!");
static const u8 sText_IrwinFog[] = _("A FOGBADGE! You're collecting\nthem so fast!");
static const u8 sText_IrwinPlain[] = _("You beat WHITNEY! Everyone in\nGOLDENROD is talking!");
static const u8 sText_IrwinDefault[] = _("I keep thinking about our battle.\nI'm cheering for you!");

static const struct { u16 flag; const u8 *text; } sIrwinGossip[] = {
    {IRWIN_MT_SILVER, sText_IrwinMtSilver},
    {IRWIN_SNORLAX, sText_IrwinSnorlax},
    {IRWIN_TRAIN_PASS, sText_IrwinTrainPass},
    {IRWIN_MARSHBADGE, sText_IrwinMarsh},
    {IRWIN_VERMILION, sText_IrwinVermilion},
    {FLAG_SYS_GAME_CLEAR, sText_IrwinEliteFour},
    {FLAG_BADGE08_GET, sText_IrwinRising},
    {FLAG_CLEARED_RADIO_TOWER, sText_IrwinRadioTower},
    {FLAG_CRYSTAL_PHONE_CLEARED_ROCKET_HIDEOUT, sText_IrwinHideout},
    {IRWIN_JASMINE, sText_IrwinJasmine},
    {FLAG_BADGE04_GET, sText_IrwinFog},
    {FLAG_BADGE03_GET, sText_IrwinPlain},
};

static const u8 sText_NpcAsk[] = _("You're fun to talk to! Can I\nhave your number?");
static const u8 sText_NpcNoPartner[] = _("I'd love to meet more trainers\nwho love POKéMON like I do.");
static const u8 sText_NpcAccepted[] = _("I'll give you a ring sometime!");
static const u8 sText_NpcDeclined[] = _("Aw, OK. Maybe another time.");
static const u8 sText_NpcFull[] = _("Your phone is full! Make some room\nand ask me again.");
static const u8 sText_NpcRegistered[] = _("Registered {STR_VAR_1}'s number.");
static const u8 sText_NpcNugget[] = _("Here's the NUGGET I told you\nabout on the phone!");
static const u8 sText_NpcKenjiGift[] = _("Thanks for visiting me on my\nday off. Take this!");
static const u8 sText_NpcBagFull[] = _("Your BAG is full. I'll hang on\nto it for you.");

static EWRAM_DATA u8 sNpc = 0;

static u16 GetState(void)
{
    return VarGet(STATE_VAR);
}

static bool8 TestBit(u16 bit)
{
    return (GetState() & bit) != 0;
}

static void SetBit(u16 bit, bool8 set)
{
    u16 state = GetState();
    VarSet(STATE_VAR, set ? (state | bit) : (state & ~bit));
}

static u8 KenjiTimer(void)
{
    return (GetState() & KENJI_TIMER_MASK) >> KENJI_TIMER_SHIFT;
}

// SampleKenjiBreakCountdown: 3 to 6 days.
static void SampleKenjiBreak(void)
{
    u8 days = (CrystalPhoneRandomByte() & 3) + 3;
    VarSet(STATE_VAR, (GetState() & ~KENJI_TIMER_MASK) | (days << KENJI_TIMER_SHIFT));
}

// Once per day rollover, however many days passed, as Crystal's daily reset.
void CrystalPhoneGiftNewDay(void)
{
    u8 timer = KenjiTimer();
    if (timer == 0 || --timer == 0)
    {
        SampleKenjiBreak();
        return;
    }
    VarSet(STATE_VAR, (GetState() & ~KENJI_TIMER_MASK) | (timer << KENJI_TIMER_SHIFT));
}

u8 CrystalPhoneGiftIndex(u16 contact)
{
    u8 i;
    for (i = 0; i < CRYSTAL_PHONE_GIFT_COUNT; i++)
        if (sGiftContacts[i].contact == contact)
            return i;
    return CRYSTAL_PHONE_GIFT_COUNT;
}

u16 CrystalPhoneGiftTrainer(u8 i)
{
    return sGiftContacts[i].trainer;
}

bool8 CrystalPhoneGiftOnCurrentMap(u8 i)
{
    u16 map = sGiftContacts[i].map;
    return map != NO_MAP
        && map == ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum);
}

static void LoadNames(u8 i)
{
    StringCopy(gStringVar1, gTrainers[sGiftContacts[i].trainer].trainerName);
    StringCopy(gStringVar3, sGiftContacts[i].place);
}

static const u8 *IrwinGossip(void)
{
    u8 i;
    for (i = 0; i < ARRAY_COUNT(sIrwinGossip); i++)
        if (sIrwinGossip[i].flag != NO_FLAG && FlagGet(sIrwinGossip[i].flag))
            return sIrwinGossip[i].text;
    return sText_IrwinDefault;
}

static bool8 BugContestToday(void)
{
    u8 day = gLocalTime.dayOfWeek;
    if (FlagGet(FLAG_DAILY_BUG_CATCHING_CONTEST))
        return FALSE;
    return day == DAY_TUESDAY || day == DAY_THURSDAY || day == DAY_SATURDAY;
}

// Fills lines after the greeting; returns how many it wrote.
static u8 BuildBody(u8 i, bool8 incoming, const u8 **lines)
{
    u8 n = 0;
    switch (i)
    {
    case CRYSTAL_PHONE_GIFT_BEVERLY:
        if (!incoming && TestBit(BIT_BEVERLY_NUGGET))
            lines[n++] = sText_NuggetWaiting;
        else if (incoming && !TestBit(BIT_BEVERLY_NUGGET) && (CrystalPhoneRandomByte() & 3) == 0)
        {
            SetBit(BIT_BEVERLY_NUGGET, TRUE);
            lines[n++] = sText_NuggetFound;
            lines[n++] = sText_NuggetPickUp;
        }
        else
            lines[n++] = incoming ? sText_BevChat : sText_Chat;
        break;
    case CRYSTAL_PHONE_GIFT_DEREK:
        if (!incoming && TestBit(BIT_DEREK_NUGGET))
            lines[n++] = sText_NuggetWaiting;
        else if ((CrystalPhoneRandomByte() & 1) && BugContestToday())
            lines[n++] = sText_Contest;
        else if (incoming && (CrystalPhoneRandomByte() & 3) == 0)
        {
            SetBit(BIT_DEREK_NUGGET, TRUE);
            lines[n++] = sText_NuggetFound;
            lines[n++] = sText_NuggetPickUp;
        }
        else
            lines[n++] = incoming ? sText_DerekChat : sText_Chat;
        break;
    case CRYSTAL_PHONE_GIFT_KENJI:
        if (incoming)
            lines[n++] = sText_KenjiCalling;
        else if (KenjiTimer() == 2)
            lines[n++] = sText_KenjiTraining;
        else if (KenjiTimer() == 1)
        {
            u8 time = GetCurrentTimeOfDay();
            if (time == TIME_MORNING)
                lines[n++] = sText_KenjiBreakMorning;
            else if (time == TIME_NIGHT)
                lines[n++] = sText_KenjiBreakNight;
            else
            {
                SetBit(BIT_KENJI_ON_BREAK, TRUE);
                lines[n++] = sText_KenjiBreakDay;
            }
        }
        else
            lines[n++] = sText_KenjiBusy;
        break;
    case CRYSTAL_PHONE_GIFT_IRWIN:
        // Crystal's callee script falls through to the Rocket rumor whatever
        // the flag says; only his own calls follow the player's progress.
        if (!incoming || FlagGet(FLAG_ROCKETS_IN_RADIO_TOWER))
            lines[n++] = sText_IrwinRockets;
        else
            lines[n++] = IrwinGossip();
        break;
    }
    return n;
}

// Writes up to max lines of a call (greeting, body, goodbye).
u8 CrystalPhoneGiftBuildCall(u8 i, bool8 incoming, const u8 **lines, u8 max)
{
    u8 n = 0;
    if (i >= CRYSTAL_PHONE_GIFT_COUNT || max < 4)
        return 0;
    RtcCalcLocalTime();
    LoadNames(i);
    lines[n++] = sText_Hello;
    n += BuildBody(i, incoming, &lines[n]);
    lines[n++] = sText_Bye;
    return n;
}

// ---------------------------------------------------------------------------
// Map script natives (CrystalPhoneGiftNpcScript). VAR_0x8008 holds
// CRYSTAL_PHONE_GIFT_*. VAR_RESULT out: 0 text only, 2 give VAR_0x8009,
// 4 ask for the number.
// ---------------------------------------------------------------------------
static void NpcText(const u8 *text)
{
    LoadNames(sNpc);
    StringExpandPlaceholders(gStringVar4, text);
}

static bool8 PartyHasSpecies(u16 species)
{
    u8 i;
    for (i = 0; i < PARTY_SIZE; i++)
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES2) == species)
            return TRUE;
    return FALSE;
}

void CrystalPhoneGiftNpcPrepare(void)
{
    u8 i = gSpecialVar_0x8008;
    const struct CrystalPhoneGiftContact *c;
    gSpecialVar_Result = 0;
    gSpecialVar_0x8009 = ITEM_NONE;
    if (i >= CRYSTAL_PHONE_GIFT_COUNT)
        return;
    sNpc = i;
    c = &sGiftContacts[i];
    RtcCalcLocalTime();
    if ((i == CRYSTAL_PHONE_GIFT_BEVERLY && TestBit(BIT_BEVERLY_NUGGET))
     || (i == CRYSTAL_PHONE_GIFT_DEREK && TestBit(BIT_DEREK_NUGGET)))
    {
        NpcText(sText_NpcNugget);
        gSpecialVar_0x8009 = ITEM_NUGGET;
        gSpecialVar_Result = 2;
        return;
    }
    if (!CrystalPhoneEnsureInitialized())
    {
        NpcText(sText_NpcFull);
        return;
    }
    if (CrystalPhoneHasContact(c->contact))
    {
        if (i == CRYSTAL_PHONE_GIFT_KENJI && KenjiTimer() == 1)
        {
            u8 time = GetCurrentTimeOfDay();
            if (time == TIME_MORNING)
                NpcText(sText_KenjiBreakMorning);
            else if (time == TIME_NIGHT)
                NpcText(sText_KenjiBreakNight);
            else if (TestBit(BIT_KENJI_ON_BREAK))
            {
                NpcText(sText_NpcKenjiGift);
                gSpecialVar_0x8009 = ITEM_PP_UP;
                gSpecialVar_Result = 2;
            }
            else
                NpcText(sText_NpcAccepted);
            return;
        }
        NpcText(sText_NpcAccepted);
        return;
    }
    if (c->partnerSpecies != SPECIES_NONE && !PartyHasSpecies(c->partnerSpecies))
    {
        NpcText(sText_NpcNoPartner);
        return;
    }
    if (i == CRYSTAL_PHONE_GIFT_KENJI)
        SampleKenjiBreak();
    NpcText(sText_NpcAsk);
    gSpecialVar_Result = 4;
}

// VAR_RESULT in: the YES/NO answer. Out: 2 when the number was registered.
void CrystalPhoneGiftNpcRegister(void)
{
    bool8 accepted = gSpecialVar_Result != 0;
    gSpecialVar_Result = 0;
    if (!accepted)
        NpcText(sText_NpcDeclined);
    else if (!CrystalPhoneAddContact(sGiftContacts[sNpc].contact))
        NpcText(sText_NpcFull);
    else
    {
        NpcText(sText_NpcRegistered);
        gSpecialVar_Result = 2;
    }
}

void CrystalPhoneGiftNpcAccepted(void)
{
    NpcText(sText_NpcAccepted);
}

// VAR_RESULT in: giveitem's result. Clears the gift only once it was taken.
void CrystalPhoneGiftNpcItemResult(void)
{
    if (!gSpecialVar_Result)
    {
        NpcText(sText_NpcBagFull);
        return;
    }
    switch (sNpc)
    {
    case CRYSTAL_PHONE_GIFT_BEVERLY:
        SetBit(BIT_BEVERLY_NUGGET, FALSE);
        break;
    case CRYSTAL_PHONE_GIFT_DEREK:
        SetBit(BIT_DEREK_NUGGET, FALSE);
        break;
    case CRYSTAL_PHONE_GIFT_KENJI:
        SetBit(BIT_KENJI_ON_BREAK, FALSE);
        SampleKenjiBreak();
        break;
    }
    NpcText(sText_NpcAccepted);
}
