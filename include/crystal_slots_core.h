#ifndef GUARD_CRYSTAL_SLOTS_CORE_H
#define GUARD_CRYSTAL_SLOTS_CORE_H
#include "gba/types.h"

// Transient minigame state only. No SaveBlock/Pokemon storage fields.
enum CrystalSlotsUi {
    CS_UI_NONE, CS_UI_BET, CS_UI_START, CS_UI_INSUFFICIENT,
    CS_UI_PAYOUT, CS_UI_PLAY_AGAIN, CS_UI_RAN_OUT
};
enum CrystalSlotsSound {
    CS_SOUND_NONE, CS_SOUND_PAY, CS_SOUND_START, CS_SOUND_STOP,
    CS_SOUND_THROW, CS_SOUND_GOLEM, CS_SOUND_EGG, CS_SOUND_ADVANCE,
    CS_SOUND_SEVENS, CS_SOUND_BALLS, CS_SOUND_OTHER, CS_SOUND_COIN,
    CS_SOUND_CHANSEY_STEP
};
enum CrystalSlotsEvent {
    CS_EVENT_COINS = 1, CS_EVENT_SOUND = 2, CS_EVENT_FLASH = 4,
    CS_EVENT_TEXT = 8, CS_EVENT_QUIT = 16
};
struct CrystalSlotReel {
    u8 action, position, distance, rate;
    u8 manipCounter, manipDelay, dropCounter, stopDelay;
};
struct CrystalSlotActor {
    u8 active, state, x, xOffset, phase, shake, count, pose;
};
struct CrystalSlotsState {
    struct CrystalSlotReel reels[3];
    u8 stopped[3][3], current[3];
    u8 main, phase, bias, lucky, keepSevenChance, bet;
    u8 firstTwoMatch, firstTwoSevens, matched, buildingMatch;
    u8 delay, joySum, ui, sound, events;
    u8 waitFrames, resumeKind, resumeReel;
    u16 coins, payout;
    u32 frames, rngDraws;
    struct CrystalSlotActor golem, chansey, egg;
    s8 cameraOffset;
};
struct CrystalSlotsInput {
    u16 pressed;
    // Bet=1..3/cancel0; Yes=0/No=1;255 means no completed selection.
    u8 menu;
    bool8 textDone, audioDone;
};
typedef u8 (*CrystalSlotsRandom)(void *);
void CrystalSlotsCoreInit(struct CrystalSlotsState *, u16 coins, bool8 lucky, CrystalSlotsRandom, void *);
void CrystalSlotsCoreStep(struct CrystalSlotsState *, const struct CrystalSlotsInput *, CrystalSlotsRandom, void *);
void CrystalSlotsCurrentWindow(const struct CrystalSlotsState *, u8 reel, u8 output[3]);

#endif
