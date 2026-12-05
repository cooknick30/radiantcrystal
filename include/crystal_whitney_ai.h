#ifndef GUARD_CRYSTAL_WHITNEY_AI_H
#define GUARD_CRYSTAL_WHITNEY_AI_H

#include "gba/types.h"
#include "constants/moves.h"

struct CrystalWhitneyAIState
{
    u16 moves[4], damage[4], disabledMove;
    u8 pp[4], power[4], matchup[4];
    u16 enemyHP, enemyMaxHP, playerHP;
    u16 lastPlayerMove, lastPlayerCounter;
    u8 lastPower, mimicMatchup, encoreMatchup;
    u8 enemyFaster, playerTurnsTaken, oppositeGender;
    u8 playerEncored, playerInLove;
    u8 enemyInLove, enemyConfused, enemyParalysed, enemyAccuracy, playerEvasion;
};

static inline bool8 CrystalWhitneyUsefulMove(u16 move)
{
    static const u16 list[] = {MOVE_DOUBLE_EDGE, MOVE_SING, MOVE_FLAMETHROWER, MOVE_HYDRO_PUMP,
        MOVE_SURF, MOVE_ICE_BEAM, MOVE_BLIZZARD, MOVE_HYPER_BEAM, MOVE_SLEEP_POWDER,
        MOVE_THUNDERBOLT, MOVE_THUNDER, MOVE_EARTHQUAKE, MOVE_TOXIC, MOVE_PSYCHIC,
        MOVE_HYPNOSIS, MOVE_RECOVER, MOVE_FIRE_BLAST, MOVE_SOFT_BOILED, MOVE_SUPER_FANG};
    u8 i;
    for (i = 0; i < sizeof(list) / sizeof(list[0]); i++)
        if (list[i] == move)
            return 1;
    return 0;
}

static inline bool8 CrystalWhitneyEncoreMove(u16 move)
{
    static const u16 list[] = {MOVE_SWORDS_DANCE, MOVE_WHIRLWIND, MOVE_LEER, MOVE_ROAR,
        MOVE_DISABLE, MOVE_MIST, MOVE_LEECH_SEED, MOVE_GROWTH, MOVE_POISON_POWDER,
        MOVE_STRING_SHOT, MOVE_MEDITATE, MOVE_AGILITY, MOVE_TELEPORT, MOVE_SCREECH,
        MOVE_HAZE, MOVE_FOCUS_ENERGY, MOVE_DREAM_EATER, MOVE_POISON_GAS, MOVE_SPLASH,
        MOVE_SHARPEN, MOVE_CONVERSION, MOVE_SUPER_FANG, MOVE_SUBSTITUTE, MOVE_TRIPLE_KICK,
        MOVE_SPIDER_WEB, MOVE_MIND_READER, MOVE_FLAME_WHEEL, MOVE_AEROBLAST, MOVE_COTTON_SPORE,
        MOVE_POWDER_SNOW};
    u8 i;
    for (i = 0; i < sizeof(list) / sizeof(list[0]); i++)
        if (list[i] == move)
            return 1;
    return 0;
}

// Literal layers for Whitney's canonical eight moves. SETUP/CAUTIOUS have no
// applicable entries in this set; METRONOME, DoubleSlap and Stomp have no
// SMART handlers. Scores are original unsigned bytes, LOWER is preferred.
static inline void CrystalWhitneyAIScores(const struct CrystalWhitneyAIState *s,
                                          u8 score[4], u8 (*draw)(void *), void *context)
{
    u8 i, strongest = 255;
    u16 highest = 0;
    for (i = 0; i < 4; i++)
    {
        score[i] = (!s->pp[i] || s->moves[i] == s->disabledMove) ? 80 : 20;
        if ((s->moves[i] == MOVE_MILK_DRINK && s->enemyHP == s->enemyMaxHP)
            || (s->moves[i] == MOVE_ENCORE && s->playerEncored)
            || (s->moves[i] == MOVE_ATTRACT && (!s->oppositeGender || s->playerInLove)))
            score[i] += 10;
    }
    // SMART, in move-slot order. Preserve all threshold inequalities and
    // branch-specific draws from scoring.asm, not nominal percentages.
    for (i = 0; i < 4; i++)
    {
        switch (s->moves[i])
        {
        case MOVE_MIMIC:
            if (!s->lastPlayerCounter)
                score[i] += s->enemyFaster ? 10 : 1;
            else if (2 * s->enemyHP <= s->enemyMaxHP || s->mimicMatchup < 10)
                score[i]++;
            else
            {
                if (s->mimicMatchup > 10 && draw(context) >= 128)
                    score[i]--;
                if (CrystalWhitneyUsefulMove(s->lastPlayerCounter) && draw(context) >= 128)
                    score[i]--;
            }
            break;
        case MOVE_ENCORE:
            if (!s->enemyFaster)
                score[i] += 3;
            else if (!s->lastPlayerMove)
                score[i] += 10;
            else if (s->lastPower && s->encoreMatchup > 0 && s->encoreMatchup < 10)
                break;
            else if ((s->lastPower && s->encoreMatchup == 0)
                || CrystalWhitneyEncoreMove(s->lastPlayerCounter))
            {
                if (draw(context) >= 70) // 28 percent -1
                    score[i] -= 2;
            }
            else
                score[i] += 3;
            break;
        case MOVE_ROLLOUT:
            if (s->enemyInLove || s->enemyConfused || s->enemyParalysed
                || 4 * s->enemyHP <= s->enemyMaxHP || s->enemyAccuracy < 6 || s->playerEvasion >= 7)
            {
                if (draw(context) >= 50) // AI_80_20
                    score[i]++;
            }
            else if (draw(context) < 200) // 79 percent -1
                score[i] -= 2;
            break;
        case MOVE_ATTRACT:
            if (s->playerTurnsTaken == 0)
            {
                if (draw(context) < 200)
                    score[i]--;
            }
            else if (draw(context) >= 50)
                score[i]++;
            break;
        case MOVE_MILK_DRINK:
            if (4 * s->enemyHP <= s->enemyMaxHP)
            {
                if (draw(context) >= 25)
                    score[i] -= 2;
            }
            else if (2 * s->enemyHP > s->enemyMaxHP)
                score[i]++;
            break;
        }
    }
    // AGGRESSIVE chooses the LAST equal-damage move, including a zero tie.
    for (i = 0; i < 4; i++)
        if (s->power[i] && s->damage[i] >= highest)
        {
            highest = s->damage[i];
            strongest = i;
        }
    for (i = 0; i < 4; i++)
    {
        if (strongest != 255 && strongest != i && s->power[i] >= 2)
            score[i]++;
        // STATUS applies to damaging moves, not normal-type Attract.
        if (s->power[i] && !s->matchup[i])
            score[i] += 10;
        // RISKY tests carry: equal damage is NOT a predicted KO here.
        if (s->power[i] && s->damage[i] > s->playerHP)
            score[i] -= 5;
    }
}

static inline u8 CrystalWhitneyAIPick(const struct CrystalWhitneyAIState *s, const u8 score[4],
                                     u8 (*draw)(void *), void *context)
{
    u8 i, lowest = 255;
    for (i = 0; i < 4; i++)
        if (s->moves[i] && score[i] < lowest)
            lowest = score[i];
    do
    {
        i = draw(context) & 3;
    } while (!s->moves[i] || score[i] != lowest);
    return i;
}

bool8 CrystalWhitneyChooseMove(u8 battler, u8 *chosen);
bool8 CrystalWhitneyCanSkipSwitch(u8 battler);

#endif
