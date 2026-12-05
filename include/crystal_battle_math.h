#ifndef GUARD_CRYSTAL_BATTLE_MATH_H
#define GUARD_CRYSTAL_BATTLE_MATH_H

#include "gba/types.h"

struct BattlePokemon;

// Crystal stores current battle stats separately from the original party
// stats. The GBA engine keeps the originals, so retain the order in which
// Crystal last rebuilt them instead of applying badge boosts cumulatively.
#define CRYSTAL_STATUS_BEFORE_BADGES 0
#define CRYSTAL_STATUS_AFTER_BADGES  1
#define CRYSTAL_STATUS_IGNORED       2
#define CRYSTAL_STATS_UNSUPPORTED   3
extern u8 gCrystalBattleStatPolicy[];
void CrystalMarkBattlerStatsInitialized(u8 battler);
void CrystalMarkBattlerStatsRecalculated(u8 battler);
void CrystalMarkBattlerStatusApplied(u8 battler);
u8 CrystalGetJohtoBadgeMask(void);
u16 CrystalApplyBadgeTypeDamage(u16 damage, u8 type, u8 battler);
bool8 CrystalGetEffectiveSpeed(u8 battler, u32 *speed);

// A bounded opening-battle gate shared with the command/AI critical multiplier.
bool8 CrystalUsesOpeningBaseDamage(struct BattlePokemon *attacker, struct BattlePokemon *defender,
                                      u32 move, u16 sideStatus, u16 powerOverride, u8 typeOverride,
                                      u8 battlerIdAtk, u8 battlerIdDef);

// Original Crystal's StatLevelMultipliers, indexed by the GBA's 0..12 stages.
// Keep this separate from the legacy table: its other consumers remain unaudited.
static inline u16 CrystalApplyBattleStatStage(u16 stat, u8 stage)
{
    static const u8 ratios[13][2] =
    {
        {25, 100}, {28, 100}, {33, 100}, {40, 100}, {50, 100}, {66, 100},
        {1, 1}, {15, 10}, {2, 1}, {25, 10}, {3, 1}, {35, 10}, {4, 1}
    };
    u32 result;

    if (stage > 12)
        stage = 12;
    result = (u32)stat * ratios[stage][0] / ratios[stage][1];
    if (result == 0)
        result = 1;
    if (result > 999)
        result = 999;
    return result;
}

struct CrystalBattleStats
{
    u16 attack, defense, speed, spAttack, spDefense;
};

static inline u16 CrystalBoostBadgeStat(u16 stat)
{
    u32 result = (u32)stat + stat / 8;
    return result > 999 ? 999 : result;
}

static inline u16 CrystalStatusReducedStat(u16 stat, u8 divisor)
{
    stat /= divisor;
    return stat == 0 ? 1 : stat;
}

static inline void CrystalApplyBattleStatus(struct CrystalBattleStats *stats, bool8 burn, bool8 paralysis)
{
    if (burn)
        stats->attack = CrystalStatusReducedStat(stats->attack, 2);
    if (paralysis)
        stats->speed = CrystalStatusReducedStat(stats->speed, 4);
}

// BadgeStatBoosts/BoostStat in Crystal's battle/core.asm. The Glacier
// Special Defense check uses A left by BoostStat, not the badge register.
// Preserve that bug: its carry after SRL depends on boosted Special Attack.
static inline void CrystalApplyBadgeStats(struct CrystalBattleStats *stats, u8 badges)
{
    if (badges & (1 << 0))
        stats->attack = CrystalBoostBadgeStat(stats->attack);
    if (badges & (1 << 4))
        stats->defense = CrystalBoostBadgeStat(stats->defense);
    if (badges & (1 << 2))
        stats->speed = CrystalBoostBadgeStat(stats->speed);
    if (badges & (1 << 6))
    {
        u16 boosted = CrystalBoostBadgeStat(stats->spAttack);
        u8 remainingA;
        stats->spAttack = boosted;
        if (boosted == 999)
            remainingA = 999 & 0xFF;
        else
            remainingA = (boosted >> 8) - (999 >> 8) - ((boosted & 0xFF) < (999 & 0xFF));
        if (remainingA & 1)
            stats->spDefense = CrystalBoostBadgeStat(stats->spDefense);
    }
}

// Input/output order is Attack, Defense, Speed, Special Attack, Special
// Defense. Successful ordinary stat changes rebuild ALL five originals before
// badges. Ordinary opponent accuracy/evasion drops do not rebuild these stats.
static inline struct CrystalBattleStats CrystalCalculateBattleStats(
    const struct CrystalBattleStats *original, const u8 stages[5], u8 badges,
    u8 statusPolicy, bool8 burn, bool8 paralysis)
{
    struct CrystalBattleStats stats;
    stats.attack = CrystalApplyBattleStatStage(original->attack, stages[0]);
    stats.defense = CrystalApplyBattleStatStage(original->defense, stages[1]);
    stats.speed = CrystalApplyBattleStatStage(original->speed, stages[2]);
    stats.spAttack = CrystalApplyBattleStatStage(original->spAttack, stages[3]);
    stats.spDefense = CrystalApplyBattleStatStage(original->spDefense, stages[4]);
    if (statusPolicy == CRYSTAL_STATUS_BEFORE_BADGES)
        CrystalApplyBattleStatus(&stats, burn, paralysis);
    CrystalApplyBadgeStats(&stats, badges);
    if (statusPolicy == CRYSTAL_STATUS_AFTER_BADGES)
        CrystalApplyBattleStatus(&stats, burn, paralysis);
    return stats;
}

// DoBadgeTypeBoosts applies before STAB and type matchups. A nonzero badge
// increment has a floor of one, and the 16-bit sum saturates on carry.
static inline u16 CrystalBoostBadgeTypeDamage(u16 damage)
{
    u32 increment = damage / 8;
    u32 result;
    if (increment == 0)
        increment = 1;
    result = (u32)damage + increment;
    return result > 65535 ? 65535 : result;
}

// The selected stats are already staged/status/badge adjusted, except when
// CheckDamageStatsCritical selects BOTH original, unmodified party stats.
static inline u16 CrystalBaseDamageFromSelectedStatsWithTypeBoost(u8 level, u8 power,
                                                    u16 attack, u16 defense, bool8 critical, bool8 matchingTypeItem)
{
    u32 damage;
    if (attack == 0)
        attack = 1;
    if (defense == 0)
        defense = 1;
    while (attack > 255 || defense > 255)
    {
        attack = CrystalStatusReducedStat(attack, 4);
        defense = CrystalStatusReducedStat(defense, 4);
    }
    damage = ((u32)level * 2 / 5 + 2) * power * attack;
    damage /= defense;
    damage /= 50;
    // DamageCalc applies matching type items to this subtotal, before the
    // critical multiplier, damage cap and final +2. Pink Bow/Charcoal are
    // the bounded callers; this is not a blanket GenIII held-effect port.
    if (matchingTypeItem)
        damage = damage * 110 / 100;
    if (critical)
        damage *= 2;
    if (damage > 997)
        damage = 997;
    return damage + 2;
}

// Preserve the earlier fixture/helper API while using the same original
// ten-percent item point for Charcoal's Fire and Pink Bow's Normal match.
static inline u16 CrystalBaseDamageFromSelectedStatsWithPinkBow(u8 level, u8 power,
                                                    u16 attack, u16 defense, bool8 critical, bool8 pinkBow)
{
    return CrystalBaseDamageFromSelectedStatsWithTypeBoost(level, power, attack, defense, critical, pinkBow);
}

static inline u16 CrystalBaseDamageFromSelectedStats(u8 level, u8 power,
                                                    u16 attack, u16 defense, bool8 critical)
{
    return CrystalBaseDamageFromSelectedStatsWithPinkBow(level, power, attack, defense, critical, 0);
}

// Port of ordinary physical/special Player/EnemyAttackDamage, TruncateHL_BC
// and DamageCalc. The caller selects Attack/Defense or Special Attack/Defense.
// Inputs are original unmodified stats, not previously stage-adjusted values.
// Screens, damage items, badges, dynamic power/type and link rules are
// excluded by the integration gate rather than silently treated as faithful.
static inline u16 CrystalOpeningBaseDamage(u8 level, u8 power, u16 attack, u16 defense,
                                          u8 attackStage, u8 defenseStage, bool8 critical, bool8 physicalBurn)
{
    u32 damage;

    // CheckDamageStatsCritical returns carry only for attack stage > defense
    // stage on a critical hit; otherwise BOTH unmodified stats are selected.
    if (!critical || attackStage > defenseStage)
    {
        attack = CrystalApplyBattleStatStage(attack, attackStage);
        defense = CrystalApplyBattleStatStage(defense, defenseStage);
        // CalcBattleStats caps the staged stat first; ApplyBrnEffectOnAttack
        // then halves current Attack. A critical that selects unmodified
        // stats skips both the stages and the burn reduction.
        if (physicalBurn)
        {
            attack /= 2;
            if (attack == 0)
                attack = 1;
        }
    }
    if (attack == 0)
        attack = 1;
    if (defense == 0)
        defense = 1;

    // In a non-link battle Crystal repeats the joint /4 truncation until both
    // stats fit in one byte. Either truncated stat has a floor of one.
    while (attack > 255 || defense > 255)
    {
        attack /= 4;
        defense /= 4;
        if (attack == 0)
            attack = 1;
        if (defense == 0)
            defense = 1;
    }
    damage = ((u32)level * 2 / 5 + 2) * power * attack;
    damage /= defense;
    damage /= 50;
    if (critical)
        damage *= 2;
    if (damage > 997)
        damage = 997;
    return damage + 2;
}

#endif // GUARD_CRYSTAL_BATTLE_MATH_H
