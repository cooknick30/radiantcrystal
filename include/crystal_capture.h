#ifndef GUARD_CRYSTAL_CAPTURE_H
#define GUARD_CRYSTAL_CAPTURE_H

#include "gba/types.h"

/* Original Crystal PokeBallEffect, before the separate throw animation.
 * Only the ordinary Poke Ball is covered here; its catch rate is unmodified.
 * Max HP above 341 has an original low-byte overflow/division-by-zero bug.
 * Return false outside the bounded, nonzero-divisor range; the caller must
 * retain its explicit fallback rather than silently "fixing" that behavior.
 * The bool is sleep OR freeze. Poison/burn/paralysis add nothing in Crystal.
 */
static bool8 CrystalPokeBallCatchThreshold(u8 catchRate, u16 hp, u16 maxHP,
                                          bool8 asleepOrFrozen, u8 *threshold)
{
    u16 twiceHP;
    u16 tripleMaxHP;
    u16 result;

    if (threshold == 0 || maxHP == 0 || maxHP > 341 || hp == 0 || hp > maxHP)
        return 0;

    twiceHP = hp * 2;
    tripleMaxHP = maxHP * 3;
    if (tripleMaxHP > 255)
    {
        twiceHP >>= 2;
        tripleMaxHP >>= 2;
        if ((u8)twiceHP == 0)
            twiceHP = 1;
    }
    result = (u16)catchRate * ((u8)tripleMaxHP - (u8)twiceHP) / (u8)tripleMaxHP;
    if (result == 0)
        result = 1;
    if (asleepOrFrozen)
        result += 10;
    if (result > 255)
        result = 255;
    *threshold = result;
    return 1;
}

/* Crystal always consumes one decision byte for an ordinary Poke Ball,
 * including final threshold 255. Equality catches: the decision is <=.
 * RNG ownership is kept at the command callsite; this helper consumes none.
 */
static bool8 CrystalPokeBallSucceeds(u8 threshold, u8 randomByte)
{
    return randomByte <= threshold;
}

/* Original GetPokeBallWobble table. This does not decide whether a catch
 * succeeds. On a failed catch, each of up to three visual wobbles consumes
 * a separate random byte and continues only when byte < this threshold.
 * A successful catch's animation uses no additional wobble RNG draws.
 */
static u8 CrystalPokeBallWobbleThreshold(u8 finalCatchRate)
{
    static const u8 probabilities[][2] = {
        {1, 63}, {2, 75}, {3, 84}, {4, 90}, {5, 95}, {7, 103},
        {10, 113}, {15, 126}, {20, 134}, {30, 149}, {40, 160}, {50, 169},
        {60, 177}, {80, 191}, {100, 201}, {120, 211}, {140, 220},
        {160, 227}, {180, 234}, {200, 240}, {220, 246}, {240, 251},
        {254, 253}, {255, 255}
    };
    u8 i;

    for (i = 0; i < sizeof(probabilities) / sizeof(probabilities[0]); i++)
    {
        if (finalCatchRate <= probabilities[i][0])
            return probabilities[i][1];
    }
    return 255;
}

/* GBA throw-animation result: 4 means caught, 0..3 are failure wobbles.
 * The catch is decided FIRST by exactly one byte, independently of wobbles.
 * Passing Random keeps the engine's RNG stream; it does not make that stream
 * identical to original Crystal. Failed visual wobbles take 1..3 more draws.
 */
static u8 CrystalPokeBallThrowResult(u8 threshold, u16 (*nextRandom)(void))
{
    u8 shakes;
    u8 wobbleThreshold;

    if (CrystalPokeBallSucceeds(threshold, (u8)nextRandom()))
        return 4;
    wobbleThreshold = CrystalPokeBallWobbleThreshold(threshold);
    for (shakes = 0; shakes < 3; shakes++)
    {
        if ((u8)nextRandom() >= wobbleThreshold)
            break;
    }
    return shakes;
}

#endif /* GUARD_CRYSTAL_CAPTURE_H */
