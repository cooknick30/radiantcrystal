#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "crystal_phone.h"
#include "crystal_phone_trainers.h"
#include "data.h"
#include "day_night.h"
#include "event_data.h"
#include "item.h"
#include "phone_contact.h"
#include "pokedex.h"
#include "pokemon.h"
#include "random.h"
#include "rtc.h"
#include "string_util.h"
#include "trainer_see.h"
#include "constants/battle_setup.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/day_night.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/species.h"
#include "constants/trainers.h"

typedef char CrystalPhoneContactIdsFitByte[(PHONE_CONTACT_COUNT <= 255) ? 1 : -1];

static const u16 sContactWords[] = {
    VAR_CRYSTAL_PHONE_LIST_01, VAR_CRYSTAL_PHONE_LIST_23,
    VAR_CRYSTAL_PHONE_LIST_45, VAR_CRYSTAL_PHONE_LIST_67,
    VAR_CRYSTAL_PHONE_LIST_89
};
static const u8 sEarlyContacts[] = {
    PHONE_CONTACT_JOEY, PHONE_CONTACT_WADE, PHONE_CONTACT_RALPH,
    PHONE_CONTACT_LIZ, PHONE_CONTACT_ANTHONY, PHONE_CONTACT_TODD,
    PHONE_CONTACT_GINA
};


static u8 ReadContactSlot(u8 slot)
{
    u16 word = VarGet(sContactWords[slot / 2]);
    u8 encoded = (word >> ((slot & 1) * 8)) & 255;
    return encoded == 0 ? PHONE_CONTACT_COUNT : encoded - 1;
}

static void WriteContactSlot(u8 slot, u8 contact)
{
    u16 shift = (slot & 1) * 8;
    u16 word = VarGet(sContactWords[slot / 2]);
    u16 encoded = contact == PHONE_CONTACT_COUNT ? 0 : contact + 1;
    VarSet(sContactWords[slot / 2], (word & ~(255 << shift)) | (encoded << shift));
}

static bool8 HasStoredContact(u8 contact)
{
    u8 slot;
    for (slot = 0; slot < CRYSTAL_PHONE_CAPACITY; slot++)
        if (ReadContactSlot(slot) == contact)
            return TRUE;
    return FALSE;
}

static bool8 AddStoredContact(u16 contact)
{
    u8 limit = CRYSTAL_PHONE_CAPACITY;
    u8 slot;
    if (contact >= PHONE_CONTACT_COUNT || contact >= 255 || HasStoredContact(contact))
        return FALSE;
    // Original GetRemainingSpaceInPhoneList reserves missing Mom/Elm numbers,
    // except the permanent number that is itself currently being added.
    if (contact != PHONE_CONTACT_MOM && !HasStoredContact(PHONE_CONTACT_MOM))
        limit--;
    if (contact != PHONE_CONTACT_ELM && !HasStoredContact(PHONE_CONTACT_ELM))
        limit--;
    for (slot = 0; slot < limit; slot++)
    {
        if (ReadContactSlot(slot) == PHONE_CONTACT_COUNT)
        {
            WriteContactSlot(slot, contact);
            if (gPhoneContacts[contact].registeredFlag != 0)
                FlagSet(gPhoneContacts[contact].registeredFlag);
            return TRUE;
        }
    }
    return FALSE;
}

// Whether the saved phone list holds a contact, without initializing or
// changing anything (for MigrateSaveData).
bool8 CrystalPhoneListHasContact(u16 contact)
{
    if (contact >= PHONE_CONTACT_COUNT || VarGet(VAR_CRYSTAL_PHONE_FORMAT) != CRYSTAL_PHONE_FORMAT)
        return FALSE;
    return HasStoredContact(contact);
}

bool8 CrystalPhoneEnsureInitialized(void)
{
    u8 slot;
    u16 extension = VarGet(VAR_CRYSTAL_PHONE_COUNTS_5_6);
    static const u8 inherited[] = {PHONE_CONTACT_MOM, PHONE_CONTACT_ELM, PHONE_CONTACT_BILL};
    // Preserve the original five counters and list. Only this previously
    // unused word is introduced; an unknown occupied word is not overwritten.
    if (extension != 0 && (extension & 0xFF00) != CRYSTAL_PHONE_EXTENSION_MARKER)
        return FALSE;
    if (VarGet(VAR_CRYSTAL_PHONE_FORMAT) != CRYSTAL_PHONE_FORMAT)
    {
        // Unknown occupied storage is never wiped or interpreted as an old
        // format. Verified old CRD1 saves have these previously unused words0.
        if (VarGet(VAR_CRYSTAL_PHONE_FORMAT) != 0
            || VarGet(VAR_CRYSTAL_PHONE_COUNTS_0_3) != 0
            || VarGet(VAR_CRYSTAL_PHONE_COUNTS_AND_SWARM) != 0
            || VarGet(VAR_CRYSTAL_PHONE_DUNSPARCE_MAP) != 0)
            return FALSE;
        for (slot = 0; slot < ARRAY_COUNT(sContactWords); slot++)
            if (VarGet(sContactWords[slot]) != 0)
                return FALSE;
        VarSet(VAR_CRYSTAL_PHONE_FORMAT, CRYSTAL_PHONE_FORMAT);
    }
    for (slot = 0; slot < CRYSTAL_PHONE_CAPACITY; slot++)
        if (ReadContactSlot(slot) > PHONE_CONTACT_COUNT)
            return FALSE;
    if (extension == 0)
        VarSet(VAR_CRYSTAL_PHONE_COUNTS_5_6, CRYSTAL_PHONE_EXTENSION_MARKER);
    // Existing story scripts still set these membership flags directly.
    // Import only provable non-trainer contacts; never defeated trainers.
    for (slot = 0; slot < ARRAY_COUNT(inherited); slot++)
    {
        u8 contact = inherited[slot];
        if (FlagGet(gPhoneContacts[contact].registeredFlag) && !HasStoredContact(contact))
            AddStoredContact(contact);
    }
    return TRUE;
}

u8 CrystalPhoneGetCount(void)
{
    u8 slot, count = 0;
    if (!CrystalPhoneEnsureInitialized())
        return 0;
    for (slot = 0; slot < CRYSTAL_PHONE_CAPACITY; slot++)
        if (ReadContactSlot(slot) != PHONE_CONTACT_COUNT)
            count++;
    return count;
}

u8 CrystalPhoneGetContact(u8 slot)
{
    if (slot >= CRYSTAL_PHONE_CAPACITY || !CrystalPhoneEnsureInitialized())
        return PHONE_CONTACT_COUNT;
    return ReadContactSlot(slot);
}

bool8 CrystalPhoneHasContact(u16 contact)
{
    return contact < PHONE_CONTACT_COUNT && CrystalPhoneEnsureInitialized() && HasStoredContact(contact);
}

bool8 CrystalPhoneAddContact(u16 contact)
{
    return contact < PHONE_CONTACT_COUNT && contact < 255
        && CrystalPhoneEnsureInitialized() && AddStoredContact(contact);
}

bool8 CrystalPhoneDeleteContact(u16 contact)
{
    u8 slot;
    if (contact >= PHONE_CONTACT_COUNT || contact == PHONE_CONTACT_MOM
        || contact == PHONE_CONTACT_ELM || !CrystalPhoneEnsureInitialized())
        return FALSE;
    for (slot = 0; slot < CRYSTAL_PHONE_CAPACITY; slot++)
    {
        if (ReadContactSlot(slot) == contact)
        {
            for (; slot + 1 < CRYSTAL_PHONE_CAPACITY; slot++)
                WriteContactSlot(slot, ReadContactSlot(slot + 1));
            WriteContactSlot(CRYSTAL_PHONE_CAPACITY - 1, PHONE_CONTACT_COUNT);
            if (gPhoneContacts[contact].registeredFlag != 0)
                FlagClear(gPhoneContacts[contact].registeredFlag);
            return TRUE;
        }
    }
    return FALSE;
}

u8 CrystalPhoneEarlyIndex(u16 contact)
{
    u8 index;
    for (index = 0; index < ARRAY_COUNT(sEarlyContacts); index++)
        if (sEarlyContacts[index] == contact)
            break;
    return index;
}

u8 CrystalPhoneEarlyContact(u8 index)
{
    return index < ARRAY_COUNT(sEarlyContacts) ? sEarlyContacts[index] : PHONE_CONTACT_COUNT;
}

u8 CrystalPhoneRandomByte(void)
{
    // Preserve original byte decisions/draw counts, not the GBC RNG stream.
    return Random() & 255;
}

u8 CrystalPhoneRandom(u8 bound)
{
    u16 limit;
    u8 value;
    if (bound == 0)
        return 0;
    limit = 256 - (256 % bound);
    do
    {
        value = CrystalPhoneRandomByte();
    } while (value >= limit);
    return value % bound;
}

u8 CrystalPhoneSelectCaller(void)
{
    u8 slot, count = 0, value;
    u8 available[CRYSTAL_PHONE_CAPACITY];
    const struct PhoneContact *contact;
    for (slot = 0; slot < CRYSTAL_PHONE_CAPACITY; slot++)
    {
        value = CrystalPhoneGetContact(slot);
        if (CrystalPhoneEarlyIndex(value) >= CRYSTAL_PHONE_EARLY_COUNT && !CrystalPhoneIsRematchContact(value)
            && value != PHONE_CONTACT_BUENA)
            continue; // Mom/Elm/Bill have caller-time0 in original contacts; Buena calls ANYTIME.
        contact = &gPhoneContacts[value];
        if (CrystalPhoneRematchContactOnCurrentMap(value))
            continue;
        if (contact->mapGroup == gSaveBlock1Ptr->location.mapGroup
            && contact->mapNum == gSaveBlock1Ptr->location.mapNum)
            continue;
        available[count++] = value; // All seven original caller masks ANYTIME.
    }
    if (count == 0)
        return PHONE_CONTACT_COUNT;
    value = CrystalPhoneRandomByte();
    value = ((value << 4) | (value >> 4)) & 31;
    return available[value % count];
}

u8 CrystalPhoneFightCount(u8 index)
{
    u16 word, var, shift;
    if (index >= CRYSTAL_PHONE_EARLY_COUNT || !CrystalPhoneEnsureInitialized())
        return 0;
    var = index < 4 ? VAR_CRYSTAL_PHONE_COUNTS_0_3
        : index == 4 ? VAR_CRYSTAL_PHONE_COUNTS_AND_SWARM : VAR_CRYSTAL_PHONE_COUNTS_5_6;
    shift = (index < 5 ? index & 3 : index - 5) * 4;
    word = VarGet(var);
    return (word >> shift) & 15;
}

void CrystalPhoneSetFightCount(u8 index, u8 count)
{
    u16 var, word, shift;
    if (index >= CRYSTAL_PHONE_EARLY_COUNT || count > 4 || !CrystalPhoneEnsureInitialized())
        return;
    var = index < 4 ? VAR_CRYSTAL_PHONE_COUNTS_0_3
        : index == 4 ? VAR_CRYSTAL_PHONE_COUNTS_AND_SWARM : VAR_CRYSTAL_PHONE_COUNTS_5_6;
    shift = (index < 5 ? index & 3 : index - 5) * 4;
    word = VarGet(var);
    VarSet(var, (word & ~(15 << shift)) | (count << shift));
}

u8 CrystalPhoneSelectTier(u8 index)
{
    static const u16 gates[CRYSTAL_PHONE_EARLY_COUNT][4] = {
        {FLAG_VISITED_GOLDENROD_CITY, FLAG_CRYSTAL_PHONE_VISITED_OLIVINE, FLAG_CLEARED_RADIO_TOWER, FLAG_SYS_GAME_CLEAR},
        {FLAG_VISITED_GOLDENROD_CITY, FLAG_CRYSTAL_PHONE_VISITED_MAHOGANY, FLAG_CLEARED_RADIO_TOWER, FLAG_SYS_GAME_CLEAR},
        {FLAG_CRYSTAL_PHONE_VISITED_ECRUTEAK, FLAG_CRYSTAL_PHONE_VISITED_LAKE_OF_RAGE, FLAG_SYS_GAME_CLEAR, FLAG_CRYSTAL_PHONE_RESTORED_KANTO_POWER},
        {FLAG_CRYSTAL_PHONE_VISITED_ECRUTEAK, FLAG_CRYSTAL_PHONE_CLEARED_ROCKET_HIDEOUT, FLAG_CLEARED_RADIO_TOWER, FLAG_SYS_GAME_CLEAR},
        {FLAG_CRYSTAL_PHONE_VISITED_OLIVINE, FLAG_CLEARED_RADIO_TOWER, FLAG_SYS_GAME_CLEAR, FLAG_CRYSTAL_PHONE_RESTORED_KANTO_POWER},
        {FLAG_CRYSTAL_PHONE_VISITED_CIANWOOD, FLAG_CRYSTAL_PHONE_VISITED_BLACKTHORN, FLAG_SYS_GAME_CLEAR, FLAG_CRYSTAL_PHONE_RESTORED_KANTO_POWER},
        {FLAG_CRYSTAL_PHONE_VISITED_MAHOGANY, FLAG_CLEARED_RADIO_TOWER, FLAG_SYS_GAME_CLEAR, FLAG_CRYSTAL_PHONE_RESTORED_KANTO_POWER}
    };
    u8 count;
    if (index >= CRYSTAL_PHONE_EARLY_COUNT)
        return 0;
    count = CrystalPhoneFightCount(index);
    // Literal out-of-range map-script fallthrough starts at Fight4.
    if (count > 4)
        count = 4;
    while (count > 0 && !FlagGet(gates[index][count - 1]))
        count--;
    return count;
}

u8 CrystalPhoneGetFishingSwarm(void)
{
    if (!CrystalPhoneEnsureInitialized() || !FlagGet(FLAG_CRYSTAL_PHONE_FISH_SWARM))
        return CRYSTAL_FISHSWARM_NONE;
    return (VarGet(VAR_CRYSTAL_PHONE_COUNTS_AND_SWARM) >> 6) & 3;
}

void CrystalPhoneActivateFishingSwarm(u8 selector)
{
    u16 word;
    if (!CrystalPhoneEnsureInitialized() || selector > CRYSTAL_FISHSWARM_REMORAID)
        return;
    word = VarGet(VAR_CRYSTAL_PHONE_COUNTS_AND_SWARM);
    VarSet(VAR_CRYSTAL_PHONE_COUNTS_AND_SWARM, (word & ~(3 << 6)) | (selector << 6));
    FlagSet(FLAG_CRYSTAL_PHONE_FISH_SWARM);
}

bool8 CrystalPhoneDunsparceSwarmActive(u8 group, u8 map)
{
    return CrystalPhoneEnsureInitialized() && FlagGet(FLAG_CRYSTAL_PHONE_DUNSPARCE_SWARM)
        && VarGet(VAR_CRYSTAL_PHONE_DUNSPARCE_MAP) == ((group << 8) | map);
}

void CrystalPhoneActivateDunsparceSwarm(void)
{
    if (!CrystalPhoneEnsureInitialized())
        return;
    VarSet(VAR_CRYSTAL_PHONE_DUNSPARCE_MAP,
           (MAP_GROUP(DARK_CAVE_SOUTH) << 8) | MAP_NUM(DARK_CAVE_SOUTH));
    FlagSet(FLAG_CRYSTAL_PHONE_DUNSPARCE_SWARM);
}

// Crystal's swarm SWARM_YANMA, ROUTE_35 (Arnie). The swarm table is keyed to
// Route 35, so only the flag is stored.
bool8 CrystalPhoneYanmaSwarmActive(void)
{
    return CrystalPhoneEnsureInitialized() && FlagGet(FLAG_CRYSTAL_PHONE_YANMA_SWARM);
}

void CrystalPhoneActivateYanmaSwarm(void)
{
    if (!CrystalPhoneEnsureInitialized())
        return;
    FlagSet(FLAG_CRYSTAL_PHONE_YANMA_SWARM);
}

// Canonical script execution. Generated programs retain original control flow
// and text; the existing phone VM owns asynchronous messages/button prompts.
enum {
    CP_NOP, CP_END, CP_CALL, CP_JUMP, CP_IF_TRUE, CP_IF_FALSE,
    CP_IF_EQUAL, CP_IF_NOT_EQUAL, CP_TEXT, CP_CHECK_FLAG, CP_SET_FLAG,
    CP_CLEAR_FLAG, CP_BERRY_SET, CP_BERRY_CLEAR, CP_TIME, CP_WEEKDAY,
    CP_RANDOM, CP_VALUE, CP_TRAINER, CP_NAME, CP_MON_NAME, CP_PARTY_MON,
    CP_WILD_MON, CP_UNSEEN, CP_FISH_SWARM, CP_DUNSPARCE
};
struct CrystalPhoneInstruction {
    u8 opcode;
    u16 argument;
    u16 target;
    const u8 *text;
};
struct CrystalPhoneProgram {
    const struct CrystalPhoneInstruction *code;
    u16 count;
    u16 entry;
};
#include "data/crystal_phone_scripts.h"

static EWRAM_DATA const struct CrystalPhoneProgram *sPhoneProgram = NULL;
static EWRAM_DATA const u8 *sPhoneMessage = NULL;
static EWRAM_DATA u16 sPhonePc = 0;
static EWRAM_DATA u16 sPhoneResult = 0;
static EWRAM_DATA u16 sPhoneStack[16] = {0};
static EWRAM_DATA u8 sPhoneDepth = 0;
static EWRAM_DATA u8 sPhoneIndex = 0;
static EWRAM_DATA bool8 sRematchCall = FALSE;

static u16 PhoneBaseTrainer(u8 index)
{
    static const u16 trainers[] = {TRAINER_JOEY_1, TRAINER_WADE_1, TRAINER_RALPH_1, TRAINER_LIZ_1, TRAINER_ANTHONY_1, TRAINER_TODD, TRAINER_GINA};
    return trainers[index];
}

static void PhoneTrainerName(void)
{
    StringCopy(gStringVar1, gTrainers[PhoneBaseTrainer(sPhoneIndex)].trainerName);
}

static void PhoneRandomPartyMon(void)
{
    const struct Trainer *trainer = &gTrainers[PhoneBaseTrainer(sPhoneIndex)];
    u8 slot;
    u16 species;
    if (trainer->partySize == 0)
        return;
    // RandomPhoneMon masks3 bits and rejects beyond the base party count.
    do {
        slot = CrystalPhoneRandomByte() & 7;
    } while (slot >= trainer->partySize);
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

static void PhoneRandomWildMon(void)
{
    u8 time = GetCurrentTimeOfDay();
    u8 slot = CrystalPhoneRandomByte() & 3;
    GetSpeciesName(gStringVar2, sPhoneWild[sPhoneIndex][time][slot]);
}

static void PhoneCallerLocation(void)
{
    static const u8 route30[] = _("ROUTE 30");
    static const u8 route31[] = _("ROUTE 31");
    static const u8 route32[] = _("ROUTE 32");
    static const u8 route33[] = _("ROUTE 33");
    static const u8 route34[] = _("ROUTE 34");
    static const u8 *const places[] = {route30, route31, route32, route32, route33, route34, route34};
    StringCopy(gStringVar3, places[sPhoneIndex]);
}

static bool8 PhoneRandomUnseenMon(void)
{
    u8 slot, index, time = GetCurrentTimeOfDay();
    u16 species;
    do {
        slot = CrystalPhoneRandomByte() & 3;
    } while (slot == 0);
    species = sPhoneWild[sPhoneIndex][time][3 + slot];
    // Preserve the original pop-HL bug: common-species comparison reads the
    // morning table, even when the candidate came from another time of day.
    for (index = 0; index < 4; index++)
        if (sPhoneWild[sPhoneIndex][0][index] == species)
            return FALSE;
    if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN))
        return FALSE;
    PhoneCallerLocation();
    GetSpeciesName(gStringVar2, species);
    return TRUE;
}

void CrystalPhoneStartCanonicalScript(const struct PhoneContact *contact, bool8 incoming)
{
    u8 index = contact == NULL ? CRYSTAL_PHONE_EARLY_COUNT
        : CrystalPhoneEarlyIndex(contact - gPhoneContacts);
    sPhoneProgram = NULL;
    sPhoneMessage = NULL;
    sPhoneDepth = 0;
    sPhoneResult = 0;
    sRematchCall = FALSE;
    if (index >= CRYSTAL_PHONE_EARLY_COUNT && CrystalPhoneEnsureInitialized())
        sRematchCall = CrystalPhoneRematchStartCall(contact, incoming);
    if (index >= CRYSTAL_PHONE_EARLY_COUNT || !CrystalPhoneEnsureInitialized())
        return;
    RtcCalcLocalTime();
    sPhoneIndex = index;
    sPhoneProgram = &sPhonePrograms[index][incoming != 0];
    sPhonePc = sPhoneProgram->entry;
    PhoneTrainerName();
    PhoneCallerLocation();
}

const u8 *CrystalPhoneCurrentMessage(void)
{
    if (sRematchCall)
        return CrystalPhoneRematchCurrentMessage();
    return sPhoneMessage;
}

void CrystalPhoneNextMessage(const struct PhoneContact *contact, bool8 incoming)
{
    u16 steps;
    (void)contact;
    (void)incoming;
    gSpecialVar_Result = FALSE;
    if (sRematchCall)
    {
        CrystalPhoneRematchNextMessage();
        return;
    }
    for (steps = 0; sPhoneProgram != NULL && steps < 1024; steps++)
    {
        const struct CrystalPhoneInstruction *command;
        u16 word;
        if (sPhonePc >= sPhoneProgram->count)
            break;
        command = &sPhoneProgram->code[sPhonePc++];
        switch (command->opcode)
        {
        case CP_END:
            if (sPhoneDepth == 0)
                sPhoneProgram = NULL;
            else
                sPhonePc = sPhoneStack[--sPhoneDepth];
            break;
        case CP_CALL:
            if (sPhoneDepth >= ARRAY_COUNT(sPhoneStack))
                goto stop;
            sPhoneStack[sPhoneDepth++] = sPhonePc;
            sPhonePc = command->target;
            break;
        case CP_JUMP:
            sPhonePc = command->target;
            break;
        case CP_IF_TRUE:
        case CP_IF_FALSE:
        case CP_IF_EQUAL:
        case CP_IF_NOT_EQUAL:
            if ((command->opcode == CP_IF_TRUE && sPhoneResult != 0)
                || (command->opcode == CP_IF_FALSE && sPhoneResult == 0)
                || (command->opcode == CP_IF_EQUAL && sPhoneResult == command->argument)
                || (command->opcode == CP_IF_NOT_EQUAL && sPhoneResult != command->argument))
                sPhonePc = command->target;
            break;
        case CP_TEXT:
            sPhoneMessage = command->text;
            gSpecialVar_Result = TRUE;
            return;
        case CP_CHECK_FLAG:
            sPhoneResult = FlagGet(command->argument);
            break;
        case CP_SET_FLAG:
            FlagSet(command->argument);
            break;
        case CP_CLEAR_FLAG:
            FlagClear(command->argument);
            break;
        case CP_BERRY_SET:
        case CP_BERRY_CLEAR:
            word = VarGet(VAR_CRYSTAL_PHONE_COUNTS_AND_SWARM);
            if (command->opcode == CP_BERRY_SET)
                word |= 1 << (8 + command->argument);
            else
                word &= ~(1 << (8 + command->argument));
            VarSet(VAR_CRYSTAL_PHONE_COUNTS_AND_SWARM, word);
            break;
        case CP_TIME:
            sPhoneResult = GetCurrentTimeOfDay() == command->argument;
            break;
        case CP_WEEKDAY:
            sPhoneResult = gLocalTime.dayOfWeek;
            break;
        case CP_RANDOM:
            sPhoneResult = CrystalPhoneRandom(command->argument);
            break;
        case CP_VALUE:
            sPhoneResult = command->argument;
            break;
        case CP_TRAINER:
            PhoneTrainerName();
            break;
        case CP_NAME:
            StringCopy(command->argument == 3 ? gStringVar3 : gStringVar2, command->text);
            break;
        case CP_MON_NAME:
            GetSpeciesName(gStringVar2, command->argument);
            break;
        case CP_PARTY_MON:
            PhoneRandomPartyMon();
            break;
        case CP_WILD_MON:
            PhoneRandomWildMon();
            break;
        case CP_UNSEEN:
            sPhoneResult = !PhoneRandomUnseenMon();
            if (sPhoneResult == 0)
            {
                sPhoneMessage = CRYSTAL_PHONE_RARE_TEXT;
                gSpecialVar_Result = TRUE;
                return;
            }
            break;
        case CP_FISH_SWARM:
            CrystalPhoneActivateFishingSwarm(sPhoneResult);
            break;
        case CP_DUNSPARCE:
            CrystalPhoneActivateDunsparceSwarm();
            break;
        }
    }
stop:
    sPhoneProgram = NULL;
}

// NPC interaction/battle adapters. Script-facing action values are internal:
// 0 accepted/full/sale response,1 rematch,2 item gift,3 first ask,4 reask,5 swarm.
static EWRAM_DATA u8 sNpcIndex = 0;
static EWRAM_DATA u8 sNpcTier = 0;
static EWRAM_DATA bool8 sNpcFirstAsk = FALSE;
static EWRAM_DATA bool8 sPhoneRematchRunning = FALSE;
static EWRAM_DATA u8 sPhoneBattleParams[9] = {0};

static const u16 sReadyFlags[] = {
    FLAG_CRYSTAL_PHONE_READY_JOEY, FLAG_CRYSTAL_PHONE_READY_WADE,
    FLAG_CRYSTAL_PHONE_READY_RALPH, FLAG_CRYSTAL_PHONE_READY_LIZ,
    FLAG_CRYSTAL_PHONE_READY_ANTHONY, FLAG_CRYSTAL_PHONE_READY_TODD,
    FLAG_CRYSTAL_PHONE_READY_GINA
};
static const u16 sAskedFlags[] = {
    FLAG_CRYSTAL_PHONE_ASKED_JOEY, FLAG_CRYSTAL_PHONE_ASKED_WADE,
    FLAG_CRYSTAL_PHONE_ASKED_RALPH, FLAG_CRYSTAL_PHONE_ASKED_LIZ,
    FLAG_CRYSTAL_PHONE_ASKED_ANTHONY, FLAG_CRYSTAL_PHONE_ASKED_TODD,
    FLAG_CRYSTAL_PHONE_ASKED_GINA
};

static const u8 *const sNpcAfter[] = {
    CrystalText_YoungsterJoey1AfterText, CrystalText_BugCatcherWade1AfterText,
    CrystalText_FisherRalphAfterText, CrystalText_PicnickerLiz1AfterText,
    CrystalText_HikerAnthony2AfterText, CrystalText_CamperTodd1AfterText,
    CrystalText_PicnickerGina1AfterText
};
static const u8 *const sNpcAsk1[] = {
    CrystalText_JoeyAskNumber1Text, CrystalText_WadeAskNumber1Text,
    CrystalText_RalphAskNumber1Text, CrystalText_LizAskNumber1Text, CrystalText_AnthonyAskNumber1Text,
    CrystalText_ToddAskNumber1Text, CrystalText_GinaAskNumber1Text
};
static const u8 *const sNpcAsk2[] = {
    CrystalText_JoeyAskNumber2Text, CrystalText_WadeAskNumber2Text,
    CrystalText_RalphAskNumber2Text, CrystalText_LizAskNumber2Text, CrystalText_AnthonyAskNumber2Text,
    CrystalText_ToddAskNumber2Text, CrystalText_GinaAskNumber2Text
};
static const u8 *const sNpcAccepted[] = {
    CrystalText_JoeyNumberAcceptedText, CrystalText_WadeNumberAcceptedText,
    CrystalText_RalphNumberAcceptedText, CrystalText_LizNumberAcceptedText, CrystalText_AnthonyNumberAcceptedText,
    CrystalText_ToddNumberAcceptedText, CrystalText_GinaNumberAcceptedText
};
static const u8 *const sNpcDeclined[] = {
    CrystalText_JoeyNumberDeclinedText, CrystalText_WadeNumberDeclinedText,
    CrystalText_RalphNumberDeclinedText, CrystalText_LizNumberDeclinedText, CrystalText_AnthonyNumberDeclinedText,
    CrystalText_ToddNumberDeclinedText, CrystalText_GinaNumberDeclinedText
};
static const u8 *const sNpcFull[] = {
    CrystalText_JoeyPhoneFullText, CrystalText_WadePhoneFullText,
    CrystalText_RalphPhoneFullText, CrystalText_LizPhoneFullText, CrystalText_AnthonyPhoneFullText,
    CrystalText_ToddPhoneFullText, CrystalText_GinaPhoneFullText
};
static const u8 *const sNpcRematch[] = {
    CrystalText_JoeyRematchText, CrystalText_WadeRematchText,
    CrystalText_RalphRematchText, CrystalText_LizRematchText, CrystalText_AnthonyRematchText,
    CrystalText_ToddRematchText, CrystalText_GinaRematchText
};
static const u8 *const sNpcDefeat[] = {
    CrystalText_YoungsterJoey1BeatenText, CrystalText_BugCatcherWade1BeatenText,
    CrystalText_FisherRalph1BeatenText, CrystalText_PicnickerLiz1BeatenText,
    CrystalText_HikerAnthony2BeatenText, CrystalText_CamperTodd1BeatenText,
    CrystalText_PicnickerGina1BeatenText
};

static void PhoneNpcText(const u8 *text)
{
    sPhoneIndex = sNpcIndex;
    PhoneTrainerName();
    StringExpandPlaceholders(gStringVar4, text);
}

void CrystalPhoneNpcPrepare(void)
{
    u16 index = gSpecialVar_0x8008;
    u16 berries;
    static const u16 items[] = {ITEM_BERRY, ITEM_PSNCUREBERRY, ITEM_PRZCUREBERRY, ITEM_BITTER_BERRY};
    gSpecialVar_Result = 0;
    if (index >= CRYSTAL_PHONE_EARLY_COUNT)
        return;
    sNpcIndex = sPhoneIndex = index;
    sNpcFirstAsk = FALSE;
    sPhoneRematchRunning = FALSE;
    if (!CrystalPhoneEnsureInitialized())
    {
        PhoneNpcText(sNpcFull[index]);
        return;
    }
    if (FlagGet(sReadyFlags[index]))
    {
        PhoneNpcText(sNpcRematch[index]);
        gSpecialVar_Result = 1;
    }
    else if (index == CRYSTAL_PHONE_TODD && FlagGet(FLAG_CRYSTAL_PHONE_DEPT_STORE_SALE))
        PhoneNpcText(CrystalText_CamperToddSaleText);
    else if (index == CRYSTAL_PHONE_GINA && FlagGet(FLAG_CRYSTAL_PHONE_GINA_HAS_LEAF_STONE))
    {
        gSpecialVar_0x8009 = ITEM_LEAF_STONE;
        PhoneNpcText(CrystalText_GinaGiftText);
        gSpecialVar_Result = 2;
    }
    else if (index == CRYSTAL_PHONE_WADE && FlagGet(FLAG_CRYSTAL_PHONE_WADE_HAS_ITEM))
    {
        berries = VarGet(VAR_CRYSTAL_PHONE_COUNTS_AND_SWARM) >> 8;
        index = 0;
        while (index < 3 && !(berries & (1 << index)))
            index++;
        // Original no-bit fallthrough gives Berry, not an invented gift.
        if (!(berries & 15))
            index = 0;
        gSpecialVar_0x8009 = items[index];
        PhoneNpcText(CrystalText_WadeGiftText);
        gSpecialVar_Result = 2;
    }
    else if (index == CRYSTAL_PHONE_RALPH && FlagGet(FLAG_CRYSTAL_PHONE_FISH_SWARM))
    {
        PhoneNpcText(CrystalText_FisherRalphSwarmText);
        gSpecialVar_Result = 5;
    }
    else if (index == CRYSTAL_PHONE_ANTHONY && FlagGet(FLAG_CRYSTAL_PHONE_DUNSPARCE_SWARM))
    {
        PhoneNpcText(CrystalText_HikerAnthonyDunsparceText);
        gSpecialVar_Result = 5;
    }
    else if (CrystalPhoneHasContact(CrystalPhoneEarlyContact(index)))
        PhoneNpcText(sNpcAccepted[index]);
    else if (!FlagGet(sAskedFlags[index]))
    {
        FlagSet(sAskedFlags[index]);
        sNpcFirstAsk = TRUE;
        PhoneNpcText(sNpcAfter[index]);
        gSpecialVar_Result = 3;
    }
    else
    {
        PhoneRandomPartyMon();
        PhoneNpcText(sNpcAsk2[index]);
        gSpecialVar_Result = 4;
    }
}

void CrystalPhoneNpcAdvance(void)
{
    if (sNpcFirstAsk)
    {
        sNpcFirstAsk = FALSE;
        PhoneRandomPartyMon();
        PhoneNpcText(sNpcAsk1[sNpcIndex]);
    }
    else
        PhoneNpcText(sNpcAccepted[sNpcIndex]);
}

void CrystalPhoneNpcRegister(void)
{
    bool8 accepted = gSpecialVar_Result != 0;
    gSpecialVar_Result = 0;
    if (!accepted)
        PhoneNpcText(sNpcDeclined[sNpcIndex]);
    else if (!CrystalPhoneAddContact(CrystalPhoneEarlyContact(sNpcIndex)))
        PhoneNpcText(sNpcFull[sNpcIndex]);
    else
    {
        PhoneNpcText(sNpcIndex == CRYSTAL_PHONE_LIZ || sNpcIndex == CRYSTAL_PHONE_GINA
            ? CrystalText_RegisteredNumber2Text : CrystalText_RegisteredNumber1Text);
        gSpecialVar_Result = 2;
    }
}

void CrystalPhoneNpcItemResult(void)
{
    bool8 received = gSpecialVar_Result != 0;
    if (sNpcIndex == CRYSTAL_PHONE_WADE)
    {
        if (received)
            FlagClear(FLAG_CRYSTAL_PHONE_WADE_HAS_ITEM);
        PhoneNpcText(received ? sNpcAccepted[sNpcIndex] : CrystalText_WadePackFullText);
    }
    else if (sNpcIndex == CRYSTAL_PHONE_GINA)
    {
        if (received)
        {
            FlagClear(FLAG_CRYSTAL_PHONE_GINA_HAS_LEAF_STONE);
            FlagSet(FLAG_CRYSTAL_PHONE_GINA_GAVE_LEAF_STONE);
        }
        PhoneNpcText(received ? sNpcAccepted[sNpcIndex] : CrystalText_GinaPackFullText);
    }
    else if (sNpcIndex == CRYSTAL_PHONE_JOEY)
    {
        if (received)
        {
            FlagClear(FLAG_CRYSTAL_PHONE_JOEY_HP_UP_PENDING);
            FlagSet(FLAG_CRYSTAL_PHONE_JOEY_HP_UP_RECEIVED);
        }
        else
            FlagSet(FLAG_CRYSTAL_PHONE_JOEY_HP_UP_PENDING);
        PhoneNpcText(received ? sNpcAccepted[sNpcIndex] : CrystalText_JoeyPackFullText);
    }
}

void CrystalPhoneStartRematch(void)
{
    u16 trainer;
    u32 pointer;
    gSpecialVar_Result = FALSE;
    if (sNpcIndex >= CRYSTAL_PHONE_EARLY_COUNT
        || !FlagGet(sReadyFlags[sNpcIndex]))
        return;
    sNpcTier = CrystalPhoneSelectTier(sNpcIndex);
    trainer = CrystalPhoneRematchTrainer(sNpcIndex, sNpcTier);
    if (trainer == TRAINER_NONE)
        return;
    // Configure the no-intro ordinary battle with the selected exact party.
    // Do not use Hoenn's rematch table, defeated-party selector or callback.
    sPhoneBattleParams[0] = TRAINER_BATTLE_SINGLE_NO_INTRO_TEXT;
    sPhoneBattleParams[1] = trainer;
    sPhoneBattleParams[2] = trainer >> 8;
    sPhoneBattleParams[3] = sPhoneBattleParams[4] = 0;
    pointer = (u32)sNpcDefeat[sNpcIndex];
    sPhoneBattleParams[5] = pointer;
    sPhoneBattleParams[6] = pointer >> 8;
    sPhoneBattleParams[7] = pointer >> 16;
    sPhoneBattleParams[8] = pointer >> 24;
    gNoOfApproachingTrainers = 1;
    gApproachingTrainerId = 0;
    BattleSetup_ConfigureTrainerBattle(sPhoneBattleParams);
    SetUpTrainerEncounterMusic();
    sPhoneRematchRunning = TRUE;
    gSpecialVar_Result = TRUE;
    BattleSetup_StartTrainerBattle();
}

void CrystalPhoneFinishRematch(void)
{
    gSpecialVar_Result = 0;
    if (!sPhoneRematchRunning)
        return;
    sPhoneRematchRunning = FALSE;
    if (gBattleOutcome != B_OUTCOME_WON)
        return;
    if (sNpcTier < 4)
        CrystalPhoneSetFightCount(sNpcIndex, sNpcTier + 1);
    FlagClear(sReadyFlags[sNpcIndex]);
    if (sNpcIndex == CRYSTAL_PHONE_JOEY && sNpcTier == 4)
    {
        if (FlagGet(FLAG_CRYSTAL_PHONE_JOEY_HP_UP_PENDING))
            PhoneNpcText(CrystalText_YoungsterJoeyText_GiveHPUpAfterBattle);
        else if (!FlagGet(FLAG_CRYSTAL_PHONE_JOEY_HP_UP_RECEIVED))
            PhoneNpcText(CrystalText_JoeyRematchGiftText);
        else
            return;
        gSpecialVar_0x8009 = ITEM_HP_UP;
        gSpecialVar_Result = 1;
    }
}

// phone_callnativecontext: VAR_RESULT = TRUE when the contact is calling the player.
void CrystalPhoneSetIncoming(const struct PhoneContact *contact, bool8 incoming)
{
    gSpecialVar_Result = incoming;
}
