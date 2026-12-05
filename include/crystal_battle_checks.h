#ifndef GUARD_CRYSTAL_BATTLE_CHECKS_H
#define GUARD_CRYSTAL_BATTLE_CHECKS_H

/* Original Crystal effect_commands.asm / data/battle tables.
 * Callers supply GBA stage indices0..12 (Crystal's1..13 minus1).
 * Random's byte source is still the GBA generator; these helpers restore the
 * comparison arithmetic, not the original BattleRandom sequence.
 */
static inline u8 CrystalCriticalThreshold(u16 species, u16 item, u16 move,
                                         bool8 focusEnergy, bool8 scopeLens)
{
    static const u8 thresholds[] = {17, 32, 64, 85, 128, 128, 128};
    u8 stage = 0;

    /* These species items jump straight to Tally in the original routine. */
    if ((species == SPECIES_CHANSEY && item == ITEM_LUCKY_PUNCH)
     || (species == SPECIES_FARFETCHD && item == ITEM_STICK))
        stage = 2;
    else
    {
        if (focusEnergy)
            stage++;
        if (move == MOVE_KARATE_CHOP || move == MOVE_RAZOR_WIND
         || move == MOVE_RAZOR_LEAF || move == MOVE_CRABHAMMER
         || move == MOVE_SLASH || move == MOVE_AEROBLAST
         || move == MOVE_CROSS_CHOP)
            stage += 2;
        if (scopeLens)
            stage++;
    }
    return thresholds[stage];
}

// Exact original move bytes from pinned pokecrystal data/moves/moves.asm.
// Move IDs1..251 agree with the GBA constants; index0 is not a usable move.
static inline u8 CrystalOriginalMoveAccuracy(u16 move)
{
    static const u8 values[252] = {
        0, // NONE
        255, // 1: POUND
        255, // 2: KARATE_CHOP
        216, // 3: DOUBLESLAP
        216, // 4: COMET_PUNCH
        216, // 5: MEGA_PUNCH
        255, // 6: PAY_DAY
        255, // 7: FIRE_PUNCH
        255, // 8: ICE_PUNCH
        255, // 9: THUNDERPUNCH
        255, // 10: SCRATCH
        255, // 11: VICEGRIP
        76, // 12: GUILLOTINE
        191, // 13: RAZOR_WIND
        255, // 14: SWORDS_DANCE
        242, // 15: CUT
        255, // 16: GUST
        255, // 17: WING_ATTACK
        255, // 18: WHIRLWIND
        242, // 19: FLY
        191, // 20: BIND
        191, // 21: SLAM
        255, // 22: VINE_WHIP
        255, // 23: STOMP
        255, // 24: DOUBLE_KICK
        191, // 25: MEGA_KICK
        242, // 26: JUMP_KICK
        216, // 27: ROLLING_KICK
        255, // 28: SAND_ATTACK
        255, // 29: HEADBUTT
        255, // 30: HORN_ATTACK
        216, // 31: FURY_ATTACK
        76, // 32: HORN_DRILL
        242, // 33: TACKLE
        255, // 34: BODY_SLAM
        216, // 35: WRAP
        216, // 36: TAKE_DOWN
        255, // 37: THRASH
        255, // 38: DOUBLE_EDGE
        255, // 39: TAIL_WHIP
        255, // 40: POISON_STING
        255, // 41: TWINEEDLE
        216, // 42: PIN_MISSILE
        255, // 43: LEER
        255, // 44: BITE
        255, // 45: GROWL
        255, // 46: ROAR
        140, // 47: SING
        140, // 48: SUPERSONIC
        229, // 49: SONICBOOM
        140, // 50: DISABLE
        255, // 51: ACID
        255, // 52: EMBER
        255, // 53: FLAMETHROWER
        255, // 54: MIST
        255, // 55: WATER_GUN
        204, // 56: HYDRO_PUMP
        255, // 57: SURF
        255, // 58: ICE_BEAM
        178, // 59: BLIZZARD
        255, // 60: PSYBEAM
        255, // 61: BUBBLEBEAM
        255, // 62: AURORA_BEAM
        229, // 63: HYPER_BEAM
        255, // 64: PECK
        255, // 65: DRILL_PECK
        204, // 66: SUBMISSION
        229, // 67: LOW_KICK
        255, // 68: COUNTER
        255, // 69: SEISMIC_TOSS
        255, // 70: STRENGTH
        255, // 71: ABSORB
        255, // 72: MEGA_DRAIN
        229, // 73: LEECH_SEED
        255, // 74: GROWTH
        242, // 75: RAZOR_LEAF
        255, // 76: SOLARBEAM
        191, // 77: POISONPOWDER
        191, // 78: STUN_SPORE
        191, // 79: SLEEP_POWDER
        255, // 80: PETAL_DANCE
        242, // 81: STRING_SHOT
        255, // 82: DRAGON_RAGE
        178, // 83: FIRE_SPIN
        255, // 84: THUNDERSHOCK
        255, // 85: THUNDERBOLT
        255, // 86: THUNDER_WAVE
        178, // 87: THUNDER
        229, // 88: ROCK_THROW
        255, // 89: EARTHQUAKE
        76, // 90: FISSURE
        255, // 91: DIG
        216, // 92: TOXIC
        255, // 93: CONFUSION
        255, // 94: PSYCHIC_M
        153, // 95: HYPNOSIS
        255, // 96: MEDITATE
        255, // 97: AGILITY
        255, // 98: QUICK_ATTACK
        255, // 99: RAGE
        255, // 100: TELEPORT
        255, // 101: NIGHT_SHADE
        255, // 102: MIMIC
        216, // 103: SCREECH
        255, // 104: DOUBLE_TEAM
        255, // 105: RECOVER
        255, // 106: HARDEN
        255, // 107: MINIMIZE
        255, // 108: SMOKESCREEN
        255, // 109: CONFUSE_RAY
        255, // 110: WITHDRAW
        255, // 111: DEFENSE_CURL
        255, // 112: BARRIER
        255, // 113: LIGHT_SCREEN
        255, // 114: HAZE
        255, // 115: REFLECT
        255, // 116: FOCUS_ENERGY
        255, // 117: BIDE
        255, // 118: METRONOME
        255, // 119: MIRROR_MOVE
        255, // 120: SELFDESTRUCT
        191, // 121: EGG_BOMB
        255, // 122: LICK
        178, // 123: SMOG
        255, // 124: SLUDGE
        216, // 125: BONE_CLUB
        216, // 126: FIRE_BLAST
        255, // 127: WATERFALL
        191, // 128: CLAMP
        255, // 129: SWIFT
        255, // 130: SKULL_BASH
        255, // 131: SPIKE_CANNON
        255, // 132: CONSTRICT
        255, // 133: AMNESIA
        204, // 134: KINESIS
        255, // 135: SOFTBOILED
        229, // 136: HI_JUMP_KICK
        191, // 137: GLARE
        255, // 138: DREAM_EATER
        140, // 139: POISON_GAS
        216, // 140: BARRAGE
        255, // 141: LEECH_LIFE
        191, // 142: LOVELY_KISS
        229, // 143: SKY_ATTACK
        255, // 144: TRANSFORM
        255, // 145: BUBBLE
        255, // 146: DIZZY_PUNCH
        255, // 147: SPORE
        178, // 148: FLASH
        204, // 149: PSYWAVE
        255, // 150: SPLASH
        255, // 151: ACID_ARMOR
        216, // 152: CRABHAMMER
        255, // 153: EXPLOSION
        204, // 154: FURY_SWIPES
        229, // 155: BONEMERANG
        255, // 156: REST
        229, // 157: ROCK_SLIDE
        229, // 158: HYPER_FANG
        255, // 159: SHARPEN
        255, // 160: CONVERSION
        255, // 161: TRI_ATTACK
        229, // 162: SUPER_FANG
        255, // 163: SLASH
        255, // 164: SUBSTITUTE
        255, // 165: STRUGGLE
        255, // 166: SKETCH
        229, // 167: TRIPLE_KICK
        255, // 168: THIEF
        255, // 169: SPIDER_WEB
        255, // 170: MIND_READER
        255, // 171: NIGHTMARE
        255, // 172: FLAME_WHEEL
        255, // 173: SNORE
        255, // 174: CURSE
        255, // 175: FLAIL
        255, // 176: CONVERSION2
        242, // 177: AEROBLAST
        216, // 178: COTTON_SPORE
        255, // 179: REVERSAL
        255, // 180: SPITE
        255, // 181: POWDER_SNOW
        255, // 182: PROTECT
        255, // 183: MACH_PUNCH
        229, // 184: SCARY_FACE
        255, // 185: FAINT_ATTACK
        191, // 186: SWEET_KISS
        255, // 187: BELLY_DRUM
        255, // 188: SLUDGE_BOMB
        255, // 189: MUD_SLAP
        216, // 190: OCTAZOOKA
        255, // 191: SPIKES
        127, // 192: ZAP_CANNON
        255, // 193: FORESIGHT
        255, // 194: DESTINY_BOND
        255, // 195: PERISH_SONG
        242, // 196: ICY_WIND
        255, // 197: DETECT
        204, // 198: BONE_RUSH
        255, // 199: LOCK_ON
        255, // 200: OUTRAGE
        255, // 201: SANDSTORM
        255, // 202: GIGA_DRAIN
        255, // 203: ENDURE
        255, // 204: CHARM
        229, // 205: ROLLOUT
        255, // 206: FALSE_SWIPE
        229, // 207: SWAGGER
        255, // 208: MILK_DRINK
        255, // 209: SPARK
        242, // 210: FURY_CUTTER
        229, // 211: STEEL_WING
        255, // 212: MEAN_LOOK
        255, // 213: ATTRACT
        255, // 214: SLEEP_TALK
        255, // 215: HEAL_BELL
        255, // 216: RETURN
        229, // 217: PRESENT
        255, // 218: FRUSTRATION
        255, // 219: SAFEGUARD
        255, // 220: PAIN_SPLIT
        242, // 221: SACRED_FIRE
        255, // 222: MAGNITUDE
        127, // 223: DYNAMICPUNCH
        216, // 224: MEGAHORN
        255, // 225: DRAGONBREATH
        255, // 226: BATON_PASS
        255, // 227: ENCORE
        255, // 228: PURSUIT
        255, // 229: RAPID_SPIN
        255, // 230: SWEET_SCENT
        191, // 231: IRON_TAIL
        242, // 232: METAL_CLAW
        255, // 233: VITAL_THROW
        255, // 234: MORNING_SUN
        255, // 235: SYNTHESIS
        255, // 236: MOONLIGHT
        255, // 237: HIDDEN_POWER
        204, // 238: CROSS_CHOP
        255, // 239: TWISTER
        229, // 240: RAIN_DANCE
        229, // 241: SUNNY_DAY
        255, // 242: CRUNCH
        255, // 243: MIRROR_COAT
        255, // 244: PSYCH_UP
        255, // 245: EXTREMESPEED
        255, // 246: ANCIENTPOWER
        255, // 247: SHADOW_BALL
        229, // 248: FUTURE_SIGHT
        255, // 249: ROCK_SMASH
        178, // 250: WHIRLPOOL
        255, // 251: BEAT_UP
    };
    return move <= 251 ? values[move] : 0;
}

// Original percent macro uses floor(percent*255/100), including nominal100%.
static inline u8 CrystalOriginalSecondaryChance(u16 move)
{
    static const u8 values[252] = {
        0, // NONE
        0, // 1: POUND
        0, // 2: KARATE_CHOP
        0, // 3: DOUBLESLAP
        0, // 4: COMET_PUNCH
        0, // 5: MEGA_PUNCH
        0, // 6: PAY_DAY
        25, // 7: FIRE_PUNCH
        25, // 8: ICE_PUNCH
        25, // 9: THUNDERPUNCH
        0, // 10: SCRATCH
        0, // 11: VICEGRIP
        0, // 12: GUILLOTINE
        0, // 13: RAZOR_WIND
        0, // 14: SWORDS_DANCE
        0, // 15: CUT
        0, // 16: GUST
        0, // 17: WING_ATTACK
        0, // 18: WHIRLWIND
        0, // 19: FLY
        0, // 20: BIND
        0, // 21: SLAM
        0, // 22: VINE_WHIP
        76, // 23: STOMP
        0, // 24: DOUBLE_KICK
        0, // 25: MEGA_KICK
        0, // 26: JUMP_KICK
        76, // 27: ROLLING_KICK
        0, // 28: SAND_ATTACK
        76, // 29: HEADBUTT
        0, // 30: HORN_ATTACK
        0, // 31: FURY_ATTACK
        0, // 32: HORN_DRILL
        0, // 33: TACKLE
        76, // 34: BODY_SLAM
        0, // 35: WRAP
        0, // 36: TAKE_DOWN
        0, // 37: THRASH
        0, // 38: DOUBLE_EDGE
        0, // 39: TAIL_WHIP
        76, // 40: POISON_STING
        51, // 41: TWINEEDLE
        0, // 42: PIN_MISSILE
        0, // 43: LEER
        76, // 44: BITE
        0, // 45: GROWL
        0, // 46: ROAR
        0, // 47: SING
        0, // 48: SUPERSONIC
        0, // 49: SONICBOOM
        0, // 50: DISABLE
        25, // 51: ACID
        25, // 52: EMBER
        25, // 53: FLAMETHROWER
        0, // 54: MIST
        0, // 55: WATER_GUN
        0, // 56: HYDRO_PUMP
        0, // 57: SURF
        25, // 58: ICE_BEAM
        25, // 59: BLIZZARD
        25, // 60: PSYBEAM
        25, // 61: BUBBLEBEAM
        25, // 62: AURORA_BEAM
        0, // 63: HYPER_BEAM
        0, // 64: PECK
        0, // 65: DRILL_PECK
        0, // 66: SUBMISSION
        76, // 67: LOW_KICK
        0, // 68: COUNTER
        0, // 69: SEISMIC_TOSS
        0, // 70: STRENGTH
        0, // 71: ABSORB
        0, // 72: MEGA_DRAIN
        0, // 73: LEECH_SEED
        0, // 74: GROWTH
        0, // 75: RAZOR_LEAF
        0, // 76: SOLARBEAM
        0, // 77: POISONPOWDER
        0, // 78: STUN_SPORE
        0, // 79: SLEEP_POWDER
        0, // 80: PETAL_DANCE
        0, // 81: STRING_SHOT
        0, // 82: DRAGON_RAGE
        0, // 83: FIRE_SPIN
        25, // 84: THUNDERSHOCK
        25, // 85: THUNDERBOLT
        0, // 86: THUNDER_WAVE
        76, // 87: THUNDER
        0, // 88: ROCK_THROW
        0, // 89: EARTHQUAKE
        0, // 90: FISSURE
        0, // 91: DIG
        0, // 92: TOXIC
        25, // 93: CONFUSION
        25, // 94: PSYCHIC_M
        0, // 95: HYPNOSIS
        0, // 96: MEDITATE
        0, // 97: AGILITY
        0, // 98: QUICK_ATTACK
        0, // 99: RAGE
        0, // 100: TELEPORT
        0, // 101: NIGHT_SHADE
        0, // 102: MIMIC
        0, // 103: SCREECH
        0, // 104: DOUBLE_TEAM
        0, // 105: RECOVER
        0, // 106: HARDEN
        0, // 107: MINIMIZE
        0, // 108: SMOKESCREEN
        0, // 109: CONFUSE_RAY
        0, // 110: WITHDRAW
        0, // 111: DEFENSE_CURL
        0, // 112: BARRIER
        0, // 113: LIGHT_SCREEN
        0, // 114: HAZE
        0, // 115: REFLECT
        0, // 116: FOCUS_ENERGY
        0, // 117: BIDE
        0, // 118: METRONOME
        0, // 119: MIRROR_MOVE
        0, // 120: SELFDESTRUCT
        0, // 121: EGG_BOMB
        76, // 122: LICK
        102, // 123: SMOG
        76, // 124: SLUDGE
        25, // 125: BONE_CLUB
        25, // 126: FIRE_BLAST
        0, // 127: WATERFALL
        0, // 128: CLAMP
        0, // 129: SWIFT
        0, // 130: SKULL_BASH
        0, // 131: SPIKE_CANNON
        25, // 132: CONSTRICT
        0, // 133: AMNESIA
        0, // 134: KINESIS
        0, // 135: SOFTBOILED
        0, // 136: HI_JUMP_KICK
        0, // 137: GLARE
        0, // 138: DREAM_EATER
        0, // 139: POISON_GAS
        0, // 140: BARRAGE
        0, // 141: LEECH_LIFE
        0, // 142: LOVELY_KISS
        0, // 143: SKY_ATTACK
        0, // 144: TRANSFORM
        25, // 145: BUBBLE
        51, // 146: DIZZY_PUNCH
        0, // 147: SPORE
        0, // 148: FLASH
        0, // 149: PSYWAVE
        0, // 150: SPLASH
        0, // 151: ACID_ARMOR
        0, // 152: CRABHAMMER
        0, // 153: EXPLOSION
        0, // 154: FURY_SWIPES
        0, // 155: BONEMERANG
        0, // 156: REST
        76, // 157: ROCK_SLIDE
        25, // 158: HYPER_FANG
        0, // 159: SHARPEN
        0, // 160: CONVERSION
        51, // 161: TRI_ATTACK
        0, // 162: SUPER_FANG
        0, // 163: SLASH
        0, // 164: SUBSTITUTE
        0, // 165: STRUGGLE
        0, // 166: SKETCH
        0, // 167: TRIPLE_KICK
        255, // 168: THIEF
        0, // 169: SPIDER_WEB
        0, // 170: MIND_READER
        0, // 171: NIGHTMARE
        25, // 172: FLAME_WHEEL
        76, // 173: SNORE
        0, // 174: CURSE
        0, // 175: FLAIL
        0, // 176: CONVERSION2
        0, // 177: AEROBLAST
        0, // 178: COTTON_SPORE
        0, // 179: REVERSAL
        0, // 180: SPITE
        25, // 181: POWDER_SNOW
        0, // 182: PROTECT
        0, // 183: MACH_PUNCH
        0, // 184: SCARY_FACE
        0, // 185: FAINT_ATTACK
        0, // 186: SWEET_KISS
        0, // 187: BELLY_DRUM
        76, // 188: SLUDGE_BOMB
        255, // 189: MUD_SLAP
        127, // 190: OCTAZOOKA
        0, // 191: SPIKES
        255, // 192: ZAP_CANNON
        0, // 193: FORESIGHT
        0, // 194: DESTINY_BOND
        0, // 195: PERISH_SONG
        255, // 196: ICY_WIND
        0, // 197: DETECT
        0, // 198: BONE_RUSH
        0, // 199: LOCK_ON
        0, // 200: OUTRAGE
        0, // 201: SANDSTORM
        0, // 202: GIGA_DRAIN
        0, // 203: ENDURE
        0, // 204: CHARM
        0, // 205: ROLLOUT
        0, // 206: FALSE_SWIPE
        255, // 207: SWAGGER
        0, // 208: MILK_DRINK
        76, // 209: SPARK
        0, // 210: FURY_CUTTER
        25, // 211: STEEL_WING
        0, // 212: MEAN_LOOK
        0, // 213: ATTRACT
        0, // 214: SLEEP_TALK
        0, // 215: HEAL_BELL
        0, // 216: RETURN
        0, // 217: PRESENT
        0, // 218: FRUSTRATION
        0, // 219: SAFEGUARD
        0, // 220: PAIN_SPLIT
        127, // 221: SACRED_FIRE
        0, // 222: MAGNITUDE
        255, // 223: DYNAMICPUNCH
        0, // 224: MEGAHORN
        76, // 225: DRAGONBREATH
        0, // 226: BATON_PASS
        0, // 227: ENCORE
        0, // 228: PURSUIT
        0, // 229: RAPID_SPIN
        0, // 230: SWEET_SCENT
        76, // 231: IRON_TAIL
        25, // 232: METAL_CLAW
        0, // 233: VITAL_THROW
        0, // 234: MORNING_SUN
        0, // 235: SYNTHESIS
        0, // 236: MOONLIGHT
        0, // 237: HIDDEN_POWER
        0, // 238: CROSS_CHOP
        51, // 239: TWISTER
        0, // 240: RAIN_DANCE
        0, // 241: SUNNY_DAY
        51, // 242: CRUNCH
        0, // 243: MIRROR_COAT
        0, // 244: PSYCH_UP
        0, // 245: EXTREMESPEED
        25, // 246: ANCIENTPOWER
        51, // 247: SHADOW_BALL
        0, // 248: FUTURE_SIGHT
        127, // 249: ROCK_SMASH
        0, // 250: WHIRLPOOL
        0, // 251: BEAT_UP
    };
    return move <= 251 ? values[move] : 0;
}

static inline u8 CrystalAccuracyThresholdFromByte(u8 originalAccuracy, u8 accuracyStage,
                                                u8 evasionStage, bool8 foresight, bool8 brightPowder)
{
    static const u8 numerator[] = {33, 36, 43, 50, 60, 75, 1, 133, 166, 2, 233, 133, 3};
    static const u8 denominator[] = {100, 100, 100, 100, 100, 100, 1, 100, 100, 1, 100, 50, 1};
    u32 accuracy = originalAccuracy;

    /* Identified bypasses all stat math only if evasion >= accuracy. */
    if (!(foresight && evasionStage >= accuracyStage))
    {
        accuracy = accuracy * numerator[accuracyStage] / denominator[accuracyStage];
        if (accuracy == 0)
            accuracy = 1;
        evasionStage = 12 - evasionStage;
        accuracy = accuracy * numerator[evasionStage] / denominator[evasionStage];
        if (accuracy == 0)
            accuracy = 1;
        if (accuracy > 255)
            accuracy = 255;
    }
    /* Crystal's held-item parameter is twenty byte points, not20percent. */
    if (brightPowder)
        accuracy = accuracy >= 20 ? accuracy - 20 : 0;
    return accuracy;
}

static inline u8 CrystalOpeningAccuracyThreshold(u8 nominalAccuracy, u8 accuracyStage,
                                                u8 evasionStage, bool8 foresight, bool8 brightPowder)
{
    return CrystalAccuracyThresholdFromByte((u32)nominalAccuracy * 255 / 100,
                                            accuracyStage, evasionStage, foresight, brightPowder);
}

// Original Fury Cutter doubles completed STAB/type damage, not move power.
// The original byte counter can advance past five; damage growth stops at16x.
static inline u16 CrystalFuryCutterDamage(u16 damage, u8 hitCount)
{
    u8 doublings;

    if (hitCount == 0) // Original INC can wrap; DEC B then runs until overflow.
        return damage == 0 ? 0 : 65535;
    doublings = (hitCount > 5 ? 5 : hitCount) - 1;
    while (doublings--)
    {
        if (damage > 32767)
            return 65535;
        damage *= 2;
    }
    return damage;
}

static inline u16 CrystalRageDamage(u16 damage, u8 rageCount)
{
    u32 result = (u32)damage * ((u16)rageCount + 1);
    return result > 65535 ? 65535 : result;
}

#endif
