/* Original Crystal DayCare adapter. Only explicitly tagged, originally empty
 * mail storage is used; legacy records remain on the inherited service path. */
#define CRYSTAL_DAYCARE_MAGIC 0x31424443
#define CRYSTAL_BREED_COMPATIBLE 1
#define CRYSTAL_BREED_READY 2
#define CRYSTAL_DAYCARE_MAN_ACTIVE 4
#define CRYSTAL_DAYCARE_LADY_ACTIVE 8
struct CrystalDaycareState
{
    struct BoxPokemon egg;
    u32 magic;
    u8 version, depositLevel[2], countdown, flags, mother, moveParent, reserved[3];
    u16 checksum;
};
typedef char CrystalDaycareStateFitsMail[(sizeof(struct CrystalDaycareState) <= 2 * sizeof(struct DayCareMail)) ? 1 : -1];
typedef char CrystalDaycareMailIs56[(sizeof(struct DayCareMail) == 56) ? 1 : -1];

static u16 CrystalDaycareStateChecksum(const struct CrystalDaycareState *state)
{
    const u8 *bytes = (const u8 *)state;
    u16 result = 0;
    u32 i;
    for (i = 0; i < sizeof(*state) - 2; i++) result += bytes[i];
    return result;
}

static bool8 CrystalDaycareLoad(struct DayCare *daycare, struct CrystalDaycareState *state)
{
    u8 i;
    if (!CheckSaveBlockMagic()) return FALSE;
    memcpy(state, &daycare->mons[0].mail, sizeof(struct DayCareMail));
    memcpy((u8 *)state + sizeof(struct DayCareMail), &daycare->mons[1].mail,
           sizeof(*state) - sizeof(struct DayCareMail));
    if (!(state->magic == CRYSTAL_DAYCARE_MAGIC && state->version == 1
        && state->checksum == CrystalDaycareStateChecksum(state)
        && state->depositLevel[0] <= 100 && state->depositLevel[1] <= 100
        && state->mother <= 1 && state->moveParent <= 1 && !(state->flags & ~15))) return FALSE;
    if ((state->flags & 3) == 3 || ((state->flags & 3) && (!state->depositLevel[0] || !state->depositLevel[1]))) return FALSE;
    for (i = 0; i < 2; i++)
    {
        /* Validate a copy: the inherited accessor marks a corrupt record. */
        struct BoxPokemon check = daycare->mons[i].mon;
        u16 species = GetBoxMonData(&check, MON_DATA_SPECIES);
        if (species > SPECIES_CELEBI || !!species != !!state->depositLevel[i]
         || GetBoxMonData(&check, MON_DATA_SANITY_IS_BAD_EGG)) return FALSE;
    }
    if (state->flags & 3)
    {
        struct BoxPokemon check = state->egg;
        u16 species = GetBoxMonData(&check, MON_DATA_SPECIES);
        if (!species || species > SPECIES_CELEBI || !GetBoxMonData(&check, MON_DATA_IS_EGG)
         || GetBoxMonData(&check, MON_DATA_SANITY_IS_BAD_EGG)) return FALSE;
    }
    return TRUE;
}

static void CrystalDaycareSave(struct DayCare *daycare, struct CrystalDaycareState *state)
{
    state->checksum = CrystalDaycareStateChecksum(state);
    memcpy(&daycare->mons[0].mail, state, sizeof(struct DayCareMail));
    memcpy(&daycare->mons[1].mail, (const u8 *)state + sizeof(struct DayCareMail),
           sizeof(*state) - sizeof(struct DayCareMail));
}

static bool8 CrystalDaycareEnsure(struct DayCare *daycare, struct CrystalDaycareState *state)
{
    u8 i, j;
    if (!CheckSaveBlockMagic()) return FALSE;
    if (CrystalDaycareLoad(daycare, state)) return TRUE;
    if (daycare->offspringPersonality || FlagGet(FLAG_PENDING_DAYCARE_EGG)) return FALSE;
    for (i = 0; i < 2; i++)
    {
        const u8 *mail = (const u8 *)&daycare->mons[i].mail;
        struct BoxPokemon check = daycare->mons[i].mon;
        if (GetBoxMonData(&check, MON_DATA_SPECIES) || daycare->mons[i].steps
         || GetBoxMonData(&check, MON_DATA_SANITY_IS_BAD_EGG)) return FALSE;
        for (j = 0; j < sizeof(struct DayCareMail); j++) if (mail[j]) return FALSE;
    }
    memset(state, 0, sizeof(*state));
    state->magic = CRYSTAL_DAYCARE_MAGIC;
    state->version = 1;
    CrystalDaycareSave(daycare, state);
    return TRUE;
}

bool8 CrystalDaycareServicesReady(void)
{
    struct CrystalDaycareState state;
    return CrystalDaycareEnsure(&gSaveBlock1Ptr->daycare, &state);
}

/* Menu eligibility is read-only. The event validates and refuses the Egg
 * after selection; never initialize or replace legacy records here. */
bool8 CrystalDaycareEggSelectionAllowed(void)
{
    struct CrystalDaycareState state;
    u16 slot = gSpecialVar_0x8006;
    if (slot > 1 || !CrystalDaycareLoad(&gSaveBlock1Ptr->daycare, &state)) return FALSE;
    return !state.depositLevel[slot] && !(state.flags & CRYSTAL_BREED_READY);
}

u8 CrystalDaycareGetSlotState(void)
{
    struct CrystalDaycareState state;
    u8 slot = gSpecialVar_0x8006;
    if (slot > 1 || !CrystalDaycareEnsure(&gSaveBlock1Ptr->daycare, &state)) return 255;
    if (state.flags & CRYSTAL_BREED_READY) return DAYCARE_EGG_WAITING;
    if (!state.depositLevel[slot])
    {
        gSpecialVar_0x8007 = slot == 1 && !(state.flags & CRYSTAL_DAYCARE_LADY_ACTIVE);
        state.flags |= slot == 1 ? CRYSTAL_DAYCARE_LADY_ACTIVE : CRYSTAL_DAYCARE_MAN_ACTIVE;
        CrystalDaycareSave(&gSaveBlock1Ptr->daycare, &state);
        return DAYCARE_NO_MONS;
    }
    GetBoxMonNickname(&gSaveBlock1Ptr->daycare.mons[slot].mon, gStringVar1);
    return DAYCARE_ONE_MON;
}

static struct CrystalBreedParent CrystalDaycareParent(struct BoxPokemon *mon)
{
    struct CrystalBreedParent p;
    p.species = GetBoxMonData(mon, MON_DATA_SPECIES);
    p.trainerId = GetBoxMonData(mon, MON_DATA_OT_ID); /* Original two-byte ID. */
    p.defense = GetBoxMonData(mon, MON_DATA_DEF_IV);
    p.special = GetBoxMonData(mon, MON_DATA_SPATK_IV);
    p.group1 = gBaseStats[p.species].eggGroup1;
    p.group2 = gBaseStats[p.species].eggGroup2;
    p.gender = CrystalBreedingGender(gBaseStats[p.species].genderRatio,
        GetBoxMonData(mon, MON_DATA_ATK_IV), GetBoxMonData(mon, MON_DATA_SPEED_IV));
    return p;
}

static u8 CrystalDaycareCompatibility(struct DayCare *daycare)
{
    struct CrystalBreedParent a, b;
    u16 one = GetBoxMonData(&daycare->mons[0].mon, MON_DATA_SPECIES);
    u16 two = GetBoxMonData(&daycare->mons[1].mon, MON_DATA_SPECIES);
    if (!one || one > SPECIES_CELEBI || !two || two > SPECIES_CELEBI) return 0;
    a = CrystalDaycareParent(&daycare->mons[0].mon);
    b = CrystalDaycareParent(&daycare->mons[1].mon);
    return CrystalBreedingCompatibility(&a, &b, SPECIES_DITTO, EGG_GROUP_UNDISCOVERED);
}

static bool8 CrystalMoveInList(u16 move, const u16 *list)
{
    while (*list) if (*list++ == move) return TRUE;
    return FALSE;
}

static bool8 CrystalParentKnows(struct BoxPokemon *parent, u16 move)
{
    u8 i;
    for (i = 0; i < 4; i++) if (GetBoxMonData(parent, MON_DATA_MOVE1 + i) == move) return TRUE;
    return FALSE;
}

static void CrystalRestoreOriginalPP(struct Pokemon *egg)
{
    u8 i;
    u8 bonuses = GetMonData(egg, MON_DATA_PP_BONUSES);
    for (i = 0; i < 4; i++)
    {
        u16 move = GetMonData(egg, MON_DATA_MOVE1 + i);
        u8 pp = move <= MOVE_BEAT_UP ? sCrystalBreedingMovePP[move] : 0;
        u8 extra = pp / 5;
        if (extra > 7) extra = 7; /* Original 40PP/three-Up maximum is 61. */
        pp += extra * ((bonuses >> (i * 2)) & 3);
        SetMonData(egg, MON_DATA_PP1 + i, &pp);
    }
}

static void CrystalInheritEggMoves(struct Pokemon *egg, struct DayCare *daycare, u8 parentId)
{
    u16 species = GetMonData(egg, MON_DATA_SPECIES);
    const struct CrystalDaycareSpecies *info = &sCrystalDaycareSpecies[species];
    u16 levelMoves[EGG_LVL_UP_MOVES_ARRAY_COUNT];
    u8 i, j, sharedParent = 1 - parentId;
    u16 count = GetLevelUpMovesBySpecies(species, levelMoves);
    /* GetBreedmonMovePointer picks Ditto even when GetHeritableMoves also
     * picked that same Ditto (the non-Ditto parent is female). */
    if (GetBoxMonData(&daycare->mons[0].mon, MON_DATA_SPECIES) == SPECIES_DITTO) sharedParent = 0;
    else if (GetBoxMonData(&daycare->mons[1].mon, MON_DATA_SPECIES) == SPECIES_DITTO) sharedParent = 1;
    for (i = 0; i < 4; i++)
    {
        u16 move = GetBoxMonData(&daycare->mons[parentId].mon, MON_DATA_MOVE1 + i);
        bool8 inherited = FALSE;
        if (!move) break; /* Original stops at the first empty parent slot. */
        inherited = CrystalMoveInList(move, info->eggMoves) || CrystalMoveInList(move, info->machineMoves);
        if (!inherited && CrystalParentKnows(&daycare->mons[sharedParent].mon, move))
            for (j = 0; j < count; j++) if (levelMoves[j] == move) inherited = TRUE;
        if (inherited && GiveMoveToMon(egg, move) == MON_HAS_MAX_MOVES)
            DeleteFirstMoveAndGiveMoveToMon(egg, move);
    }
    CrystalRestoreOriginalPP(egg);
}

static void CrystalDaycareInitBreeding(struct DayCare *daycare, struct CrystalDaycareState *state)
{
    struct CrystalBreedParent a, b;
    struct Pokemon egg;
    u16 species;
    u8 score = CrystalDaycareCompatibility(daycare);
    u8 byte, one, two, inherit, gender, cycles, isEgg = TRUE;
    u32 ivs;
    state->flags &= ~3;
    FlagClear(FLAG_PENDING_DAYCARE_EGG);
    if (score == 0 || score == 255) return;
    state->flags |= CRYSTAL_BREED_COMPATIBLE;
    do { byte = Random(); } while (byte < 150);
    state->countdown = byte;
    a = CrystalDaycareParent(&daycare->mons[0].mon);
    b = CrystalDaycareParent(&daycare->mons[1].mon);
    state->mother = a.species == SPECIES_DITTO ? 1 : b.species == SPECIES_DITTO ? 0 : a.gender == 1 ? 0 : 1;
    state->moveParent = 1 - state->mother;
    if (a.species == SPECIES_DITTO || b.species == SPECIES_DITTO)
    {
        u8 nonDitto = a.species == SPECIES_DITTO ? 1 : 0;
        u8 nonDittoGender = nonDitto ? b.gender : a.gender;
        state->moveParent = nonDittoGender == 1 ? 1 - nonDitto : nonDitto;
    }
    species = sCrystalDaycareSpecies[state->mother ? b.species : a.species].base;
    if (species == SPECIES_NIDORAN_F && (u8)Random() >= 128) species = SPECIES_NIDORAN_M;
    CreateMon(&egg, species, 5, 0, PERSONALITY_FIXED, 0, OT_ID_PLAYER_ID, 0);
    CrystalInheritEggMoves(&egg, daycare, state->moveParent);
    one = Random(); two = Random();
    inherit = 255;
    if (a.species == SPECIES_DITTO) inherit = 0;
    else if (b.species == SPECIES_DITTO) inherit = 1;
    else
    {
        gender = CrystalBreedingGender(gBaseStats[species].genderRatio, one >> 4, two >> 4);
        if (gender != 255) inherit = gender == 1 ? 1 - state->mother : state->mother;
    }
    if (inherit != 255)
    {
        struct CrystalBreedParent *parent = inherit ? &b : &a;
        one = (one & 0xF0) | parent->defense;
        two = (two & 0xF8) | (parent->special & 7);
    }
    ivs = ((u32)(one >> 4) << 5) | ((u32)(one & 15) << 10)
        | ((u32)(two >> 4) << 15) | ((u32)(two & 15) << 20);
    SetMonData(&egg, MON_DATA_IVS, &ivs);
    /* Radiant Crystal: a bred egg gets the same extra 1-in-500 shiny roll as
     * wild, static and gift Pokemon, on top of Crystal's own DV inheritance.
     * The roll is made here, once, when the egg is conceived; the result is
     * stored as shiny DVs in the buffered egg. */
    if (RollEncounterShiny())
        MakeMonCrystalShiny(&egg);
    cycles = gBaseStats[species].eggCycles;
    SetMonData(&egg, MON_DATA_FRIENDSHIP, &cycles);
    SetMonData(&egg, MON_DATA_NICKNAME, gText_EggNickname);
    SetMonData(&egg, MON_DATA_IS_EGG, &isEgg);
    state->egg = egg.box;
}

/* Return TRUE once this original mode handled the step. A legacy/unknown
 * DayCare is left untouched and continues through the old adapter. */
static bool8 CrystalDaycareCountedStep(struct DayCare *daycare)
{
    struct CrystalDaycareState state;
    u8 i;
    if (!CrystalDaycareEnsure(daycare, &state)) return FALSE;
    for (i = 0; i < 2; i++)
    {
        if (state.depositLevel[i] && state.depositLevel[i] < 100)
        {
            u32 experience = GetBoxMonData(&daycare->mons[i].mon, MON_DATA_EXP);
            experience = CrystalDaycareExperienceStep(experience, state.depositLevel[i]);
            SetBoxMonData(&daycare->mons[i].mon, MON_DATA_EXP, &experience);
        }
    }
    if (state.flags & CRYSTAL_BREED_COMPATIBLE)
    {
        state.countdown--;
        if (state.countdown == 0)
        {
            u8 score;
            state.countdown = Random();
            score = CrystalDaycareCompatibility(daycare);
            if ((u8)Random() < CrystalBreedingThreshold(score))
            {
                state.flags = (state.flags & ~3) | CRYSTAL_BREED_READY;
                FlagSet(FLAG_PENDING_DAYCARE_EGG);
            }
        }
    }
    CrystalDaycareSave(daycare, &state);
    return TRUE;
}

/* Result0 cancellation/unsupported,1 valid,2 Egg,3 Mail,4 last usable. */
u8 CrystalDaycareValidateDeposit(void)
{
    struct CrystalDaycareState state;
    u8 i, selected = GetCursorSelectionMonId();
    u8 slot = gSpecialVar_0x8006;
    if (slot > 1 || selected >= gPlayerPartyCount || !CrystalDaycareEnsure(&gSaveBlock1Ptr->daycare, &state)
     || state.depositLevel[slot] || (state.flags & CRYSTAL_BREED_READY)) return 0;
    if (!GetMonData(&gPlayerParty[selected], MON_DATA_SPECIES)
     || GetMonData(&gPlayerParty[selected], MON_DATA_SPECIES) > SPECIES_CELEBI
     || GetMonData(&gPlayerParty[selected], MON_DATA_SANITY_IS_BAD_EGG)) return 0;
    if (GetMonData(&gPlayerParty[selected], MON_DATA_IS_EGG)) return 2;
    for (i = 0; i < gPlayerPartyCount; i++)
        if (i != selected && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG)
         && GetMonData(&gPlayerParty[i], MON_DATA_HP)) return MonHasMail(&gPlayerParty[selected]) ? 3 : 1;
    return 4;
}

static bool8 CrystalDaycareDeposit(struct DayCare *daycare, struct Pokemon *mon, u8 slot)
{
    struct CrystalDaycareState state;
    if (slot > 1 || CrystalDaycareValidateDeposit() != 1 || !CrystalDaycareLoad(daycare, &state)) return FALSE;
    daycare->mons[slot].mon = mon->box;
    state.depositLevel[slot] = GetMonData(mon, MON_DATA_LEVEL);
    ZeroMonData(mon);
    CompactPartySlots();
    CalculatePlayerPartyCount();
    CrystalDaycareInitBreeding(daycare, &state);
    CrystalDaycareSave(daycare, &state);
    return TRUE;
}

static u8 CrystalDaycareGainedLevels(struct DayCare *daycare, u8 slot)
{
    struct CrystalDaycareState state;
    u16 species;
    u8 after;
    if (slot > 1 || !CrystalDaycareLoad(daycare, &state) || !state.depositLevel[slot]) return 0;
    species = GetBoxMonData(&daycare->mons[slot].mon, MON_DATA_SPECIES);
    after = CrystalDaycareLevelFromExperience(gBaseStats[species].growthRate,
        GetBoxMonData(&daycare->mons[slot].mon, MON_DATA_EXP));
    return after >= state.depositLevel[slot] ? after - state.depositLevel[slot] : 0;
}

static u16 CrystalDaycareWithdraw(struct DayCare *daycare, u8 slot)
{
    struct CrystalDaycareState state;
    struct Pokemon mon;
    u16 species, move, hp;
    u8 level, target, first;
    u32 experience, status = 0;
    if (slot > 1 || gPlayerPartyCount >= PARTY_SIZE || !CrystalDaycareLoad(daycare, &state)
     || !state.depositLevel[slot] || (state.flags & CRYSTAL_BREED_READY)) return 0;
    species = GetBoxMonData(&daycare->mons[slot].mon, MON_DATA_SPECIES);
    target = CrystalDaycareLevelFromExperience(gBaseStats[species].growthRate,
        GetBoxMonData(&daycare->mons[slot].mon, MON_DATA_EXP));
    BoxMonToMon(&daycare->mons[slot].mon, &mon);
    for (level = state.depositLevel[slot] + 1; level <= target; level++)
    {
        SetMonData(&mon, MON_DATA_LEVEL, &level);
        first = TRUE;
        while ((move = MonTryLearningNewMove(&mon, first)) != 0)
        {
            first = FALSE;
            if (move == MON_HAS_MAX_MOVES) DeleteFirstMoveAndGiveMoveToMon(&mon, gMoveToLearn);
        }
    }
    SetMonData(&mon, MON_DATA_LEVEL, &target);
    experience = CrystalDaycareLevelExperience(gBaseStats[species].growthRate, target);
    SetMonData(&mon, MON_DATA_EXP, &experience); /* Literal HealPartyMon loss. */
    SetMonData(&mon, MON_DATA_STATUS, &status);
    CrystalRestoreOriginalPP(&mon);
    CalculateMonStats(&mon);
    hp = GetMonData(&mon, MON_DATA_MAX_HP);
    SetMonData(&mon, MON_DATA_HP, &hp);
    GetBoxMonNickname(&daycare->mons[slot].mon, gStringVar1);
    gPlayerParty[gPlayerPartyCount++] = mon;
    ZeroBoxMonData(&daycare->mons[slot].mon);
    state.depositLevel[slot] = 0;
    state.flags &= ~3;
    FlagClear(FLAG_PENDING_DAYCARE_EGG);
    CrystalDaycareSave(daycare, &state);
    return species;
}

static bool8 CrystalDaycareGiveBufferedEgg(struct DayCare *daycare)
{
    struct CrystalDaycareState state;
    struct Pokemon egg;
    u16 hp = 0;
    if (gPlayerPartyCount >= PARTY_SIZE || !CrystalDaycareLoad(daycare, &state)
     || !(state.flags & CRYSTAL_BREED_READY)) return FALSE;
    BoxMonToMon(&state.egg, &egg);
    SetMonData(&egg, MON_DATA_HP, &hp);
    gPlayerParty[gPlayerPartyCount++] = egg;
    CrystalDaycareInitBreeding(daycare, &state);
    CrystalDaycareSave(daycare, &state);
    return TRUE;
}


/* Original Route34 yard inspection. Read copies because the inherited
 * accessor marks corrupt records. No party/DayCare/countdown/RNG writes. */
/* The object and reflection code ask this several times a frame while the
 * yard is on screen, and each answer decrypted and checksummed the parent
 * three times: the game ran at a third of its speed there. The answer is kept
 * until the stored Pokemon changes (its unencrypted header: personality, OT,
 * egg bits, checksum, which changes with any write to its data). */
static EWRAM_DATA struct
{
    const struct BoxPokemon *mon;
    u32 personality, otId;
    u16 checksum, species;
    u8 bits, known;
} sCrystalYardParent[2] = {0};

u16 CrystalDaycareYardParentSpecies(u8 slot)
{
    struct BoxPokemon check;
    const struct BoxPokemon *mon;
    const u8 *bits;
    u16 species;
    if (slot > 1 || !CheckSaveBlockMagic()) return SPECIES_NONE;
    mon = &gSaveBlock1Ptr->daycare.mons[slot].mon;
    bits = (const u8 *)mon + offsetof(struct BoxPokemon, language) + 1; /* bad egg / has species / egg */
    if (sCrystalYardParent[slot].known && sCrystalYardParent[slot].mon == mon
     && sCrystalYardParent[slot].personality == mon->personality
     && sCrystalYardParent[slot].otId == mon->otId
     && sCrystalYardParent[slot].checksum == mon->checksum
     && sCrystalYardParent[slot].bits == *bits)
        return sCrystalYardParent[slot].species;
    check = *mon;
    species = GetBoxMonData(&check, MON_DATA_SPECIES);
    if (!species || species > SPECIES_CELEBI
     || GetBoxMonData(&check, MON_DATA_SANITY_IS_BAD_EGG)
     || GetBoxMonData(&check, MON_DATA_IS_EGG)) species = SPECIES_NONE;
    sCrystalYardParent[slot].mon = mon;
    sCrystalYardParent[slot].personality = mon->personality;
    sCrystalYardParent[slot].otId = mon->otId;
    sCrystalYardParent[slot].checksum = mon->checksum;
    sCrystalYardParent[slot].bits = *bits;
    sCrystalYardParent[slot].species = species;
    sCrystalYardParent[slot].known = TRUE;
    return species;
}

void CrystalDaycareRefreshYard(void)
{
    u8 slot;
    if (!CheckSaveBlockMagic()) return;
    for (slot = 0; slot < 2; slot++)
    {
        u16 flag = slot ? FLAG_HIDE_CRYSTAL_DAYCARE_MON_2 : FLAG_HIDE_CRYSTAL_DAYCARE_MON_1;
        if (CrystalDaycareYardParentSpecies(slot)) FlagClear(flag);
        else FlagSet(flag);
    }
}

u16 CrystalDaycarePrepareYardTalk(void)
{
    u8 slot = gSpecialVar_0x8006;
    u16 species = CrystalDaycareYardParentSpecies(slot);
    if (species)
    {
        struct BoxPokemon check = gSaveBlock1Ptr->daycare.mons[slot].mon;
        GetBoxMonNickname(&check, gStringVar1);
    }
    return species;
}

u8 CrystalDaycarePrepareYardCompatibility(void)
{
    u8 slot = gSpecialVar_0x8006;
    u8 score, i;
    struct BoxPokemon check;
    if (slot > 1 || !CrystalDaycareYardParentSpecies(slot)
     || !CrystalDaycareYardParentSpecies(1 - slot)) return 255;
    for (i = 0; i < 2; i++)
    {
        check = gSaveBlock1Ptr->daycare.mons[i].mon;
        if (GetBoxMonData(&check, MON_DATA_ATK_IV) > 15
         || GetBoxMonData(&check, MON_DATA_DEF_IV) > 15
         || GetBoxMonData(&check, MON_DATA_SPEED_IV) > 15
         || GetBoxMonData(&check, MON_DATA_SPATK_IV) > 15) return 255;
    }
    check = gSaveBlock1Ptr->daycare.mons[1 - slot].mon;
    GetBoxMonNickname(&check, gStringVar1); /* Original buffers OTHER nickname. */
    score = CrystalDaycareCompatibility(&gSaveBlock1Ptr->daycare);
    if (score == 255) return 0;
    if (score == 0) return 1;
    if (score >= 230) return 2;
    if (score >= 70) return 3;
    return 4;
}
