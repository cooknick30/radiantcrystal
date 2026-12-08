// Specials used by scripts converted from pret/pokecrystal
// (porting/crystal_port). Each one stands in for a Crystal script command
// that has no Emerald equivalent, and returns Crystal's values so the
// converted scripts can compare against Crystal's constants unchanged.
#include "global.h"
#include "data.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "sound.h"
#include "trade.h"
#include "tv.h"
#include "region_map.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/day_night.h"
#include "constants/flags.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/trade.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "crystal_phone.h"
#include "phone_contact.h"

u8 GetCurrentTimeOfDay(void);

// readvar VAR_BADGES
u16 Crystal_CountBadges(void)
{
    u16 i, n = 0;

    for (i = FLAG_BADGE01_GET; i < FLAG_BADGE01_GET + NUM_BADGES; i++)
    {
        if (FlagGet(i))
            n++;
    }
    // Crystal's VAR_BADGES counts the Kanto badges too (Oak opens Mt. Silver at 16)
    for (i = FLAG_ENGINE_BOULDERBADGE; i <= FLAG_ENGINE_EARTHBADGE; i++)
    {
        if (FlagGet(i))
            n++;
    }
    return n;
}

// readvar VAR_FACING: Crystal's DOWN 0, UP 1, LEFT 2, RIGHT 3
u16 Crystal_GetPlayerFacing(void)
{
    switch (GetPlayerFacingDirection())
    {
    case DIR_NORTH:
        return 1;
    case DIR_WEST:
        return 2;
    case DIR_EAST:
        return 3;
    default:
        return 0;
    }
}

// checktime: TIME_MORNING, TIME_DAY or TIME_NIGHT
u16 Crystal_GetTimeOfDay(void)
{
    RtcCalcLocalTime();
    return GetCurrentTimeOfDay();
}

// readvar VAR_WEEKDAY: SUNDAY 0 .. SATURDAY 6, as in Crystal
u16 Crystal_GetWeekday(void)
{
    RtcCalcLocalTime();
    return gLocalTime.dayOfWeek;
}

// getcurlandmarkname STRING_BUFFER_3
void Crystal_BufferLandmarkName(void)
{
    GetMapName(gStringVar1, gMapHeader.regionMapSectionId, 0);
}

// ---- Kanto post-game specials --------------------------------------------

// readvar VAR_HOUR
u16 Crystal_GetHour(void)
{
    RtcCalcLocalTime();
    return gLocalTime.hours;
}

// readvar VAR_XCOORD / VAR_YCOORD: converted maps keep Crystal's coordinates.
u16 Crystal_GetPlayerX(void)
{
    return gSaveBlock1Ptr->pos.x;
}

u16 Crystal_GetPlayerY(void)
{
    return gSaveBlock1Ptr->pos.y;
}

// readvar VAR_DEXCAUGHT: Crystal counts the caught flags of its 251 Pokémon.
u16 Crystal_GetDexCaught(void)
{
    return GetJohtoPokedexCount(FLAG_GET_CAUGHT);
}

// The map the player entered an elevator from (Crystal's wBackupMapGroup/Number).
u16 Crystal_GetElevatorOrigin(void)
{
    return (gSaveBlock1Ptr->dynamicWarp.mapGroup << 8) | gSaveBlock1Ptr->dynamicWarp.mapNum;
}

// special BillsGrandfather, after ChoosePartyMon: VAR_RESULT is the species
// shown (0 if cancelled) and STR_VAR_1 its name.
u16 Crystal_BillsGrandfather(void)
{
    u16 species;

    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return 0;
    species = GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_SPECIES2);
    StringCopy(gStringVar1, gSpeciesNames[species]);
    return species;
}

// special DaisysGrooming, after ChoosePartyMon: 0 cancelled, 1 Egg, 2 groomed.
// Grooming is HAPPINESS_GROOMING: +3 below 100 happiness, +3 below 200, +1 above.
u16 Crystal_DaisysGrooming(void)
{
    struct Pokemon *mon;
    u16 friendship;

    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return 0;
    mon = &gPlayerParty[gSpecialVar_0x8004];
    if (GetMonData(mon, MON_DATA_SPECIES2) == SPECIES_EGG)
        return 1;
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGetEnd10(gStringVar1);
    friendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
    friendship += friendship < 200 ? 3 : 1;
    if (friendship > MAX_FRIENDSHIP)
        friendship = MAX_FRIENDSHIP;
    SetMonData(mon, MON_DATA_FRIENDSHIP, &friendship);
    return 2;
}

// special PlayCurMonCry: the party Pokémon picked last (VAR_0x8004, as ChoosePartyMon left it)
void Crystal_PlayCurMonCry(void)
{
    if (gSpecialVar_0x8004 < PARTY_SIZE)
        PlayCry1(GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_SPECIES), 0);
}

// Crystal's CheckOwnMonAnywhere: a Pokémon of this species with the player's
// OT name and ID, in the party or the PC (not the Day-Care, as in Crystal).
static bool8 IsOwnMon(struct BoxPokemon *mon, u16 species)
{
    u8 otName[PLAYER_NAME_LENGTH + 1];
    u32 otId;

    if (GetBoxMonData(mon, MON_DATA_SPECIES) != species)
        return FALSE;
    otId = GetBoxMonData(mon, MON_DATA_OT_ID);
    if ((otId & 0xFFFF) != (GetPlayerIDAsU32() & 0xFFFF))
        return FALSE;
    GetBoxMonData(mon, MON_DATA_OT_NAME, otName);
    return StringCompareN(otName, gSaveBlock2Ptr->playerName, PLAYER_NAME_LENGTH) == 0;
}

static bool8 CheckOwnMonAnywhere(u16 species)
{
    s32 i, j;

    if (gPlayerPartyCount == 0)
        return FALSE;
    for (i = 0; i < gPlayerPartyCount; i++)
    {
        if (IsOwnMon(&gPlayerParty[i].box, species))
            return TRUE;
    }
    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
    {
        for (j = 0; j < IN_BOX_COUNT; j++)
        {
            if (IsOwnMon(GetBoxedMonPtr(i, j), species))
                return TRUE;
        }
    }
    return FALSE;
}

// special GetFirstPokemonHappiness: the happiness of the first party Pokémon
// that is not an Egg; its species name goes to STR_VAR_1 (wStringBuffer3).
u16 Crystal_GetFirstPokemonHappiness(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE - 1; i++)
    {
        if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
            break;
    }
    StringCopy(gStringVar1, gSpeciesNames[GetMonData(&gPlayerParty[i], MON_DATA_SPECIES)]);
    return GetMonData(&gPlayerParty[i], MON_DATA_FRIENDSHIP);
}

// special MonCheck: is the species in VAR_RESULT the player's own?
u16 Crystal_MonCheck(void)
{
    return CheckOwnMonAnywhere(gSpecialVar_Result);
}

// special BeastsCheck: Raikou, Entei and Suicune all owned
u16 Crystal_BeastsCheck(void)
{
    return CheckOwnMonAnywhere(SPECIES_RAIKOU) && CheckOwnMonAnywhere(SPECIES_ENTEI)
        && CheckOwnMonAnywhere(SPECIES_SUICUNE);
}

// special NameRater: Crystal's CheckIfMonIsYourOT compares the OT name and the
// two public ID bytes. TRUE when the Pokémon came from a trade.
u16 Crystal_NameRaterIsTraded(void)
{
    struct BoxPokemon *mon = &gPlayerParty[gSpecialVar_0x8004].box;

    return !IsOwnMon(mon, GetBoxMonData(mon, MON_DATA_SPECIES));
}

// After the naming screen (ChangePokemonNickname keeps the old name in STR_VAR_3):
// TRUE when the nickname changed. STR_VAR_1 is the nickname now.
u16 Crystal_NameRaterNameChanged(void)
{
    GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_NICKNAME, gStringVar1);
    StringGetEnd10(gStringVar1);
    return StringCompare(gStringVar3, gStringVar1) != 0;
}

// ---- trade NPC_TRADE_*: Crystal's NPCTrade (engine/events/npc_trade.asm) ----
// The trade itself is the engine's in-game trade (CreateInGameTradePokemon,
// DoInGameTradeScene); these keep Crystal's checks, flags and dialogue.

enum {
    TRADE_DIALOGSET_COLLECTOR,
    TRADE_DIALOGSET_HAPPY,
    TRADE_DIALOGSET_NEWBIE,
    TRADE_DIALOGSET_GIRL,
};

enum {
    TRADE_GENDER_EITHER,
    TRADE_GENDER_MALE,
    TRADE_GENDER_FEMALE,
};

struct CrystalNPCTrade {
    u16 requestedSpecies;
    u16 flag;
    u8 inGameTrade;
    u8 dialogSet;
    u8 gender;
};

// Indexed by Crystal's NPC_TRADE_* constants.
static const struct CrystalNPCTrade sCrystalNPCTrades[] = {
    {SPECIES_ABRA,       FLAG_NPC_TRADE_MIKE,   INGAME_TRADE_MACHOP,     TRADE_DIALOGSET_COLLECTOR, TRADE_GENDER_EITHER},
    {SPECIES_BELLSPROUT, FLAG_NPC_TRADE_KYLE,   INGAME_TRADE_ONIX,       TRADE_DIALOGSET_COLLECTOR, TRADE_GENDER_EITHER},
    {SPECIES_KRABBY,     FLAG_NPC_TRADE_TIM,    INGAME_TRADE_VOLTORB,    TRADE_DIALOGSET_HAPPY,     TRADE_GENDER_EITHER},
    {SPECIES_DRAGONAIR,  FLAG_NPC_TRADE_EMY,    INGAME_TRADE_DODRIO,     TRADE_DIALOGSET_GIRL,      TRADE_GENDER_FEMALE},
    {SPECIES_HAUNTER,    FLAG_NPC_TRADE_CHRIS,  INGAME_TRADE_XATU,       TRADE_DIALOGSET_NEWBIE,    TRADE_GENDER_EITHER},
    {SPECIES_CHANSEY,    FLAG_NPC_TRADE_KIM,    INGAME_TRADE_AERODACTYL, TRADE_DIALOGSET_GIRL,      TRADE_GENDER_EITHER},
    {SPECIES_DUGTRIO,    FLAG_NPC_TRADE_FOREST, INGAME_TRADE_MAGNETON,   TRADE_DIALOGSET_COLLECTOR, TRADE_GENDER_EITHER},
};

extern const u8 Crystal_Text_NPCTradeIntroText1[];
extern const u8 Crystal_Text_NPCTradeIntroText2[];
extern const u8 Crystal_Text_NPCTradeIntroText3[];
extern const u8 Crystal_Text_NPCTradeCancelText1[];
extern const u8 Crystal_Text_NPCTradeCancelText2[];
extern const u8 Crystal_Text_NPCTradeCancelText3[];
extern const u8 Crystal_Text_NPCTradeWrongText1[];
extern const u8 Crystal_Text_NPCTradeWrongText2[];
extern const u8 Crystal_Text_NPCTradeWrongText3[];
extern const u8 Crystal_Text_NPCTradeCompleteText1[];
extern const u8 Crystal_Text_NPCTradeCompleteText2[];
extern const u8 Crystal_Text_NPCTradeCompleteText3[];
extern const u8 Crystal_Text_NPCTradeCompleteText4[];
extern const u8 Crystal_Text_NPCTradeAfterText1[];
extern const u8 Crystal_Text_NPCTradeAfterText2[];
extern const u8 Crystal_Text_NPCTradeAfterText3[];
extern const u8 Crystal_Text_NPCTradeAfterText4[];

// Crystal's TradeTexts: TRADE_DIALOG_* x TRADE_DIALOGSET_*
static const u8 *const sCrystalNPCTradeTexts[][4] = {
    {Crystal_Text_NPCTradeIntroText1, Crystal_Text_NPCTradeIntroText2, Crystal_Text_NPCTradeIntroText2, Crystal_Text_NPCTradeIntroText3},
    {Crystal_Text_NPCTradeCancelText1, Crystal_Text_NPCTradeCancelText2, Crystal_Text_NPCTradeCancelText2, Crystal_Text_NPCTradeCancelText3},
    {Crystal_Text_NPCTradeWrongText1, Crystal_Text_NPCTradeWrongText2, Crystal_Text_NPCTradeWrongText2, Crystal_Text_NPCTradeWrongText3},
    {Crystal_Text_NPCTradeCompleteText1, Crystal_Text_NPCTradeCompleteText2, Crystal_Text_NPCTradeCompleteText4, Crystal_Text_NPCTradeCompleteText3},
    {Crystal_Text_NPCTradeAfterText1, Crystal_Text_NPCTradeAfterText2, Crystal_Text_NPCTradeAfterText4, Crystal_Text_NPCTradeAfterText3},
};

static const u8 sText_TradeMale[] = _("♂");
static const u8 sText_TradeFemale[] = _("♀");

// VAR_0x8008: NPC_TRADE_*. Buffers Crystal's trade names (STR_VAR_1 the
// requested Pokémon with its gender sign, STR_VAR_2 the offered one, STR_VAR_3
// the requested one) and returns TRUE if this trade was already done.
u16 Crystal_NPCTradeInfo(void)
{
    const struct CrystalNPCTrade *trade = &sCrystalNPCTrades[gSpecialVar_0x8008];

    StringCopy(gStringVar2, gSpeciesNames[GetInGameTradeOfferedSpecies(trade->inGameTrade)]);
    StringCopy(gStringVar3, gSpeciesNames[trade->requestedSpecies]);
    StringCopy(gStringVar1, gSpeciesNames[trade->requestedSpecies]);
    if (trade->gender == TRADE_GENDER_MALE)
        StringAppend(gStringVar1, sText_TradeMale);
    else if (trade->gender == TRADE_GENDER_FEMALE)
        StringAppend(gStringVar1, sText_TradeFemale);
    return FlagGet(trade->flag);
}

// VAR_0x8009: TRADE_DIALOG_* (intro, cancel, wrong, complete, after) -> gStringVar4
void Crystal_NPCTradeText(void)
{
    const struct CrystalNPCTrade *trade = &sCrystalNPCTrades[gSpecialVar_0x8008];

    StringExpandPlaceholders(gStringVar4, sCrystalNPCTradeTexts[gSpecialVar_0x8009][trade->dialogSet]);
}

// VAR_0x8005: the party slot picked. TRUE if it is the Pokémon asked for; then the
// trade is marked done and VAR_0x8004 is set up for CreateInGameTradePokemon.
u16 Crystal_NPCTradeCheckMon(void)
{
    const struct CrystalNPCTrade *trade = &sCrystalNPCTrades[gSpecialVar_0x8008];
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8005];
    u8 gender;

    if (GetMonData(mon, MON_DATA_SPECIES2) != trade->requestedSpecies)
        return FALSE;
    gender = GetMonGender(mon);
    if (trade->gender == TRADE_GENDER_FEMALE && gender != MON_FEMALE)
        return FALSE;
    if (trade->gender == TRADE_GENDER_MALE && gender == MON_FEMALE)
        return FALSE;
    FlagSet(trade->flag);
    gSpecialVar_0x8004 = trade->inGameTrade;
    return TRUE;
}

// Buena's prize list (pokecrystal data/items/buena_prizes.asm), in the order of
// SCROLL_MULTI_BLUE_CARD_PRIZES. In: VAR_RESULT = menu index.
// Out: VAR_0x8006 = item, VAR_0x8007 = points; VAR_RESULT = FALSE for EXIT/B.
void Crystal_GetBuenaPrize(void)
{
    static const u16 sPrizes[][2] = {
        {ITEM_ULTRA_BALL, 2}, {ITEM_FULL_RESTORE, 2}, {ITEM_NUGGET, 3},
        {ITEM_RARE_CANDY, 3}, {ITEM_PROTEIN, 5}, {ITEM_IRON, 5},
        {ITEM_CARBOS, 5}, {ITEM_CALCIUM, 5}, {ITEM_HP_UP, 5},
    };
    if (gSpecialVar_Result >= ARRAY_COUNT(sPrizes))
    {
        gSpecialVar_Result = FALSE;
        return;
    }
    gSpecialVar_0x8006 = sPrizes[gSpecialVar_Result][0];
    gSpecialVar_0x8007 = sPrizes[gSpecialVar_Result][1];
    gSpecialVar_Result = TRUE;
}

// checkcellnum PHONE_BUENA
u16 Crystal_CheckBuenaCellNum(void)
{
    return CrystalPhoneHasContact(PHONE_CONTACT_BUENA);
}

// askforphonenumber PHONE_BUENA, after the yes/no in VAR_RESULT:
// 0 = registered, PHONE_CONTACTS_FULL (1), PHONE_CONTACT_REFUSED (2)
u16 Crystal_RegisterBuenaCellNum(void)
{
    if (!gSpecialVar_Result)
        return 2;
    if (CrystalPhoneHasContact(PHONE_CONTACT_BUENA) || CrystalPhoneAddContact(PHONE_CONTACT_BUENA))
        return 0;
    return 1;
}

// askforphonenumber for a number a story character gives (VAR_0x8008: Bill's),
// after the yes/no in VAR_RESULT: 0 = registered, PHONE_CONTACTS_FULL (1),
// PHONE_CONTACT_REFUSED (2)
u16 Crystal_RegisterCellNum(void)
{
    u16 contact = gSpecialVar_0x8008;

    if (!gSpecialVar_Result)
        return 2;
    if (CrystalPhoneHasContact(contact) || CrystalPhoneAddContact(contact))
        return 0;
    return 1;
}

// special SnorlaxAwake (engine/events/specials.asm): TRUE if the Poké Flute channel is
// playing (the Pokégear radio keeps its music after the Pokégear closes) and the player
// stands next to Vermilion's Snorlax.
u16 Crystal_SnorlaxAwake(void)
{
    static const s8 sProximityCoords[][2] = {
        {33, 8}, // left
        {34, 10}, // below
        {35, 10}, // below
        {36, 8}, // right
        {36, 9}, // right
    };
    u32 i;

    if (GetCurrentMapMusic() != MUS_POKE_FLUTE_RADIO)
        return FALSE;
    for (i = 0; i < ARRAY_COUNT(sProximityCoords); i++)
    {
        if (gSaveBlock1Ptr->pos.x == sProximityCoords[i][0] && gSaveBlock1Ptr->pos.y == sProximityCoords[i][1])
            return TRUE;
    }
    return FALSE;
}

// ---- Specials for events a Crystal guide sends the player to ----------------

// special FindPartyMonThatSpecies: is the species in VAR_RESULT in the party?
u16 Crystal_FindPartyMonThatSpecies(void)
{
    u8 i;

    for (i = 0; i < CalculatePlayerPartyCount(); i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES2) == gSpecialVar_Result)
            return TRUE;
    }
    return FALSE;
}

// special FindPartyMonThatSpeciesYourTrainerID: the same, and it must be the
// player's own (Elm asks to see the Togepi that hatched from his Egg).
u16 Crystal_FindPartyMonThatSpeciesYourTrainerID(void)
{
    u8 i;

    for (i = 0; i < CalculatePlayerPartyCount(); i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES2) == gSpecialVar_Result
         && (GetMonData(&gPlayerParty[i], MON_DATA_OT_ID) & 0xFFFF) == (GetPlayerIDAsU32() & 0xFFFF))
            return TRUE;
    }
    return FALSE;
}

// Mania's Shuckle (engine/events/shuckle.asm): SHUCKIE, Lv.15, holding a Berry,
// OT MANIA, ID 00518.
#define SHUCKIE_OT_ID 518
static const u8 sShuckieNickname[] = _("SHUCKIE");
static const u8 sShuckieOTName[] = _("MANIA");

// special GiveShuckle: FALSE if the party is full.
u16 Crystal_GiveShuckle(void)
{
    struct Pokemon *mon;
    u16 item = ITEM_BERRY;
    u8 gender = MALE;
    u8 count = CalculatePlayerPartyCount();
    u16 natNum;

    if (count >= PARTY_SIZE)
        return FALSE;
    mon = &gPlayerParty[count];
    CreateMon(mon, SPECIES_SHUCKLE, 15, 32, FALSE, 0, OT_ID_PRESET, SHUCKIE_OT_ID);
    SetMonData(mon, MON_DATA_NICKNAME, sShuckieNickname);
    SetMonData(mon, MON_DATA_OT_NAME, sShuckieOTName);
    SetMonData(mon, MON_DATA_OT_GENDER, &gender);
    SetMonData(mon, MON_DATA_HELD_ITEM, &item);
    CalculatePlayerPartyCount();
    natNum = SpeciesToNationalPokedexNum(SPECIES_SHUCKLE);
    GetSetPokedexFlag(natNum, FLAG_SET_SEEN);
    GetSetPokedexFlag(natNum, FLAG_SET_CAUGHT);
    FlagSet(FLAG_ENGINE_GOT_SHUCKIE_TODAY);
    return TRUE;
}

// special ReturnShuckie, after the party menu (slot in VAR_0x8004, 0xFF = cancelled).
// Crystal's values: 0 wrong Pokémon, 1 refused, 2 returned, 3 too happy to take
// back, 4 it is the player's last Pokémon able to battle.
u16 Crystal_ReturnShuckie(void)
{
    struct Pokemon *mon;
    u8 otName[PLAYER_NAME_LENGTH + 1];
    u8 slot = gSpecialVar_0x8004;

    if (slot >= CalculatePlayerPartyCount())
        return 1;
    mon = &gPlayerParty[slot];
    if (GetMonData(mon, MON_DATA_SPECIES2) != SPECIES_SHUCKLE
     || (GetMonData(mon, MON_DATA_OT_ID) & 0xFFFF) != SHUCKIE_OT_ID)
        return 0;
    GetMonData(mon, MON_DATA_OT_NAME, otName);
    if (StringCompareN(otName, sShuckieOTName, PLAYER_NAME_LENGTH) != 0)
        return 0;
    if (GetMonData(mon, MON_DATA_FRIENDSHIP) >= 150)
        return 3;
    if (CountPartyAliveNonEggMonsExcept(slot) == 0)
        return 4;
    ZeroMonData(mon);
    CompactPartySlots();
    CalculatePlayerPartyCount();
    return 2;
}

// special GiveDratini: the Dratini just given (last in the party) knows Wrap,
// Thunder Wave, Twister and ExtremeSpeed, or Leer instead of ExtremeSpeed if a
// question of the Dragon Master's quiz was answered wrong.
void Crystal_GiveDratiniMoves(void)
{
    u8 count = CalculatePlayerPartyCount();
    struct Pokemon *mon;

    if (count == 0)
        return;
    mon = &gPlayerParty[count - 1];
    if (GetMonData(mon, MON_DATA_SPECIES2) != SPECIES_DRATINI)
        return;
    if (FlagGet(FLAG_ANSWERED_DRAGON_MASTER_QUIZ_WRONG))
    {
        // the normal moves of a Lv.15 Dratini
        SetMonMoveSlot(mon, MOVE_WRAP, 0);
        SetMonMoveSlot(mon, MOVE_LEER, 1);
        SetMonMoveSlot(mon, MOVE_THUNDER_WAVE, 2);
        SetMonMoveSlot(mon, MOVE_TWISTER, 3);
    }
    else
    {
        SetMonMoveSlot(mon, MOVE_WRAP, 0);
        SetMonMoveSlot(mon, MOVE_THUNDER_WAVE, 1);
        SetMonMoveSlot(mon, MOVE_TWISTER, 2);
        SetMonMoveSlot(mon, MOVE_EXTREME_SPEED, 3);
    }
}
