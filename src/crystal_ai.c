// C port of Pokémon Crystal's trainer AI (pokecrystal engine/battle/ai):
// move scoring layers (move.asm, scoring.asm, redundant.asm), switching
// (switch.asm) and item use (items.asm). The original logic, thresholds,
// random draws and documented bugs are kept. Crystal state is read from
// the engine's equivalents; see porting/crystal_trainers/README.md.
#include "global.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_anim.h"
#include "battle_setup.h"
#include "battle_script_commands.h"
#include "crystal_ai.h"
#include "crystal_battle_math.h"
#include "crystal_trainers.h"
#include "crystal_whitney_ai.h"
#include "data.h"
#include "item.h"
#include "pokemon.h"
#include "random.h"
#include "constants/abilities.h"
#include "constants/battle_move_effects.h"
#include "constants/crystal_move_effects.h"
#include "constants/crystal_trainer_classes.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"

#define BATTLE_HISTORY ((struct BattleHistory *)(gBattleResources->battleHistory))

struct CrystalMove
{
    u8 effect, power, type, accuracy, pp, chance;
};

#include "data/crystal_moves.h"

#define PERCENT(x) ((x) * 255 / 100)
#define EFFECTIVE 10
#define BASE_STAT_LEVEL 7
#define MAX_STAT_LEVEL 13
#define BASE_AI_SWITCH_SCORE 10
#define NO_EFFECT 0xFF
// Original stat levels run 1..13 around 7; the engine's stages 0..12 around 6.
#define LEVEL(battler, stat) (gBattleMons[battler].statStages[stat] + 1)
#define IS_SPECIAL_TYPE(type) ((type) >= TYPE_FIRE)

static EWRAM_DATA u8 sAI = 0;      // the enemy battler, wEnemyMon
static EWRAM_DATA u8 sPlayer = 0;  // the player's battler, wBattleMon
static EWRAM_DATA u8 *sScore = NULL;  // wEnemyAIMoveScores
static EWRAM_DATA bool8 sEnemyFaster = FALSE;
// wEnemyMoveStruct type: CheckTypeMatchup ignores the type it is handed and
// reads this instead (docs/bugs_and_glitches.md, "AI makes a false
// assumption about CheckTypeMatchup").
static EWRAM_DATA u8 sBugMoveType = 0;
static EWRAM_DATA struct CrystalMove sOtherMove = {0};
// The move each Crystal-AI battler chose at the start of the turn.
static EWRAM_DATA u8 sChosenMoveSlot[MAX_BATTLERS_COUNT] = {0};
static EWRAM_DATA bool8 sHasChosenMove[MAX_BATTLERS_COUNT] = {0};

static u8 Rand8(void)
{
    return Random();
}

static bool8 AI_50_50(void)
{
    return Rand8() < PERCENT(50) + 1;
}

static bool8 AI_80_20(void)
{
    return Rand8() < PERCENT(20) - 1;
}

static const struct CrystalMove *GetCrystalMove(u16 move)
{
    if (move <= MOVE_BEAT_UP)
        return &gCrystalMoves[move];
    // A Gen III move the player's mon learned later: no Crystal effect.
    sOtherMove.effect = NO_EFFECT;
    sOtherMove.power = gBattleMoves[move].power;
    sOtherMove.type = gBattleMoves[move].type;
    sOtherMove.accuracy = gBattleMoves[move].accuracy * 255 / 100;
    sOtherMove.pp = gBattleMoves[move].pp;
    sOtherMove.chance = 0;
    return &sOtherMove;
}

static bool8 InByteList(const u8 *list, u16 value)
{
    for (; *list != 0xFF; list++)
        if (*list == value)
            return TRUE;
    return FALSE;
}

// CheckTypeMatchup: 10 is neutral. `identified` is the Foresight flag the
// original reads from the opponent of the side whose turn it is.
static u8 TypeMatchup(u8 type, u8 type1, u8 type2, bool8 identified)
{
    u16 i;
    u8 result = EFFECTIVE;
    for (i = 0; gTypeEffectiveness[i] != TYPE_ENDTABLE; i += 3)
    {
        if (gTypeEffectiveness[i] == TYPE_FORESIGHT)
        {
            if (identified)
                break;
            continue;
        }
        if (gTypeEffectiveness[i] == type
         && (gTypeEffectiveness[i + 1] == type1 || gTypeEffectiveness[i + 1] == type2))
            result = result * gTypeEffectiveness[i + 2] / 10;
    }
    return result;
}

static bool8 PlayerIdentified(void)
{
    return (gBattleMons[sPlayer].status2 & STATUS2_FORESIGHT) != 0;
}

// BattleCheckTypeMatchup on the enemy's turn: move type against the player.
static u8 EnemyMoveMatchup(u8 type)
{
    return TypeMatchup(type, gBattleMons[sPlayer].type1, gBattleMons[sPlayer].type2, PlayerIdentified());
}

// The bugged CheckTypeMatchup the switch and Encore code use.
static u8 BuggedMatchup(u8 type1, u8 type2)
{
    return TypeMatchup(sBugMoveType, type1, type2, PlayerIdentified());
}

// wBattleMonStatus/wEnemyMonStatus: Crystal keeps Toxic as a substatus on
// top of the ordinary poison bit; the other bits share the engine layout.
static u8 CrystalStatus(u8 battler)
{
    u32 status = gBattleMons[battler].status1;
    u8 result = status & (STATUS1_SLEEP | STATUS1_POISON | STATUS1_BURN | STATUS1_FREEZE | STATUS1_PARALYSIS);
    if (status & STATUS1_TOXIC_POISON)
        result |= STATUS1_POISON;
    return result;
}

static bool8 IsBadlyPoisoned(u8 battler)
{
    return (gBattleMons[battler].status1 & STATUS1_TOXIC_POISON) != 0;
}

static bool8 IsConfused(u8 battler)
{
    return (gBattleMons[battler].status2 & STATUS2_CONFUSION) != 0;
}

static bool8 InLove(u8 battler)
{
    return (gBattleMons[battler].status2 & STATUS2_INFATUATION) != 0;
}

static bool8 IsRollingOut(u8 battler)
{
    return gDisableStructs[battler].rolloutTimer != 0;
}

static u8 RolloutCount(u8 battler)
{
    // Crystal counts hits up from 0; the engine counts down from 5.
    return IsRollingOut(battler) ? 5 - gDisableStructs[battler].rolloutTimer : 0;
}

static bool8 HasLeechSeed(u8 battler)
{
    return (gStatuses3[battler] & STATUS3_LEECHSEED) != 0;
}

static bool8 IsLockedOn(u8 battler)
{
    return (gStatuses3[battler] & STATUS3_ALWAYS_HITS) != 0;
}

static bool8 IsWrapped(u8 battler)
{
    return (gBattleMons[battler].status2 & STATUS2_WRAPPED) != 0;
}

// SUBSTATUS_IN_LOVE | ROLLOUT | IDENTIFIED | NIGHTMARE
static bool8 PlayerSubStatus1Trap(void)
{
    return InLove(sPlayer) || IsRollingOut(sPlayer)
        || (gBattleMons[sPlayer].status2 & (STATUS2_FORESIGHT | STATUS2_NIGHTMARE));
}

static u8 TurnsTaken(u8 battler)
{
    return gDisableStructs[battler].crystalTurnsTaken;
}

static bool8 AtMaxHP(u8 battler)
{
    return gBattleMons[battler].hp == gBattleMons[battler].maxHP;
}

// AICheck*HalfHP / QuarterHP set carry when HP is ABOVE the fraction. The
// shifted HP is a 16-bit value, as in the original.
static bool8 AboveHalfHP(u8 battler)
{
    return gBattleMons[battler].maxHP < (u16)(gBattleMons[battler].hp * 2);
}

static bool8 AboveQuarterHP(u8 battler)
{
    return gBattleMons[battler].maxHP < (u16)(gBattleMons[battler].hp * 4);
}

static bool8 IsType(u8 battler, u8 type)
{
    return gBattleMons[battler].type1 == type || gBattleMons[battler].type2 == type;
}

static u16 PartyHP(struct Pokemon *mon)
{
    if (GetMonData(mon, MON_DATA_SPECIES, NULL) == SPECIES_NONE)
        return 0;
    return GetMonData(mon, MON_DATA_HP, NULL);
}

static u8 PartyCount(struct Pokemon *party)
{
    u8 i;
    for (i = 0; i < PARTY_SIZE; i++)
        if (GetMonData(&party[i], MON_DATA_SPECIES, NULL) == SPECIES_NONE)
            break;
    return i;
}

// AICheckLastPlayerMon: TRUE (z) when no other player mon can battle.
static bool8 IsLastPlayerMon(void)
{
    u8 i, count = PartyCount(gPlayerParty);
    for (i = 0; i < count; i++)
    {
        if (i == gBattlerPartyIndexes[sPlayer])
            continue;
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES2, NULL) != SPECIES_EGG && PartyHP(&gPlayerParty[i]))
            return FALSE;
    }
    return TRUE;
}

static bool8 EnemyHasMoveEffect(u8 effect)
{
    u8 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i];
        if (move == MOVE_NONE)
            break;
        if (GetCrystalMove(move)->effect == effect)
            return TRUE;
    }
    return FALSE;
}

static bool8 EnemyHasMoveInList(const u8 *list)
{
    u8 i;
    for (; *list != 0xFF; list++)
        for (i = 0; i < MAX_MON_MOVES; i++)
            if (gBattleMons[sAI].moves[i] == *list)
                return TRUE;
    return FALSE;
}

// wPlayerUsedMoves
static u16 PlayerUsedMove(u8 i)
{
    return BATTLE_HISTORY->usedMoves[sPlayer].moves[i];
}

static u16 LastPlayerMove(void)
{
    return gLastMoves[sPlayer] <= MOVE_BEAT_UP ? gLastMoves[sPlayer] : MOVE_NONE;
}

static u16 LastPlayerCounterMove(void)
{
    return gLastResultingMoves[sPlayer] <= MOVE_BEAT_UP ? gLastResultingMoves[sPlayer] : MOVE_NONE;
}

static void Discourage(u8 *score)
{
    *score += 10;
}

static void Add(u8 *score, s8 amount)
{
    *score += amount;
}

// AIDamageCalc: base damage with STAB and type matchups, no random factor.
static u16 AIDamageCalc(u16 move)
{
    const struct CrystalMove *data = GetCrystalMove(move);
    u16 damage;
    u16 savedMove, savedPower, savedDynamic;
    s32 savedDamage;
    u8 savedType, savedCrit, savedMultiplier, savedFlags;

    if (InByteList(sCrystalConstantDamageEffects, data->effect))
    {
        if (data->effect == CRYSTAL_EFFECT_LEVEL_DAMAGE)
            return gBattleMons[sAI].level;
        if (data->effect == CRYSTAL_EFFECT_PSYWAVE)
        {
            u8 level = gBattleMons[sAI].level, max = level + level / 2, r;
            if (max <= 1)
                return 1; // the original never ends here; no trainer mon is this low
            do
                r = Rand8();
            while (r == 0 || r >= max);
            return r;
        }
        if (data->effect == CRYSTAL_EFFECT_SUPER_FANG)
        {
            damage = gBattleMons[sPlayer].hp / 2;
            return damage ? damage : 1;
        }
        return data->power;
    }
    savedMove = gCurrentMove; savedPower = gBattleMovePower; savedDynamic = gDynamicBasePower;
    savedDamage = gBattleMoveDamage; savedType = gBattleStruct->dynamicMoveType;
    savedCrit = gCritMultiplier; savedMultiplier = gBattleScripting.dmgMultiplier; savedFlags = gMoveResultFlags;
    gCurrentMove = move; gDynamicBasePower = 0; gBattleStruct->dynamicMoveType = 0;
    gCritMultiplier = 1; gBattleScripting.dmgMultiplier = 1; gMoveResultFlags = 0;
    AI_CalcDmg(sAI, sPlayer);
    TypeCalc(move, sAI, sPlayer);
    damage = (gMoveResultFlags & MOVE_RESULT_DOESNT_AFFECT_FOE) ? 0 : gBattleMoveDamage;
    gCurrentMove = savedMove; gBattleMovePower = savedPower; gDynamicBasePower = savedDynamic;
    gBattleMoveDamage = savedDamage; gBattleStruct->dynamicMoveType = savedType;
    gCritMultiplier = savedCrit; gBattleScripting.dmgMultiplier = savedMultiplier; gMoveResultFlags = savedFlags;
    return damage;
}

// ---------------------------------------------------------------------------
// switch.asm helpers used by both scoring and switching. Party masks use the
// original bit order: party slot 0 is bit 5.
// ---------------------------------------------------------------------------
#define SLOT_BIT(i) (0x20 >> (i))

static u8 FirstSlotInMask(u8 mask)
{
    u8 i;
    for (i = 0; i < PARTY_SIZE; i++)
        if (mask & SLOT_BIT(i))
            return i;
    return PARTY_SIZE;
}

// CheckPlayerMoveTypeMatchups: wEnemyAISwitchScore, 10 is neutral and
// lower means the enemy is worse off.
static u8 CheckPlayerMoveTypeMatchups(void)
{
    u8 score = BASE_AI_SWITCH_SCORE;
    u8 i, e = 0, c = 0, matchup;
    bool8 done = FALSE;
    u8 enemy1 = gBattleMons[sAI].type1, enemy2 = gBattleMons[sAI].type2;

    if (PlayerUsedMove(0) == MOVE_NONE)
    {
        if (BuggedMatchup(enemy1, enemy2) >= EFFECTIVE + 1)
            score--;
        if (gBattleMons[sPlayer].type2 != gBattleMons[sPlayer].type1
         && BuggedMatchup(enemy1, enemy2) >= EFFECTIVE + 1)
            score--;
    }
    else
    {
        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            u16 move = PlayerUsedMove(i);
            if (move == MOVE_NONE)
                break;
            if (GetCrystalMove(move)->power == 0)
                continue;
            matchup = BuggedMatchup(enemy1, enemy2);
            if (matchup >= EFFECTIVE + 1)
            {
                score--;
                done = TRUE;
                break;
            }
            if (matchup == 0)
                continue;
            if (matchup >= EFFECTIVE)
                e = 2;
            else if (e < 1)
                e = 1;
        }
        if (!done && e != 2)
        {
            score++;
            if (e == 0)
                score++;
        }
    }

    // .CheckEnemyMoveMatchups
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i];
        if (move == MOVE_NONE)
            break;
        if (GetCrystalMove(move)->power == 0)
            continue;
        matchup = BuggedMatchup(gBattleMons[sPlayer].type1, gBattleMons[sPlayer].type2);
        if (matchup == 0)
            continue;
        c++;
        if (matchup < EFFECTIVE)
            continue;
        c += 5;
        if (matchup == EFFECTIVE)
            continue;
        c = 100;
    }
    if (c == 0)
        score -= 2;
    else if (c < 5)
        score--;
    else if (c >= 100)
        score++;
    return score;
}

// FindAliveEnemyMons: other enemy mons that can battle. Returns 0 for carry.
static u8 FindAliveEnemyMons(void)
{
    u8 i, count = PartyCount(gEnemyParty), mask = 0;
    if (count < 2)
        return 0;
    for (i = 0; i < count; i++)
        if (i != gBattlerPartyIndexes[sAI] && PartyHP(&gEnemyParty[i]))
            mask |= SLOT_BIT(i);
    return mask;
}

static u8 FindEnemyMonsWithAtLeastQuarterMaxHP(u8 mask)
{
    u8 i, count = PartyCount(gEnemyParty), result = 0;
    for (i = 0; i < count; i++)
    {
        // The original "divides by 4" with srl c / rl b, which shuffles the
        // low bits into the high byte instead of shifting the 16-bit value.
        u16 hp = PartyHP(&gEnemyParty[i]);
        u8 hi = hp >> 8, lo = hp & 0xFF, carry, n;
        for (n = 0; n < 2; n++)
        {
            carry = lo & 1;
            lo >>= 1;
            hi = (hi << 1) | carry;
        }
        if (GetMonData(&gEnemyParty[i], MON_DATA_MAX_HP, NULL) < ((hi << 8) | lo))
            result |= SLOT_BIT(i);
    }
    return mask & result;
}

static u8 FindEnemyMonsThatResistPlayer(u8 mask)
{
    u8 i, count = PartyCount(gEnemyParty), result = 0;
    for (i = 0; i < count; i++)
    {
        u16 species = GetMonData(&gEnemyParty[i], MON_DATA_SPECIES, NULL);
        // Every branch reads the same bugged matchup against the base types.
        if (BuggedMatchup(gBaseStats[species].type1, gBaseStats[species].type2) < EFFECTIVE + 1)
            result |= SLOT_BIT(i);
    }
    return mask & result;
}

// FindEnemyMonsWithASuperEffectiveMove: returns wEnemyAISwitchScore (a slot
// or 0xFF) and sets *e. e is not reset between mons, as in the original.
static u8 FindEnemyMonsWithASuperEffectiveMove(u8 mask, u8 *eOut)
{
    u8 i, j, e = 0, d = 0;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (!(mask & SLOT_BIT(i)))
            continue;
        for (j = 0; j < MAX_MON_MOVES; j++)
        {
            u16 move = GetMonData(&gEnemyParty[i], MON_DATA_MOVE1 + j, NULL);
            u8 matchup;
            if (move == MOVE_NONE)
                break;
            if (GetCrystalMove(move)->power == 0)
                continue;
            matchup = BuggedMatchup(gBattleMons[sPlayer].type1, gBattleMons[sPlayer].type2);
            if (matchup < EFFECTIVE)
                continue;
            e = 1;
            if (matchup < EFFECTIVE + 1)
                continue;
            e = 2;
            break;
        }
        if (e == 2)
        {
            *eOut = e;
            return i;
        }
        if (e == 1)
            d |= SLOT_BIT(i);
    }
    *eOut = e;
    if (d == 0)
        return 0xFF;
    return FirstSlotInMask(d);
}

static u8 FindAliveEnemyMonsWithASuperEffectiveMove(u8 mask, u8 *e)
{
    u8 i, alive = 0;
    for (i = 0; i < PARTY_SIZE; i++)
        if (PartyHP(&gEnemyParty[i]))
            alive |= SLOT_BIT(i);
    return FindEnemyMonsWithASuperEffectiveMove(alive & mask, e);
}

static u8 FindEnemyMonsImmuneToLastCounterMove(void)
{
    u8 i, count = PartyCount(gEnemyParty), result = 0;
    u16 counter = LastPlayerCounterMove();
    for (i = 0; i < count; i++)
    {
        u16 species;
        if (i == gBattlerPartyIndexes[sAI] || !PartyHP(&gEnemyParty[i]))
            continue;
        if (GetCrystalMove(counter)->power == 0)
            continue;
        species = GetMonData(&gEnemyParty[i], MON_DATA_SPECIES, NULL);
        if (BuggedMatchup(gBaseStats[species].type1, gBaseStats[species].type2) == 0)
            result |= SLOT_BIT(i);
    }
    return result;
}

// CheckAbleToSwitch: wEnemySwitchMonParam (chance in the high nibble, party
// slot in the low nibble).
static u8 CheckAbleToSwitch(void)
{
    u8 mask, score, e, b;

    if (!FindAliveEnemyMons())
        return 0;
    // Crystal's Perish count is one above the engine's timer.
    if ((gStatuses3[sAI] & STATUS3_PERISH_SONG) && gDisableStructs[sAI].perishSongTimer == 0)
    {
        mask = FindAliveEnemyMons();
        mask = FindEnemyMonsWithAtLeastQuarterMaxHP(mask);
        mask = FindEnemyMonsThatResistPlayer(mask);
        score = FindAliveEnemyMonsWithASuperEffectiveMove(mask, &e);
        if (e == 2)
            return score + 0x30;
        return FirstSlotInMask(FindAliveEnemyMons()) + 0x30;
    }

    if (CheckPlayerMoveTypeMatchups() >= 11)
        return 0;

    if (LastPlayerCounterMove() != MOVE_NONE)
    {
        mask = FindEnemyMonsImmuneToLastCounterMove();
        if (mask != 0)
        {
            score = FindEnemyMonsWithASuperEffectiveMove(mask, &e);
            if (score == 0xFF)
                return 0;
            b = score;
            if (e != 2)
            {
                if (CheckPlayerMoveTypeMatchups() >= BASE_AI_SWITCH_SCORE)
                    return 0;
                return b + 0x10;
            }
            if (CheckPlayerMoveTypeMatchups() >= BASE_AI_SWITCH_SCORE)
                return b + 0x10;
            return b + 0x20;
        }
    }

    if (CheckPlayerMoveTypeMatchups() >= BASE_AI_SWITCH_SCORE)
        return 0;
    mask = FindAliveEnemyMons();
    mask = FindEnemyMonsWithAtLeastQuarterMaxHP(mask);
    mask = FindEnemyMonsThatResistPlayer(mask);
    score = FindAliveEnemyMonsWithASuperEffectiveMove(mask, &e);
    if (e != 2)
        return 0;
    return score + 0x10;
}

// ---------------------------------------------------------------------------
// redundant.asm
// ---------------------------------------------------------------------------
static bool8 OppositeGender(void)
{
    u8 enemy = GetMonGender(&gEnemyParty[gBattlerPartyIndexes[sAI]]);
    u8 player = GetMonGender(&gPlayerParty[gBattlerPartyIndexes[sPlayer]]);
    return enemy != MON_GENDERLESS && player != MON_GENDERLESS && enemy != player;
}

static bool8 AI_Redundant(u8 effect)
{
    switch (effect)
    {
    case CRYSTAL_EFFECT_DREAM_EATER:
        return !(CrystalStatus(sPlayer) & STATUS1_SLEEP);
    case CRYSTAL_EFFECT_HEAL:
    case CRYSTAL_EFFECT_MORNING_SUN:
    case CRYSTAL_EFFECT_SYNTHESIS:
    case CRYSTAL_EFFECT_MOONLIGHT:
        return AtMaxHP(sAI);
    case CRYSTAL_EFFECT_LIGHT_SCREEN:
        return (gSideStatuses[GetBattlerSide(sAI)] & SIDE_STATUS_LIGHTSCREEN) != 0;
    case CRYSTAL_EFFECT_MIST:
        return (gSideStatuses[GetBattlerSide(sAI)] & SIDE_STATUS_MIST) != 0;
    case CRYSTAL_EFFECT_FOCUS_ENERGY:
        return (gBattleMons[sAI].status2 & STATUS2_FOCUS_ENERGY) != 0;
    case CRYSTAL_EFFECT_CONFUSE:
        return IsConfused(sPlayer) || (gSideStatuses[GetBattlerSide(sPlayer)] & SIDE_STATUS_SAFEGUARD);
    case CRYSTAL_EFFECT_TRANSFORM:
        return (gBattleMons[sAI].status2 & STATUS2_TRANSFORMED) != 0;
    case CRYSTAL_EFFECT_REFLECT:
        return (gSideStatuses[GetBattlerSide(sAI)] & SIDE_STATUS_REFLECT) != 0;
    case CRYSTAL_EFFECT_SUBSTITUTE:
        return (gBattleMons[sAI].status2 & STATUS2_SUBSTITUTE) != 0;
    case CRYSTAL_EFFECT_LEECH_SEED:
        return HasLeechSeed(sPlayer);
    case CRYSTAL_EFFECT_DISABLE:
        return gDisableStructs[sPlayer].disableTimer != 0;
    case CRYSTAL_EFFECT_ENCORE:
        return gDisableStructs[sPlayer].encoredMove != MOVE_NONE;
    case CRYSTAL_EFFECT_SNORE:
    case CRYSTAL_EFFECT_SLEEP_TALK:
        return !(CrystalStatus(sAI) & STATUS1_SLEEP);
    case CRYSTAL_EFFECT_MEAN_LOOK:
        // Checks the enemy's own CANT_RUN, as the original does.
        return (gBattleMons[sAI].status2 & STATUS2_ESCAPE_PREVENTION) != 0;
    case CRYSTAL_EFFECT_NIGHTMARE:
        return CrystalStatus(sPlayer) == 0 || (gBattleMons[sPlayer].status2 & STATUS2_NIGHTMARE);
    case CRYSTAL_EFFECT_SPIKES:
        return (gSideStatuses[GetBattlerSide(sPlayer)] & SIDE_STATUS_SPIKES) != 0;
    case CRYSTAL_EFFECT_FORESIGHT:
        return PlayerIdentified();
    case CRYSTAL_EFFECT_PERISH_SONG:
        return (gStatuses3[sPlayer] & STATUS3_PERISH_SONG) != 0;
    case CRYSTAL_EFFECT_SANDSTORM:
        return (gBattleWeather & WEATHER_SANDSTORM_ANY) != 0;
    case CRYSTAL_EFFECT_ATTRACT:
        return !OppositeGender() || InLove(sPlayer);
    case CRYSTAL_EFFECT_SAFEGUARD:
        return (gSideStatuses[GetBattlerSide(sAI)] & SIDE_STATUS_SAFEGUARD) != 0;
    case CRYSTAL_EFFECT_RAIN_DANCE:
        return (gBattleWeather & WEATHER_RAIN_ANY) != 0;
    case CRYSTAL_EFFECT_SUNNY_DAY:
        return (gBattleWeather & WEATHER_SUN_ANY) != 0;
    case CRYSTAL_EFFECT_TELEPORT:
        return TRUE;
    case CRYSTAL_EFFECT_SWAGGER:
        return IsConfused(sPlayer);
    case CRYSTAL_EFFECT_FUTURE_SIGHT:
        // Tests an unused screens bit, so it is never redundant.
        return FALSE;
    }
    return FALSE;
}

// ---------------------------------------------------------------------------
// scoring.asm layers
// ---------------------------------------------------------------------------
static void AI_Basic(void)
{
    u8 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i];
        u8 effect;
        if (move == MOVE_NONE)
            return;
        effect = GetCrystalMove(move)->effect;
        if (AI_Redundant(effect))
            Discourage(&sScore[i]);
        else if (InByteList(sCrystalStatusOnlyEffects, effect)
              && (CrystalStatus(sPlayer) || (gSideStatuses[GetBattlerSide(sPlayer)] & SIDE_STATUS_SAFEGUARD)))
            Discourage(&sScore[i]);
    }
}

static void AI_Setup(void)
{
    u8 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i];
        u8 effect;
        bool8 statUp;
        if (move == MOVE_NONE)
            return;
        effect = GetCrystalMove(move)->effect;
        if (effect >= CRYSTAL_EFFECT_ATTACK_UP && effect <= CRYSTAL_EFFECT_EVASION_UP)
            statUp = TRUE;
        else if (effect > CRYSTAL_EFFECT_EVASION_UP + 1 && effect <= CRYSTAL_EFFECT_EVASION_DOWN)
            statUp = FALSE;
        else if (effect >= CRYSTAL_EFFECT_ATTACK_UP_2 && effect <= CRYSTAL_EFFECT_EVASION_UP_2)
            statUp = TRUE;
        else if (effect > CRYSTAL_EFFECT_EVASION_UP_2 + 1 && effect <= CRYSTAL_EFFECT_EVASION_DOWN_2)
            statUp = FALSE;
        else
            continue;
        if (TurnsTaken(statUp ? sAI : sPlayer) != 0)
        {
            if (Rand8() >= PERCENT(12))
                Add(&sScore[i], 2);
        }
        else if (!AI_50_50())
        {
            Add(&sScore[i], -2);
        }
    }
}

static void AI_Types(void)
{
    u8 i, j;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i];
        const struct CrystalMove *data;
        u8 matchup;
        if (move == MOVE_NONE)
            return;
        data = GetCrystalMove(move);
        matchup = EnemyMoveMatchup(data->type);
        if (matchup == 0)
        {
            Discourage(&sScore[i]);
        }
        else if (matchup > EFFECTIVE)
        {
            if (data->power)
                Add(&sScore[i], -1);
        }
        else if (matchup < EFFECTIVE)
        {
            u8 type = data->type, power = 0;
            for (j = 0; j < MAX_MON_MOVES; j++)
            {
                u16 other = gBattleMons[sAI].moves[j];
                if (other == MOVE_NONE)
                    break;
                if (GetCrystalMove(other)->type == type)
                    continue;
                if (GetCrystalMove(other)->power)
                {
                    power = GetCrystalMove(other)->power;
                    break;
                }
            }
            if (power)
                Add(&sScore[i], 1);
        }
    }
}

static void AI_Offensive(void)
{
    u8 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i];
        if (move == MOVE_NONE)
            return;
        if (GetCrystalMove(move)->power == 0)
            Add(&sScore[i], 2);
    }
}

// AI_Smart handlers. `s` is the score of the move being scored, `move` its id.
static void Smart_Sleep(u8 *s)
{
    if (EnemyHasMoveEffect(CRYSTAL_EFFECT_DREAM_EATER) || EnemyHasMoveEffect(CRYSTAL_EFFECT_NIGHTMARE))
        if (!AI_50_50())
            Add(s, -2);
}

static void Smart_LeechHit(u8 *s, u16 move)
{
    u8 matchup = EnemyMoveMatchup(GetCrystalMove(move)->type);
    if (matchup < EFFECTIVE)
    {
        if (Rand8() >= PERCENT(39) + 1)
            Add(s, 1);
        return;
    }
    if (matchup == EFFECTIVE)
        return;
    if (AtMaxHP(sAI))
        return;
    if (!AI_80_20())
        Add(s, -1);
}

static void Smart_LockOn(u8 *s)
{
    u8 i;
    if (IsLockedOn(sAI))
    {
        // .player_locked_on (the flag is set on the user of Lock-On)
        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            u16 move = gBattleMons[sAI].moves[i];
            if (move == MOVE_NONE)
                break;
            if (GetCrystalMove(move)->accuracy < PERCENT(71) - 1)
                Add(&sScore[i], -2);
        }
        Discourage(s);
        return;
    }
    if (!AboveQuarterHP(sAI))
        goto discourage;
    if (!AboveHalfHP(sAI) && !sEnemyFaster)
        goto discourage;
    if (LEVEL(sPlayer, STAT_EVASION) >= BASE_STAT_LEVEL + 3)
        goto maybe_encourage;
    if (LEVEL(sPlayer, STAT_EVASION) >= BASE_STAT_LEVEL + 1)
        return;
    if (LEVEL(sAI, STAT_ACC) < BASE_STAT_LEVEL - 2)
        goto maybe_encourage;
    if (LEVEL(sAI, STAT_ACC) < BASE_STAT_LEVEL)
        return;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i];
        const struct CrystalMove *data;
        if (move == MOVE_NONE)
            break;
        data = GetCrystalMove(move);
        if (data->accuracy >= PERCENT(71) - 1)
            continue;
        if (EnemyMoveMatchup(data->type) >= EFFECTIVE)
            return;
    }
discourage:
    Add(s, 1);
    return;
maybe_encourage:
    if (!AI_50_50())
        Add(s, -2);
}

// Crystal X's LOCK_ON substatus is set on the TARGET of Lock-On; the engine
// marks the user, so X is "locked on" when its opponent has a sure hit.
static bool8 LockedOnBy(u8 battler)
{
    return IsLockedOn(battler == sAI ? sPlayer : sAI);
}

static bool8 IsTrapped(u8 battler)
{
    return (gBattleMons[battler].status2 & STATUS2_ESCAPE_PREVENTION) != 0;
}

static bool8 IsCharging(u8 battler)
{
    u8 effect;
    if (!(gBattleMons[battler].status2 & STATUS2_MULTIPLETURNS))
        return FALSE;
    effect = GetCrystalMove(gLockedMoves[battler])->effect;
    return effect == CRYSTAL_EFFECT_RAZOR_WIND || effect == CRYSTAL_EFFECT_SKY_ATTACK
        || effect == CRYSTAL_EFFECT_SKULL_BASH || effect == CRYSTAL_EFFECT_SOLARBEAM
        || effect == CRYSTAL_EFFECT_FLY;
}

static bool8 FlyingOrUnderground(u8 battler)
{
    return (gStatuses3[battler] & (STATUS3_ON_AIR | STATUS3_UNDERGROUND)) != 0;
}

static void Smart_Selfdestruct(u8 *s)
{
    if (!FindAliveEnemyMons() && !IsLastPlayerMon())
        goto discourage;
    if (AboveHalfHP(sAI))
        goto discourage;
    if (!AboveQuarterHP(sAI))
        return;
    if (Rand8() < PERCENT(8))
        return;
discourage:
    Add(s, 3);
}

// Shared tail of EvasionUp and AccuracyDown.
static void StatusPressureTail(u8 *s)
{
    if (IsBadlyPoisoned(sPlayer))
    {
        if (Rand8() >= PERCENT(31) + 1)
            Add(s, -2);
        return;
    }
    if (HasLeechSeed(sPlayer))
    {
        if (!AI_50_50())
            Add(s, -1);
        return;
    }
    if (LEVEL(sPlayer, STAT_ACC) < LEVEL(sAI, STAT_EVASION))
    {
        Add(s, 1);
        return;
    }
    if (gDisableStructs[sPlayer].furyCutterCounter || IsRollingOut(sPlayer))
    {
        Add(s, -2);
        return;
    }
    Add(s, 1);
}

// EvasionUp (fullHP/half/quarter of the enemy) and AccuracyDown (of the
// player) share one shape.
static void HPPressure(u8 *s, bool8 full, bool8 aboveHalf, bool8 aboveQuarter)
{
    if (full)
    {
        if (IsBadlyPoisoned(sPlayer) || Rand8() < PERCENT(70))
        {
            Add(s, -2);
            return;
        }
    }
    else if (!aboveQuarter)
    {
        Add(s, 2);
    }
    else if (Rand8() < PERCENT(4))
    {
        Add(s, -2);
        return;
    }
    else if (!aboveHalf)
    {
        if (!AI_50_50())
            Add(s, 2);
    }
    else if (AI_80_20())
    {
        Add(s, -2);
        return;
    }
    StatusPressureTail(s);
}

static void Smart_EvasionUp(u8 *s)
{
    if (LEVEL(sAI, STAT_EVASION) >= MAX_STAT_LEVEL)
    {
        Discourage(s);
        return;
    }
    HPPressure(s, AtMaxHP(sAI), AboveHalfHP(sAI), AboveQuarterHP(sAI));
}

static void Smart_AccuracyDown(u8 *s)
{
    HPPressure(s, AtMaxHP(sPlayer) && AboveHalfHP(sAI), AboveHalfHP(sPlayer), AboveQuarterHP(sPlayer));
}

static void Smart_AlwaysHit(u8 *s)
{
    if (LEVEL(sAI, STAT_ACC) >= BASE_STAT_LEVEL - 2 && LEVEL(sPlayer, STAT_EVASION) < BASE_STAT_LEVEL + 3)
        return;
    if (!AI_80_20())
        Add(s, -2);
}

static void Smart_MirrorMove(u8 *s)
{
    u16 counter = LastPlayerCounterMove();
    if (counter == MOVE_NONE)
    {
        if (sEnemyFaster)
            Discourage(s);
        return;
    }
    if (!InByteList(sCrystalUsefulMoves, counter))
        return;
    if (AI_50_50())
        return;
    Add(s, -1);
    if (!sEnemyFaster)
        return;
    if (Rand8() < PERCENT(10))
        return;
    Add(s, -1);
}

static void Smart_ResetStats(u8 *s)
{
    u8 stat;
    bool8 encourage = FALSE;
    for (stat = STAT_ATK; stat <= STAT_EVASION; stat++)
        if (LEVEL(sAI, stat) < BASE_STAT_LEVEL - 2)
            encourage = TRUE;
    if (!encourage)
        for (stat = STAT_ATK; stat <= STAT_EVASION; stat++)
            if (LEVEL(sPlayer, stat) >= BASE_STAT_LEVEL + 3)
                encourage = TRUE;
    if (!encourage)
        Add(s, 1);
    else if (Rand8() >= PERCENT(16))
        Add(s, -1);
}

static void Smart_Bide(u8 *s)
{
    if (AtMaxHP(sAI) || Rand8() < PERCENT(10))
        return;
    Add(s, 1);
}

static void Smart_ForceSwitch(u8 *s)
{
    if (CheckPlayerMoveTypeMatchups() >= BASE_AI_SWITCH_SCORE)
        Add(s, 1);
}

static void Smart_Heal(u8 *s)
{
    if (!AboveQuarterHP(sAI))
    {
        if (Rand8() >= PERCENT(10))
            Add(s, -2);
    }
    else if (AboveHalfHP(sAI))
    {
        Add(s, 1);
    }
}

static void Smart_Toxic(u8 *s)
{
    if (!AboveHalfHP(sPlayer))
        Add(s, 1);
}

static void Smart_Reflect(u8 *s)
{
    if (AtMaxHP(sAI) || Rand8() < PERCENT(8))
        return;
    Add(s, 1);
}

static void Smart_Ohko(u8 *s)
{
    if (gBattleMons[sAI].level < gBattleMons[sPlayer].level)
        Discourage(s);
    else if (!AboveHalfHP(sPlayer))
        Add(s, 1);
}

static void Smart_TrapTarget(u8 *s)
{
    if (!IsWrapped(sPlayer)
     && (IsBadlyPoisoned(sPlayer) || PlayerSubStatus1Trap() || TurnsTaken(sPlayer) == 0))
    {
        if (!AboveQuarterHP(sAI) || AI_50_50())
            return;
        Add(s, -2);
        return;
    }
    if (!AI_50_50())
        Add(s, 1);
}

static void Smart_RazorWind(u8 *s)
{
    u8 i;
    if ((gStatuses3[sAI] & STATUS3_PERISH_SONG) && gDisableStructs[sAI].perishSongTimer + 1 < 3)
    {
        Add(s, 1);
        return;
    }
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = PlayerUsedMove(i);
        if (move == MOVE_NONE)
            break;
        if (GetCrystalMove(move)->effect == CRYSTAL_EFFECT_PROTECT)
        {
            Add(s, 6);
            return;
        }
    }
    if (!IsConfused(sAI) && AboveHalfHP(sAI))
        return;
    if (Rand8() < PERCENT(79) - 1)
        return;
    Add(s, 1);
}

static void Smart_Confuse(u8 *s)
{
    if (AboveHalfHP(sPlayer))
        return;
    if (Rand8() >= PERCENT(10))
        Add(s, 1);
    if (AboveQuarterHP(sPlayer))
        return;
    Add(s, 1);
}

static void Smart_SpDefenseUp2(u8 *s)
{
    if (!AboveHalfHP(sAI) || LEVEL(sAI, STAT_SPDEF) >= BASE_STAT_LEVEL + 4)
    {
        Add(s, 1);
        return;
    }
    if (LEVEL(sAI, STAT_SPDEF) >= BASE_STAT_LEVEL + 2)
        return;
    if (!IS_SPECIAL_TYPE(gBattleMons[sPlayer].type1) && !IS_SPECIAL_TYPE(gBattleMons[sPlayer].type2))
        return;
    if (!AI_80_20())
        Add(s, -2);
}

static void Smart_Fly(u8 *s)
{
    if (FlyingOrUnderground(sPlayer) && sEnemyFaster)
        Add(s, -3);
}

static void Smart_SuperFang(u8 *s)
{
    if (!AboveQuarterHP(sPlayer))
        Add(s, 1);
}

static void Smart_Paralyze(u8 *s)
{
    if (!AboveQuarterHP(sPlayer))
    {
        if (!AI_50_50())
            Add(s, 1);
        return;
    }
    if (sEnemyFaster || !AboveQuarterHP(sAI))
        return;
    if (!AI_80_20())
        Add(s, -2);
}

static void Smart_SpeedDownHit(u8 *s, u16 move)
{
    if (move != MOVE_ICY_WIND || !AboveQuarterHP(sAI) || TurnsTaken(sPlayer) != 0 || sEnemyFaster)
        return;
    if (Rand8() >= PERCENT(12))
        Add(s, -2);
}

static void Smart_Substitute(u8 *s)
{
    if (!AboveHalfHP(sAI))
        Discourage(s);
}

static void Smart_HyperBeam(u8 *s)
{
    if (AboveHalfHP(sAI))
    {
        if (Rand8() < PERCENT(16))
            return;
        Add(s, 1);
        if (!AI_50_50())
            Add(s, 1);
        return;
    }
    if (AboveQuarterHP(sAI) || AI_50_50())
        return;
    Add(s, -1);
}

static void Smart_Rage(u8 *s)
{
    if (gBattleMons[sAI].status2 & STATUS2_RAGE)
    {
        u8 counter = gDisableStructs[sAI].crystalRageCounter;
        if (!AI_50_50())
            Add(s, -1);
        if (counter < 2)
            return;
        Add(s, -1);
        if (counter < 3)
            return;
        Add(s, -1);
        return;
    }
    if (!AboveHalfHP(sAI))
        Add(s, 1);
    else if (AI_80_20())
        Add(s, -1);
}

static void Smart_Mimic(u8 *s)
{
    u16 counter = LastPlayerCounterMove();
    u8 matchup;
    if (counter == MOVE_NONE)
    {
        Add(s, sEnemyFaster ? 10 : 1);
        return;
    }
    if (!AboveHalfHP(sAI))
    {
        Add(s, 1);
        return;
    }
    matchup = EnemyMoveMatchup(GetCrystalMove(counter)->type);
    if (matchup < EFFECTIVE)
    {
        Add(s, 1);
        return;
    }
    if (matchup > EFFECTIVE && !AI_50_50())
        Add(s, -1);
    if (!InByteList(sCrystalUsefulMoves, counter) || AI_50_50())
        return;
    Add(s, -1);
}

// Counter (physical) and Mirror Coat (special).
static void Smart_CounterCoat(u8 *s, bool8 special)
{
    u8 i, count = 0;
    u16 counter;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        const struct CrystalMove *data;
        u16 move = PlayerUsedMove(i);
        if (move == MOVE_NONE)
            continue;
        data = GetCrystalMove(move);
        if (data->power && IS_SPECIAL_TYPE(data->type) == special)
            count++;
    }
    if (count == 0)
    {
        Add(s, 1);
        return;
    }
    if (count < 3)
    {
        const struct CrystalMove *data;
        counter = LastPlayerCounterMove();
        if (counter == MOVE_NONE)
            return;
        data = GetCrystalMove(counter);
        if (!data->power || IS_SPECIAL_TYPE(data->type) != special)
            return;
    }
    if (Rand8() >= PERCENT(39) + 1)
        Add(s, -1);
}

static void Smart_Encore(u8 *s)
{
    u16 last = LastPlayerMove();
    if (!sEnemyFaster)
    {
        Add(s, 3);
        return;
    }
    if (last == MOVE_NONE)
    {
        Discourage(s);
        return;
    }
    if (GetCrystalMove(last)->power)
    {
        u8 matchup = TypeMatchup(GetCrystalMove(last)->type, gBattleMons[sAI].type1, gBattleMons[sAI].type2,
                                 PlayerIdentified());
        if (matchup < EFFECTIVE)
        {
            if (matchup != 0)
                return;
            goto encourage;
        }
    }
    if (!InByteList(sCrystalEncoreMoves, LastPlayerCounterMove()))
    {
        Add(s, 3);
        return;
    }
encourage:
    if (Rand8() >= PERCENT(28) - 1)
        Add(s, -2);
}

static void Smart_PainSplit(u8 *s)
{
    if (gBattleMons[sPlayer].hp < (u16)(gBattleMons[sAI].hp * 2))
        Add(s, 1);
}

static void Smart_SleepTalk(u8 *s)
{
    if ((gBattleMons[sAI].status1 & STATUS1_SLEEP) == 1)
        Add(s, 3);
    else
        Add(s, -3);
}

static void Smart_DefrostOpponent(u8 *s)
{
    if (gBattleMons[sAI].status1 & STATUS1_FREEZE)
        Add(s, -3);
}

static void Smart_Spite(u8 *s)
{
    u16 counter = LastPlayerCounterMove();
    u8 i, pp;
    if (counter == MOVE_NONE)
    {
        if (sEnemyFaster)
            Discourage(s);
        else if (!AI_50_50())
            Add(s, 1);
        return;
    }
    for (i = 0; i < MAX_MON_MOVES; i++)
        if (gBattleMons[sPlayer].moves[i] == counter)
            break;
    if (i == MAX_MON_MOVES)
        return;
    // The original PP byte carries the PP Up count in its top two bits.
    pp = gBattleMons[sPlayer].pp[i] | (((gBattleMons[sPlayer].ppBonuses >> (i * 2)) & 3) << 6);
    if (pp < 6)
    {
        if (Rand8() >= PERCENT(39) + 1)
            Add(s, -2);
        return;
    }
    if (pp >= 15 || Rand8() < PERCENT(39) + 1)
        Add(s, 1);
}

static void Smart_QuarterHPDiscourage(u8 *s)
{
    if (AboveQuarterHP(sAI))
        Add(s, 1);
}

static void Smart_HealBell(u8 *s)
{
    u8 i, count = PartyCount(gEnemyParty), status = 0, enemyStatus;
    for (i = 0; i < count; i++)
        if (PartyHP(&gEnemyParty[i]))
            status |= GetMonData(&gEnemyParty[i], MON_DATA_STATUS, NULL);
    enemyStatus = CrystalStatus(sAI);
    if (status == 0)
    {
        if (enemyStatus == 0)
            Discourage(s);
        return;
    }
    if (enemyStatus)
        Add(s, -1);
    if (!(enemyStatus & (STATUS1_FREEZE | STATUS1_SLEEP)))
        return;
    if (!AI_50_50())
        Add(s, -2);
}

static void Smart_PriorityHit(u8 *s, u16 move)
{
    if (sEnemyFaster)
        return;
    if (FlyingOrUnderground(sPlayer))
    {
        Discourage(s);
        return;
    }
    if (gBattleMons[sPlayer].hp < AIDamageCalc(move))
        Add(s, -3);
}

static void Smart_Conversion2(u8 *s)
{
    // With no last move the original reads a type byte from past the end
    // of the move table; that case is treated as neutral (no change).
    if (LastPlayerMove() == MOVE_NONE)
        return;
    if (Rand8() >= PERCENT(10))
        Add(s, 1);
}

static void Smart_Disable(u8 *s)
{
    if (sEnemyFaster && InByteList(sCrystalUsefulMoves, LastPlayerCounterMove()))
    {
        if (Rand8() >= PERCENT(39) + 1)
            Add(s, -1);
        return;
    }
    if (Rand8() >= PERCENT(8))
        Add(s, 1);
}

static void Smart_MeanLook(u8 *s)
{
    if (!AboveHalfHP(sAI))
    {
        Add(s, 1);
        return;
    }
    if (IsLastPlayerMon())
    {
        Discourage(s);
        return;
    }
    if (IsBadlyPoisoned(sAI) || PlayerSubStatus1Trap())
    {
        if (!AI_80_20())
            Add(s, -3);
        return;
    }
    if (CheckPlayerMoveTypeMatchups() >= BASE_AI_SWITCH_SCORE + 1)
        return;
    Add(s, 1);
}

static void Smart_Curse(u8 *s)
{
    if (IsType(sAI, TYPE_GHOST))
    {
        if (gBattleMons[sPlayer].status2 & STATUS2_CURSED)
        {
            Discourage(s);
            return;
        }
        if (!FindAliveEnemyMons())
        {
            if (!IsLastPlayerMon())
            {
                Add(s, 4);
                return;
            }
        }
        else if (IsLastPlayerMon())
        {
            goto maybe_greatly_encourage;
        }
        if (!AboveQuarterHP(sAI))
        {
            Add(s, 4);
            return;
        }
        if (!AboveHalfHP(sAI))
        {
            Add(s, 2);
            return;
        }
        if (!AtMaxHP(sAI) || TurnsTaken(sPlayer) != 0)
            return;
maybe_greatly_encourage:
        if (!AI_50_50())
            Add(s, -2);
        return;
    }
    if (!AboveHalfHP(sAI) || LEVEL(sAI, STAT_ATK) >= BASE_STAT_LEVEL + 4)
    {
        Add(s, 1);
        return;
    }
    if (LEVEL(sAI, STAT_ATK) >= BASE_STAT_LEVEL + 2)
        return;
    if (gBattleMons[sPlayer].type1 == TYPE_GHOST)
    {
        Add(s, 2);
        return;
    }
    if (IS_SPECIAL_TYPE(gBattleMons[sPlayer].type1) || IS_SPECIAL_TYPE(gBattleMons[sPlayer].type2))
        return;
    if (!AI_80_20())
        Add(s, -2);
}

static void Smart_Protect(u8 *s)
{
    bool8 encourage;
    if (gDisableStructs[sAI].protectUses)
    {
        Add(s, 1);
        encourage = FALSE;
    }
    else if (LockedOnBy(sPlayer))
        encourage = FALSE;
    else if (gDisableStructs[sPlayer].furyCutterCounter >= 3 || IsCharging(sPlayer)
          || IsBadlyPoisoned(sPlayer) || HasLeechSeed(sPlayer)
          || (gBattleMons[sPlayer].status2 & STATUS2_CURSED))
        encourage = TRUE;
    else
        encourage = IsRollingOut(sPlayer) && RolloutCount(sPlayer) >= 3;

    if (encourage)
    {
        if (!AI_80_20())
            Add(s, -1);
    }
    else if (Rand8() >= PERCENT(8))
    {
        Add(s, 2);
    }
}

static void Smart_Foresight(u8 *s)
{
    if (LEVEL(sAI, STAT_ACC) < BASE_STAT_LEVEL - 2 || LEVEL(sPlayer, STAT_EVASION) >= BASE_STAT_LEVEL + 3
     || IsType(sPlayer, TYPE_GHOST))
    {
        if (Rand8() >= PERCENT(39) + 1)
            Add(s, -2);
        return;
    }
    if (Rand8() >= PERCENT(8))
        Add(s, 1);
}

static void Smart_PerishSong(u8 *s)
{
    if (!FindAliveEnemyMons())
    {
        Add(s, 5);
        return;
    }
    if (IsTrapped(sPlayer))
    {
        if (!AI_50_50())
            Add(s, -1);
        return;
    }
    if (CheckPlayerMoveTypeMatchups() < BASE_AI_SWITCH_SCORE)
        return;
    if (!AI_50_50())
        Add(s, 1);
}

static void Smart_Sandstorm(u8 *s)
{
    if (IsType(sPlayer, TYPE_ROCK) || IsType(sPlayer, TYPE_GROUND) || IsType(sPlayer, TYPE_STEEL))
    {
        Add(s, 2);
        return;
    }
    if (!AboveHalfHP(sPlayer))
    {
        Add(s, 1);
        return;
    }
    if (!AI_50_50())
        Add(s, -1);
}

static void Smart_Endure(u8 *s)
{
    if (gDisableStructs[sAI].protectUses || AtMaxHP(sAI))
    {
        Add(s, 2);
        return;
    }
    if (AboveQuarterHP(sAI))
    {
        Add(s, 1);
        return;
    }
    if (EnemyHasMoveEffect(CRYSTAL_EFFECT_REVERSAL))
    {
        if (!AI_80_20())
            Add(s, -3);
        return;
    }
    if (LockedOnBy(sAI) && !AI_50_50())
        Add(s, -2);
}

static void Smart_Rollout(u8 *s)
{
    if (InLove(sAI) || IsConfused(sAI) || (gBattleMons[sAI].status1 & STATUS1_PARALYSIS)
     || !AboveQuarterHP(sAI) || LEVEL(sAI, STAT_ACC) < BASE_STAT_LEVEL
     || LEVEL(sPlayer, STAT_EVASION) >= BASE_STAT_LEVEL + 1)
    {
        if (!AI_80_20())
            Add(s, 1);
        return;
    }
    if (Rand8() < PERCENT(79) - 1)
        Add(s, -2);
}

static void Smart_FuryCutter(u8 *s)
{
    u8 count = gDisableStructs[sAI].furyCutterCounter;
    if (count)
    {
        Add(s, -1);
        if (count >= 2)
        {
            Add(s, -2);
            if (count >= 3)
                Add(s, -3);
        }
    }
    Smart_Rollout(s);
}

static void Smart_Attract(u8 *s)
{
    if (TurnsTaken(sPlayer) == 0)
    {
        if (Rand8() < PERCENT(79) - 1)
            Add(s, -1);
    }
    else if (!AI_80_20())
    {
        Add(s, 1);
    }
}

static void Smart_Safeguard(u8 *s)
{
    if (AboveHalfHP(sPlayer) || AI_80_20())
        return;
    Add(s, 1);
}

// Earthquake/Magnitude against Dig, Gust/Twister against Fly.
static void Smart_HitsSemiInvulnerable(u8 *s, u16 predicted, u32 status3)
{
    if (LastPlayerCounterMove() != predicted)
        return;
    if (gStatuses3[sPlayer] & status3)
    {
        if (sEnemyFaster)
            Add(s, -2);
        return;
    }
    if (sEnemyFaster || AI_50_50())
        return;
    Add(s, -1);
}

static void Smart_BatonPass(u8 *s)
{
    if (CheckPlayerMoveTypeMatchups() >= BASE_AI_SWITCH_SCORE)
        Add(s, 1);
}

static void Smart_Pursuit(u8 *s)
{
    if (!AboveQuarterHP(sPlayer))
    {
        if (!AI_50_50())
            Add(s, -2);
    }
    else if (!AI_80_20())
    {
        Add(s, 1);
    }
}

static void Smart_RapidSpin(u8 *s)
{
    if (!IsWrapped(sAI) && !HasLeechSeed(sAI) && !(gSideStatuses[GetBattlerSide(sAI)] & SIDE_STATUS_SPIKES))
        return;
    if (!AI_80_20())
        Add(s, -2);
}

// HiddenPowerDamage from the enemy's DVs.
static void CrystalHiddenPower(u8 *type, u8 *power)
{
    static const u8 sTypes[] = {TYPE_FIGHTING, TYPE_FLYING, TYPE_POISON, TYPE_GROUND, TYPE_ROCK, TYPE_BUG,
        TYPE_GHOST, TYPE_STEEL, TYPE_FIRE, TYPE_WATER, TYPE_GRASS, TYPE_ELECTRIC, TYPE_PSYCHIC, TYPE_ICE,
        TYPE_DRAGON, TYPE_DARK};
    const struct CrystalTrainerClassInfo *info = GetCrystalTrainerClassInfo(gTrainerBattleOpponent_A);
    u8 atk = info->dvs[0], def = info->dvs[1], spd = info->dvs[2], spc = info->dvs[3], msb;
    msb = ((atk & 8) ? 8 : 0) | ((def & 8) ? 4 : 0) | ((spd & 8) ? 2 : 0) | ((spc & 8) ? 1 : 0);
    *power = (u8)((msb * 5 + (spc & 3)) / 2 + 31);
    *type = sTypes[((atk & 3) << 2) | (def & 3)];
}

static void Smart_HiddenPower(u8 *s)
{
    u8 type, power, matchup;
    CrystalHiddenPower(&type, &power);
    matchup = EnemyMoveMatchup(type);
    if (matchup < EFFECTIVE || power < 50)
    {
        Add(s, 1);
        return;
    }
    if (matchup < EFFECTIVE + 1 && power < 70)
        return;
    Add(s, -1);
}

static void Smart_Weather(u8 *s, u8 bad, u8 good, const u8 *moves)
{
    u8 type1 = gBattleMons[sPlayer].type1, type2 = gBattleMons[sPlayer].type2;
    if (type1 == bad || (type1 != good && type2 == bad))
    {
        Add(s, 3);
        return;
    }
    if (type1 == good || type2 == good)
    {
        // AIGoodWeatherType
        if (!AboveHalfHP(sPlayer))
            return;
        if (TurnsTaken(sPlayer) != 0 && TurnsTaken(sAI) != 0)
            return;
        Add(s, -2);
        return;
    }
    if (!EnemyHasMoveInList(moves) || !AboveHalfHP(sPlayer))
    {
        Add(s, 3);
        return;
    }
    if (!AI_50_50())
        Add(s, -1);
}

static void Smart_BellyDrum(u8 *s)
{
    if (LEVEL(sAI, STAT_ATK) < BASE_STAT_LEVEL + 3)
    {
        if (AtMaxHP(sAI))
            return;
        Add(s, 1);
        if (AboveHalfHP(sAI))
            return;
    }
    Add(s, 5);
}

static void Smart_PsychUp(u8 *s)
{
    u8 stat, enemy = 100, player = 100;
    // Eight level bytes; the unused eighth always holds BASE_STAT_LEVEL.
    for (stat = STAT_ATK; stat <= STAT_EVASION; stat++)
    {
        enemy += LEVEL(sAI, stat) - BASE_STAT_LEVEL;
        player += LEVEL(sPlayer, stat) - BASE_STAT_LEVEL;
    }
    if (enemy >= player)
    {
        Add(s, 2);
        return;
    }
    if (LEVEL(sPlayer, STAT_ACC) < BASE_STAT_LEVEL - 1 || LEVEL(sAI, STAT_EVASION) >= BASE_STAT_LEVEL + 1)
        return;
    if (!AI_80_20())
        Add(s, -1);
}

static void Smart_FutureSight(u8 *s)
{
    if (sEnemyFaster && FlyingOrUnderground(sPlayer))
        Add(s, -2);
}

static void Smart_Stomp(u8 *s)
{
    if ((gStatuses3[sPlayer] & STATUS3_MINIMIZED) && !AI_80_20())
        Add(s, -1);
}

static void Smart_Solarbeam(u8 *s)
{
    if (gBattleWeather & WEATHER_SUN_ANY)
    {
        if (!AI_80_20())
            Add(s, -2);
    }
    else if ((gBattleWeather & WEATHER_RAIN_ANY) && Rand8() >= PERCENT(10))
    {
        Add(s, 2);
    }
}

static void Smart_Thunder(u8 *s)
{
    if ((gBattleWeather & WEATHER_SUN_ANY) && Rand8() >= PERCENT(10))
        Add(s, 1);
}

static void AI_Smart(void)
{
    u8 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i];
        u8 *s = &sScore[i];
        if (move == MOVE_NONE)
            return;
        switch (GetCrystalMove(move)->effect)
        {
        case CRYSTAL_EFFECT_SLEEP:            Smart_Sleep(s); break;
        case CRYSTAL_EFFECT_LEECH_HIT:        Smart_LeechHit(s, move); break;
        case CRYSTAL_EFFECT_SELFDESTRUCT:     Smart_Selfdestruct(s); break;
        case CRYSTAL_EFFECT_DREAM_EATER:      if (Rand8() >= PERCENT(10)) Add(s, -3); break;
        case CRYSTAL_EFFECT_MIRROR_MOVE:      Smart_MirrorMove(s); break;
        case CRYSTAL_EFFECT_EVASION_UP:       Smart_EvasionUp(s); break;
        case CRYSTAL_EFFECT_ALWAYS_HIT:       Smart_AlwaysHit(s); break;
        case CRYSTAL_EFFECT_ACCURACY_DOWN:    Smart_AccuracyDown(s); break;
        case CRYSTAL_EFFECT_RESET_STATS:      Smart_ResetStats(s); break;
        case CRYSTAL_EFFECT_BIDE:             Smart_Bide(s); break;
        case CRYSTAL_EFFECT_FORCE_SWITCH:     Smart_ForceSwitch(s); break;
        case CRYSTAL_EFFECT_HEAL:
        case CRYSTAL_EFFECT_MORNING_SUN:
        case CRYSTAL_EFFECT_SYNTHESIS:
        case CRYSTAL_EFFECT_MOONLIGHT:        Smart_Heal(s); break;
        case CRYSTAL_EFFECT_TOXIC:
        case CRYSTAL_EFFECT_LEECH_SEED:       Smart_Toxic(s); break;
        case CRYSTAL_EFFECT_LIGHT_SCREEN:
        case CRYSTAL_EFFECT_REFLECT:          Smart_Reflect(s); break;
        case CRYSTAL_EFFECT_OHKO:             Smart_Ohko(s); break;
        case CRYSTAL_EFFECT_RAZOR_WIND:
        case CRYSTAL_EFFECT_UNUSED_2B:        Smart_RazorWind(s); break;
        case CRYSTAL_EFFECT_SUPER_FANG:       Smart_SuperFang(s); break;
        case CRYSTAL_EFFECT_TRAP_TARGET:      Smart_TrapTarget(s); break;
        case CRYSTAL_EFFECT_CONFUSE:          Smart_Confuse(s); break;
        case CRYSTAL_EFFECT_SP_DEF_UP_2:      Smart_SpDefenseUp2(s); break;
        case CRYSTAL_EFFECT_PARALYZE:         Smart_Paralyze(s); break;
        case CRYSTAL_EFFECT_SPEED_DOWN_HIT:   Smart_SpeedDownHit(s, move); break;
        case CRYSTAL_EFFECT_SUBSTITUTE:       Smart_Substitute(s); break;
        case CRYSTAL_EFFECT_HYPER_BEAM:       Smart_HyperBeam(s); break;
        case CRYSTAL_EFFECT_RAGE:             Smart_Rage(s); break;
        case CRYSTAL_EFFECT_MIMIC:            Smart_Mimic(s); break;
        case CRYSTAL_EFFECT_DISABLE:          Smart_Disable(s); break;
        case CRYSTAL_EFFECT_COUNTER:          Smart_CounterCoat(s, FALSE); break;
        case CRYSTAL_EFFECT_ENCORE:           Smart_Encore(s); break;
        case CRYSTAL_EFFECT_PAIN_SPLIT:       Smart_PainSplit(s); break;
        case CRYSTAL_EFFECT_SNORE:
        case CRYSTAL_EFFECT_SLEEP_TALK:       Smart_SleepTalk(s); break;
        case CRYSTAL_EFFECT_CONVERSION2:      Smart_Conversion2(s); break;
        case CRYSTAL_EFFECT_LOCK_ON:          Smart_LockOn(s); break;
        case CRYSTAL_EFFECT_DEFROST_OPPONENT: Smart_DefrostOpponent(s); break;
        case CRYSTAL_EFFECT_DESTINY_BOND:
        case CRYSTAL_EFFECT_REVERSAL:
        case CRYSTAL_EFFECT_SKULL_BASH:       Smart_QuarterHPDiscourage(s); break;
        case CRYSTAL_EFFECT_SPITE:            Smart_Spite(s); break;
        case CRYSTAL_EFFECT_HEAL_BELL:        Smart_HealBell(s); break;
        case CRYSTAL_EFFECT_PRIORITY_HIT:     Smart_PriorityHit(s, move); break;
        case CRYSTAL_EFFECT_THIEF:            Add(s, 30); break;
        case CRYSTAL_EFFECT_MEAN_LOOK:        Smart_MeanLook(s); break;
        case CRYSTAL_EFFECT_NIGHTMARE:        if (!AI_50_50()) Add(s, -1); break;
        case CRYSTAL_EFFECT_FLAME_WHEEL:      if (gBattleMons[sAI].status1 & STATUS1_FREEZE) Add(s, -5); break;
        case CRYSTAL_EFFECT_CURSE:            Smart_Curse(s); break;
        case CRYSTAL_EFFECT_PROTECT:          Smart_Protect(s); break;
        case CRYSTAL_EFFECT_FORESIGHT:        Smart_Foresight(s); break;
        case CRYSTAL_EFFECT_PERISH_SONG:      Smart_PerishSong(s); break;
        case CRYSTAL_EFFECT_SANDSTORM:        Smart_Sandstorm(s); break;
        case CRYSTAL_EFFECT_ENDURE:           Smart_Endure(s); break;
        case CRYSTAL_EFFECT_ROLLOUT:          Smart_Rollout(s); break;
        case CRYSTAL_EFFECT_SWAGGER:
        case CRYSTAL_EFFECT_ATTRACT:          Smart_Attract(s); break;
        case CRYSTAL_EFFECT_FURY_CUTTER:      Smart_FuryCutter(s); break;
        case CRYSTAL_EFFECT_SAFEGUARD:        Smart_Safeguard(s); break;
        case CRYSTAL_EFFECT_MAGNITUDE:
        case CRYSTAL_EFFECT_EARTHQUAKE:       Smart_HitsSemiInvulnerable(s, MOVE_DIG, STATUS3_UNDERGROUND); break;
        case CRYSTAL_EFFECT_BATON_PASS:       Smart_BatonPass(s); break;
        case CRYSTAL_EFFECT_PURSUIT:          Smart_Pursuit(s); break;
        case CRYSTAL_EFFECT_RAPID_SPIN:       Smart_RapidSpin(s); break;
        case CRYSTAL_EFFECT_HIDDEN_POWER:     Smart_HiddenPower(s); break;
        case CRYSTAL_EFFECT_RAIN_DANCE:       Smart_Weather(s, TYPE_WATER, TYPE_FIRE, sCrystalRainDanceMoves); break;
        case CRYSTAL_EFFECT_SUNNY_DAY:        Smart_Weather(s, TYPE_FIRE, TYPE_WATER, sCrystalSunnyDayMoves); break;
        case CRYSTAL_EFFECT_BELLY_DRUM:       Smart_BellyDrum(s); break;
        case CRYSTAL_EFFECT_PSYCH_UP:         Smart_PsychUp(s); break;
        case CRYSTAL_EFFECT_MIRROR_COAT:      Smart_CounterCoat(s, TRUE); break;
        case CRYSTAL_EFFECT_TWISTER:
        case CRYSTAL_EFFECT_GUST:             Smart_HitsSemiInvulnerable(s, MOVE_FLY, STATUS3_ON_AIR); break;
        case CRYSTAL_EFFECT_FUTURE_SIGHT:     Smart_FutureSight(s); break;
        case CRYSTAL_EFFECT_STOMP:            Smart_Stomp(s); break;
        case CRYSTAL_EFFECT_SOLARBEAM:        Smart_Solarbeam(s); break;
        case CRYSTAL_EFFECT_THUNDER:          Smart_Thunder(s); break;
        case CRYSTAL_EFFECT_FLY:              Smart_Fly(s); break;
        }
    }
}

static void AI_Opportunist(void)
{
    u8 i;
    if (AboveHalfHP(sAI))
        return;
    if (AboveQuarterHP(sAI) && AI_50_50())
        return;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i];
        if (move == MOVE_NONE)
            return;
        if (InByteList(sCrystalStallMoves, move))
            Add(&sScore[i], 1);
    }
}

static void AI_Aggressive(void)
{
    u8 i, strongest = MAX_MON_MOVES;
    u16 best = 0;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i], damage;
        if (move == MOVE_NONE)
            break;
        if (GetCrystalMove(move)->power == 0)
            continue;
        damage = AIDamageCalc(move);
        if (damage >= best)
        {
            best = damage;
            strongest = i;
        }
    }
    if (strongest == MAX_MON_MOVES)
        return;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i];
        const struct CrystalMove *data;
        if (i == strongest || move == MOVE_NONE)
            continue;
        data = GetCrystalMove(move);
        if (data->power < 2 || InByteList(sCrystalRecklessEffects, data->effect))
            continue;
        Add(&sScore[i], 1);
    }
}

static void AI_Cautious(void)
{
    u8 i;
    if (TurnsTaken(sAI) == 0)
        return;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i];
        if (move == MOVE_NONE)
            return;
        if (!InByteList(sCrystalResidualMoves, move))
            continue;
        if (Rand8() >= PERCENT(90) + 1)
            return;
        Add(&sScore[i], 1);
    }
}

static void AI_Status(void)
{
    u8 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i];
        const struct CrystalMove *data;
        if (move == MOVE_NONE)
            return;
        data = GetCrystalMove(move);
        if (data->effect == CRYSTAL_EFFECT_TOXIC || data->effect == CRYSTAL_EFFECT_POISON)
        {
            if (IsType(sPlayer, TYPE_POISON))
            {
                Discourage(&sScore[i]);
                continue;
            }
        }
        else if (data->effect != CRYSTAL_EFFECT_SLEEP && data->effect != CRYSTAL_EFFECT_PARALYZE && data->power == 0)
        {
            continue;
        }
        if (EnemyMoveMatchup(data->type) == 0)
            Discourage(&sScore[i]);
    }
}

static void AI_Risky(void)
{
    u8 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[sAI].moves[i];
        const struct CrystalMove *data;
        if (move == MOVE_NONE)
            return;
        data = GetCrystalMove(move);
        if (data->power == 0)
            continue;
        if (InByteList(sCrystalRiskyEffects, data->effect)
         && (AtMaxHP(sAI) || Rand8() < PERCENT(79) - 1))
            continue;
        if (gBattleMons[sPlayer].hp < AIDamageCalc(move))
            Add(&sScore[i], -5);
    }
}

typedef void (*CrystalAILayer)(void);

static const CrystalAILayer sLayers[] =
{
    AI_Basic, AI_Setup, AI_Types, AI_Offensive, AI_Smart,
    AI_Opportunist, AI_Aggressive, AI_Cautious, AI_Status, AI_Risky,
};

// AIChooseMove after the lock-in checks.
static u8 CrystalAIChooseMoveSlot(u16 aiFlags)
{
    u8 scores[MAX_MON_MOVES];
    u8 i, layer, pos;
    u16 disabled = gDisableStructs[sAI].disabledMove;

    sScore = scores;
    for (i = 0; i < MAX_MON_MOVES; i++)
        scores[i] = 20;
    if (disabled != MOVE_NONE)
    {
        for (i = 0; i < MAX_MON_MOVES; i++)
            if (gBattleMons[sAI].moves[i] == disabled)
            {
                scores[i] = 80;
                break;
            }
    }
    for (i = 0; i < MAX_MON_MOVES; i++)
        if (gBattleMons[sAI].pp[i] == 0)
            scores[i] = 80;

    for (layer = 0; layer < ARRAY_COUNT(sLayers); layer++)
        if (aiFlags & (1 << layer))
            sLayers[layer]();

    // Decrement every score in turn until one reaches 0, then undo the
    // extra decrement of the moves before it in that round.
    pos = 0;
    while (TRUE)
    {
        if (gBattleMons[sAI].moves[pos] == MOVE_NONE)
        {
            pos = 0;
            continue;
        }
        if (--scores[pos] == 0)
            break;
        if (++pos == MAX_MON_MOVES)
            pos = 0;
    }
    for (i = 0; i <= pos; i++)
        scores[i]++;
    // Only moves left at exactly 1 can be picked.
    do
        i = Rand8() & (MAX_MON_MOVES - 1);
    while (gBattleMons[sAI].moves[i] == MOVE_NONE || scores[i] != 1);
    return i;
}

// ---------------------------------------------------------------------------
// items.asm
// ---------------------------------------------------------------------------
// AI_Items in the original order, with the original item ids, which the
// base-reward bug below compares against.
static const struct { u8 crystalId; u16 item; } sAIItems[] =
{
    {0x0E, ITEM_FULL_RESTORE},
    {0x0F, ITEM_MAX_POTION},
    {0x10, ITEM_HYPER_POTION},
    {0x11, ITEM_SUPER_POTION},
    {0x12, ITEM_POTION},
    {0x21, ITEM_X_ACCURACY},
    {0x26, ITEM_FULL_HEAL},
    {0x29, ITEM_GUARD_SPEC},
    {0x2C, ITEM_DIRE_HIT},
    {0x31, ITEM_X_ATTACK},
    {0x33, ITEM_X_DEFEND},
    {0x34, ITEM_X_SPEED},
    {0x35, ITEM_X_SPECIAL},
};

// wEnemyTrainerItem1, wEnemyTrainerItem2, wEnemyTrainerBaseReward and the
// two wEnemyTrainerAIFlags bytes that follow it in memory.
static EWRAM_DATA u8 sTrainerItems[5] = {0};
static EWRAM_DATA u8 sItemSwitchFlags = 0;

static u8 CrystalItemId(u16 item)
{
    u8 i;
    if (item == ITEM_NONE)
        return 0;
    for (i = 0; i < ARRAY_COUNT(sAIItems); i++)
        if (sAIItems[i].item == item)
            return sAIItems[i].crystalId;
    return 0xFE; // an item the AI never uses
}

void CrystalAI_InitBattle(void)
{
    const struct CrystalTrainerClassInfo *info = GetCrystalTrainerClassInfo(gTrainerBattleOpponent_A);
    u8 i;
    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
        sHasChosenMove[i] = FALSE;
    if (info == NULL || !(gBattleTypeFlags & BATTLE_TYPE_TRAINER))
    {
        memset(sTrainerItems, 0, sizeof(sTrainerItems));
        sItemSwitchFlags = 0;
        return;
    }
    sTrainerItems[0] = CrystalItemId(info->items[0]);
    sTrainerItems[1] = CrystalItemId(info->items[1]);
    sTrainerItems[2] = info->baseReward;
    sTrainerItems[3] = info->aiFlags >> 8;
    sTrainerItems[4] = info->aiFlags & 0xFF;
    sItemSwitchFlags = info->itemSwitchFlags;
}

static bool8 IsHighestLevel(void)
{
    u8 i, count = PartyCount(gEnemyParty), highest = 0;
    for (i = 0; i < count; i++)
    {
        u8 level = GetMonData(&gEnemyParty[i], MON_DATA_LEVEL, NULL);
        if (level >= highest)
            highest = level;
    }
    return GetMonData(&gEnemyParty[gBattlerPartyIndexes[sAI]], MON_DATA_LEVEL, NULL) >= highest;
}

// The handlers return TRUE to use the item (no carry).
static bool8 Item_Status(void)
{
    if (CrystalStatus(sAI) == 0)
        return FALSE;
    if (sItemSwitchFlags & CRYSTAL_CONTEXT_USE)
    {
        // wEnemyToxicCount counts Toxic turns like the engine's counter.
        if (IsBadlyPoisoned(sAI)
         && ((gBattleMons[sAI].status1 & STATUS1_TOXIC_COUNTER) >> 8) >= 4
         && AI_50_50())
            return TRUE;
        return (CrystalStatus(sAI) & (STATUS1_FREEZE | STATUS1_SLEEP)) != 0;
    }
    if (sItemSwitchFlags & CRYSTAL_ALWAYS_USE)
        return TRUE;
    return Rand8() < PERCENT(20) - 1;
}

static bool8 Item_Heal(void)
{
    if (sItemSwitchFlags & CRYSTAL_CONTEXT_USE)
    {
        if (AboveHalfHP(sAI))
            return FALSE;
        if (!AboveQuarterHP(sAI))
            return TRUE;
        return Rand8() < PERCENT(20) - 1;
    }
    if (AboveHalfHP(sAI))
        return FALSE;
    if (sItemSwitchFlags & CRYSTAL_UNKNOWN_USE)
    {
        if (AboveQuarterHP(sAI))
            return FALSE;
        return Rand8() >= PERCENT(20) - 1;
    }
    if (!AboveQuarterHP(sAI))
        return TRUE;
    return Rand8() < PERCENT(50) + 1;
}

static bool8 Item_X(void)
{
    if (TurnsTaken(sAI) == 0)
    {
        if (sItemSwitchFlags & CRYSTAL_ALWAYS_USE)
            return TRUE;
        if (Rand8() < PERCENT(50) + 1)
            return FALSE;
        if (sItemSwitchFlags & CRYSTAL_CONTEXT_USE)
            return TRUE;
        return Rand8() >= PERCENT(50) + 1;
    }
    if (!(sItemSwitchFlags & CRYSTAL_ALWAYS_USE))
        return FALSE;
    return Rand8() < PERCENT(20) - 1;
}

static bool8 ShouldUseItem(u16 item)
{
    switch (item)
    {
    case ITEM_FULL_RESTORE:
        if (Item_Heal())
            return TRUE;
        return (sItemSwitchFlags & CRYSTAL_CONTEXT_USE) && Item_Status();
    case ITEM_MAX_POTION:
    case ITEM_HYPER_POTION:
    case ITEM_SUPER_POTION:
    case ITEM_POTION:
        return Item_Heal();
    case ITEM_FULL_HEAL:
        return Item_Status();
    default:
        return Item_X();
    }
}

// AI_TryItem. Returns the engine item to use, or ITEM_NONE.
static u16 AI_TryItem(void)
{
    u8 i, slot = 0;
    if ((sTrainerItems[0] | sTrainerItems[1]) == 0)
        return ITEM_NONE;
    if (!IsHighestLevel())
        return ITEM_NONE;
    // The item pointer starts at item 1 and is only moved back to it after
    // a miss on item 2, so after a refused item 2 it compares item 2 and
    // the base reward byte (docs/bugs_and_glitches.md).
    for (i = 0; i < ARRAY_COUNT(sAIItems); i++)
    {
        if (sTrainerItems[slot] != sAIItems[i].crystalId)
        {
            if (slot + 1 >= ARRAY_COUNT(sTrainerItems) || sTrainerItems[slot + 1] != sAIItems[i].crystalId)
                continue;
            slot++;
        }
        if (!ShouldUseItem(sAIItems[i].item))
            continue;
        sTrainerItems[slot] = 0;
        // Using an item resets these, as the original does.
        gBattleMons[sAI].status2 &= ~(STATUS2_BIDE | STATUS2_RAGE);
        gDisableStructs[sAI].furyCutterCounter = 0;
        gDisableStructs[sAI].protectUses = 0;
        gDisableStructs[sAI].crystalRageCounter = 0;
        gLastResultingMoves[sAI] = MOVE_NONE;
        return sAIItems[i].item;
    }
    return ITEM_NONE;
}

// AI_SwitchOrTryItem after the lock-in checks.
static u8 AI_SwitchOrTryItem(u16 *item, u8 *slot)
{
    u8 param, chance, i, alive = 0;
    bool8 doSwitch = FALSE;

    if (IsTrapped(sPlayer) || IsWrapped(sAI))
        goto try_item;
    if (sItemSwitchFlags & CRYSTAL_SWITCH_OFTEN)
    {
        param = CheckAbleToSwitch();
        chance = param & 0xF0;
        if (chance == 0)
            goto try_item;
        if (chance == 0x10)
            doSwitch = Rand8() < PERCENT(50) + 1;
        else if (chance == 0x20)
            doSwitch = Rand8() < PERCENT(79) - 1;
        else
            doSwitch = Rand8() >= PERCENT(4);
    }
    else if (sItemSwitchFlags & CRYSTAL_SWITCH_RARELY)
    {
        param = CheckAbleToSwitch();
        chance = param & 0xF0;
        if (chance == 0)
            goto try_item;
        if (chance == 0x10)
            doSwitch = Rand8() < PERCENT(8);
        else if (chance == 0x20)
            doSwitch = Rand8() < PERCENT(12);
        else
            doSwitch = Rand8() >= PERCENT(79) - 1;
    }
    else if (sItemSwitchFlags & CRYSTAL_SWITCH_SOMETIMES)
    {
        param = CheckAbleToSwitch();
        chance = param & 0xF0;
        if (chance == 0)
            goto try_item;
        if (chance == 0x10)
            doSwitch = Rand8() < PERCENT(20) - 1;
        else if (chance == 0x20)
            doSwitch = Rand8() < PERCENT(50) + 1;
        else
            doSwitch = Rand8() >= PERCENT(20) - 1;
    }
    else
    {
        goto try_item;
    }
    if (!doSwitch)
        goto try_item;
    // AI_TrySwitch: switch only with two or more mons still standing; if
    // not, the enemy attacks and no item is tried.
    for (i = 0; i < PARTY_SIZE; i++)
        if (PartyHP(&gEnemyParty[i]))
            alive++;
    if (alive < 2)
        return CRYSTAL_AI_ACTION_MOVE;
    *slot = param & 0xF;
    return CRYSTAL_AI_ACTION_SWITCH;

try_item:
    *item = AI_TryItem();
    return *item != ITEM_NONE ? CRYSTAL_AI_ACTION_ITEM : CRYSTAL_AI_ACTION_MOVE;
}

// ---------------------------------------------------------------------------
// Engine hooks
// ---------------------------------------------------------------------------
static bool8 IsGen2Mon(u8 battler)
{
    return gBattleMons[battler].species >= SPECIES_BULBASAUR && gBattleMons[battler].species <= SPECIES_CELEBI
        && gBattleMons[battler].ability == ABILITY_NONE;
}

bool8 CrystalAI_IsActive(u8 battler)
{
    if (GetBattlerSide(battler) != B_SIDE_OPPONENT || !(gBattleTypeFlags & BATTLE_TYPE_TRAINER)
     || (gBattleTypeFlags & (BATTLE_TYPE_DOUBLE | BATTLE_TYPE_LINK | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_TWO_OPPONENTS
                           | BATTLE_TYPE_EREADER_TRAINER | BATTLE_TYPE_TRAINER_HILL | BATTLE_TYPE_SECRET_BASE
                           | BATTLE_TYPE_RECORDED | BATTLE_TYPE_DUDE_TUTORIAL)))
        return FALSE;
    if (GetCrystalTrainerClassInfo(gTrainerBattleOpponent_A) == NULL)
        return FALSE;
    return IsGen2Mon(battler) && IsGen2Mon(battler ^ BIT_SIDE);
}

static void SetBattlers(u8 battler)
{
    u32 enemySpeed, playerSpeed;
    sAI = battler;
    sPlayer = battler ^ BIT_SIDE;
    if (!CrystalGetEffectiveSpeed(sAI, &enemySpeed) || !CrystalGetEffectiveSpeed(sPlayer, &playerSpeed))
    {
        enemySpeed = gBattleMons[sAI].speed;
        playerSpeed = gBattleMons[sPlayer].speed;
    }
    sEnemyFaster = enemySpeed > playerSpeed;
}

// CheckEnemyLockedIn
static bool8 EnemyLockedIn(void)
{
    return (gBattleMons[sAI].status2 & (STATUS2_RECHARGE | STATUS2_MULTIPLETURNS | STATUS2_BIDE | STATUS2_LOCK_CONFUSE))
        || IsRollingOut(sAI);
}

static bool8 HasUsableMove(void)
{
    u8 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
        if (gBattleMons[sAI].moves[i] != MOVE_NONE && gBattleMons[sAI].pp[i] != 0
         && gBattleMons[sAI].moves[i] != gDisableStructs[sAI].disabledMove)
            return TRUE;
    return FALSE;
}

// Runs at action selection: AIChooseMove first (the original picks the
// move at the start of the turn), then AI_SwitchOrTryItem, whose type
// checks read the chosen move's type.
u8 CrystalAI_ChooseAction(u8 battler, u16 *item, u8 *slot)
{
    const struct CrystalTrainerClassInfo *info;
    u16 move;

    sHasChosenMove[battler] = FALSE;
    if (!CrystalAI_IsActive(battler))
        return CRYSTAL_AI_ACTION_NONE;
    info = GetCrystalTrainerClassInfo(gTrainerBattleOpponent_A);
    SetBattlers(battler);
    if (EnemyLockedIn())
        return CRYSTAL_AI_ACTION_MOVE;
    if (HasUsableMove())
    {
        sChosenMoveSlot[battler] = CrystalAIChooseMoveSlot(info->aiFlags);
        sHasChosenMove[battler] = TRUE;
    }
    if (gDisableStructs[sAI].encoredMove != MOVE_NONE)
        move = gDisableStructs[sAI].encoredMove;
    else if (sHasChosenMove[battler])
        move = gBattleMons[sAI].moves[sChosenMoveSlot[battler]];
    else
        move = MOVE_STRUGGLE;
    sBugMoveType = GetCrystalMove(move)->type;
    return AI_SwitchOrTryItem(item, slot);
}

bool8 CrystalAI_ChooseMove(u8 battler, u8 *slot)
{
    if (!sHasChosenMove[battler] || !CrystalAI_IsActive(battler))
        return FALSE;
    sHasChosenMove[battler] = FALSE;
    *slot = sChosenMoveSlot[battler];
    gBattlerTarget = battler ^ BIT_SIDE;
    return TRUE;
}
