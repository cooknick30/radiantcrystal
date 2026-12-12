#include "crystal_slots_core.h"
#include "crystal_slots_rules.h"

#define A_KEY 1
#define B_KEY 2
#define NONE 255

enum {RESUME_NONE, RESUME_GOLEM, RESUME_CHANSEY, RESUME_UNUSED, RESUME_SLOW, RESUME_QUIT, RESUME_AUDIO};

static u8 Draw(struct CrystalSlotsState *s, CrystalSlotsRandom random, void *context)
{
    s->rngDraws++;
    return random(context);
}

static void Sound(struct CrystalSlotsState *s, u8 sound)
{
    s->sound = sound;
    s->events |= CS_EVENT_SOUND;
}

static void Text(struct CrystalSlotsState *s, u8 ui)
{
    s->ui = ui;
    s->events |= CS_EVENT_TEXT;
}

void CrystalSlotsCurrentWindow(const struct CrystalSlotsState *s, u8 reel, u8 output[3])
{
    u8 i, position = s->reels[reel].position;
    // Literal Slots_GetCurrentReelState, including temporary Golem index15.
    position = ((position == 0 ? 15 : position) - 1) & 15;
    for (i = 0; i < 3; i++)
        output[i] = CrystalSlotSymbol(reel, position, i);
}

static bool8 MatchFirstTwo(struct CrystalSlotsState *s, u8 reel)
{
    static const u8 left[] = {0, 2, 0, 2, 1};
    static const u8 right[] = {1, 1, 0, 2, 1};
    u8 i, start = (s->bet & 3) == 3 ? 0 : (s->bet & 3) == 2 ? 2 : 4;
    s->firstTwoMatch = s->firstTwoSevens = 0;
    CrystalSlotsCurrentWindow(s, reel, s->current);
    if (!(s->bet & 3))
        return 0;
    for (i = start; i < 5; i++)
    {
        if (s->stopped[0][left[i]] == s->current[right[i]])
        {
            s->buildingMatch = s->current[right[i]];
            if (s->buildingMatch == 0)
                s->firstTwoSevens = 1;
            s->firstTwoMatch = 1;
        }
    }
    return s->firstTwoMatch;
}

static bool8 MatchAll(struct CrystalSlotsState *s, u8 reel)
{
    u8 windows[3][3], i;
    CrystalSlotsCurrentWindow(s, reel, s->current);
    for (i = 0; i < 3; i++)
    {
        windows[0][i] = s->stopped[0][i];
        windows[1][i] = s->stopped[1][i];
        windows[2][i] = s->current[i];
    }
    s->matched = CrystalSlotMatch((const u8 (*)[3])windows, s->bet);
    return s->matched != NONE;
}

static void StopIgnore(struct CrystalSlotReel *r)
{
    if (r->stopDelay)
        r->stopDelay--;
    else
        r->action = 0;
}

static void Stop(struct CrystalSlotReel *r)
{
    r->rate = 0;
    r->action = 1;
    r->stopDelay = 3;
    StopIgnore(r); // Original fallthrough decrements3 immediately.
}

// Crystal's Golem lines up 777 only when the machine is already set on
// sevens, and otherwise throws until nothing lines up. Radiant Crystal (Nick,
// 2026-12-12): when the machine is not set on sevens, Golem still lines them
// up on one visit in two (help). Crystal's unused action 13 passes help = 0.
static u8 GolemCount(struct CrystalSlotsState *s, u8 reel, bool8 help, CrystalSlotsRandom random, void *context)
{
    struct CrystalSlotReel *r = &s->reels[reel];
    u8 saved = r->position, count = 0, distance;
    if (s->bias == 0 || help)
    {
        do {
            r->position++;
            count++;
        } while (!MatchAll(s, reel) || s->matched != 0);
    }
    else
    {
        do {count = Draw(s, random, context) & 7;} while (count < 4);
        do {
            distance = count++;
            r->position += distance;
        } while (MatchAll(s, reel));
    }
    r->position = saved;
    // Original restores position only; current/matched lookahead remains.
    return count;
}

static void PauseReel(struct CrystalSlotsState *s, u8 reel, u8 continuation)
{
    s->resumeKind = continuation;
    s->resumeReel = reel;
    s->waitFrames = 16; // Literal Slots_WaitSFX, not an invented draw/retry.
}

static bool8 ReelAction(struct CrystalSlotsState *s, u8 reel, CrystalSlotsRandom random, void *context, bool8 audioDone)
{
    struct CrystalSlotReel *r = &s->reels[reel];
    u8 window[3], action = r->action;
    (void)random;
    (void)context; // Golem draws occur after the fixed wait, in ResumeReel.
    switch (action)
    {
    case 0: break;
    case 1: StopIgnore(r); break;
    case 2: r->rate = 16; break;
    case 3: r->rate = 8; break;
    case 4: r->rate = 4; break;
    case 5: r->rate = 2; break;
    case 6: r->rate = 1; break;
    case 7:
        if (s->bias != NONE && r->manipCounter)
        {
            r->manipCounter--;
            CrystalSlotsCurrentWindow(s, reel, window);
            if (window[0] != s->bias && window[1] != s->bias && window[2] != s->bias)
                break;
        }
        Stop(r);
        break;
    case 8:
        if (MatchFirstTwo(s, reel) && s->buildingMatch == s->bias)
            Stop(r);
        else if (s->bias == NONE || r->manipCounter == 0)
            Stop(r);
        else
            r->manipCounter--;
        break;
    case 9:
        if (MatchAll(s, reel))
        {
            if (s->matched == s->bias)
                Stop(r);
            else if (r->manipCounter)
                r->manipCounter--;
            // Original zero-counter wrong match RET Z keeps spinning.
        }
        else if (s->bias == NONE || r->manipCounter == 0)
            Stop(r);
        else
            r->manipCounter--;
        break;
    case 10:
        if (MatchFirstTwo(s, reel) && s->firstTwoSevens)
            Stop(r);
        else
        {
            Sound(s, CS_SOUND_STOP);
            r->action++;
            r->manipDelay = 32;
            r->rate = 0;
        }
        break;
    case 11:
        if (r->manipDelay)
            r->manipDelay--;
        else
        {
            Sound(s, CS_SOUND_THROW);
            r->action++;
            r->rate = 8;
        }
        break;
    case 12:
        if (MatchFirstTwo(s, reel) && s->firstTwoSevens)
            Stop(r);
        break;
    case 13:
    case 16:
    case 18:
    case 21:
        if (MatchAll(s, reel))
            break;
        Sound(s, CS_SOUND_STOP);
        PauseReel(s, reel, action == 13 ? RESUME_UNUSED : action == 16 ? RESUME_SLOW : action == 18 ? RESUME_GOLEM : RESUME_CHANSEY);
        return 0;
    case 14:
        if (!r->manipDelay)
        {
            MatchAll(s, reel);
            Stop(r);
            break;
        }
        r->manipDelay--;
        r->action++;
        r->dropCounter = 32;
        r->rate = 0;
        // Original CheckDropReel falls through WaitDropReel.
    case 15:
        if (r->dropCounter)
            r->dropCounter--;
        else
        {
            r->action--;
            r->rate = 8;
        }
        break;
    case 17:
        if (r->manipDelay)
        {
            r->manipDelay--;
            Sound(s, CS_SOUND_ADVANCE);
        }
        else if (s->bias == 0)
        {
            if (MatchAll(s, reel) && s->matched == 0)
            {
                Stop(r);
                if (!audioDone)
                {
                    s->resumeKind = RESUME_AUDIO;
                    s->resumeReel = reel;
                    return 0;
                }
            }
            else
                Sound(s, CS_SOUND_ADVANCE);
        }
        else if (!MatchAll(s, reel))
        {
            Stop(r);
            if (!audioDone)
            {
                s->resumeKind = RESUME_AUDIO;
                s->resumeReel = reel;
                return 0;
            }
        }
        else
            Sound(s, CS_SOUND_ADVANCE);
        break;
    case 19:
        if (s->delay == 2)
        {
            MatchAll(s, reel);
            Stop(r);
        }
        else if (s->delay == 1)
        {
            r->action++;
            r->rate = 8;
        }
        break;
    case 20:
        s->delay = 0;
        r->action--;
        r->rate = 0;
        break;
    case 22:
        if (!s->delay)
            break;
        r->action++;
        s->delay = 2;
        // Original WaitChansey falls through WaitEgg.
    case 23:
        if (s->delay < 4)
            break;
        r->action++;
        r->rate = 16;
        r->manipDelay = 17;
        // Original WaitEgg falls through DropReel,17->16 immediately.
    case 24:
        if (r->manipDelay)
            r->manipDelay--;
        else if (MatchAll(s, reel) && s->matched == 0)
        {
            s->delay = 5;
            Stop(r);
        }
        else
        {
            r->rate = 0;
            r->action -= 2;
            s->delay = 1;
        }
        break;
    }
    return 1;
}

static void ResumeReel(struct CrystalSlotsState *s, CrystalSlotsRandom random, void *context, bool8 audioDone)
{
    struct CrystalSlotReel *r = &s->reels[s->resumeReel];
    struct CrystalSlotActor empty = {0};
    u8 kind = s->resumeKind;
    s->resumeKind = RESUME_NONE;
    r->action++;
    if (kind == RESUME_GOLEM)
    {
        r->rate = 0;
        s->golem = empty;
        s->golem.active = 1;
        s->golem.x = 104;
        s->golem.count = GolemCount(s, s->resumeReel, s->bias != 0 && (Draw(s, random, context) & 1), random, context);
        s->delay = 0;
        ReelAction(s, s->resumeReel, random, context, audioDone);
    }
    else if (kind == RESUME_CHANSEY)
    {
        r->rate = 0;
        s->chansey = empty;
        s->chansey.active = 1;
        s->delay = 0;
    }
    else if (kind == RESUME_SLOW)
    {
        r->rate = 1;
        r->manipDelay = 16;
        ReelAction(s, s->resumeReel, random, context, audioDone);
    }
    else
    {
        r->manipDelay = GolemCount(s, s->resumeReel, 0, random, context);
        ReelAction(s, s->resumeReel, random, context, audioDone);
    }
}

static void SpinAdvance(struct CrystalSlotReel *r)
{
    if (!r->rate)
        return;
    r->distance += r->rate;
    if (!(r->distance & 15))
    {
        r->position = (r->position + 1) & 15;
        if (r->position == 15)
            r->position = 0;
    }
}

static void BonusSprites(struct CrystalSlotsState *s)
{
    struct CrystalSlotActor *a = &s->golem;
    u8 old;
    if (a->active)
    {
        if (a->state == 0)
        {
            if (!a->count)
            {
                s->delay = 2;
                a->active = 0;
            }
            else
            {
                a->count--;
                a->state++;
                a->phase = 48;
                a->xOffset = 0;
            }
        }
        if (a->active && a->state == 1)
        {
            if (a->phase >= 32)
                a->phase--;
            else
            {
                a->state++;
                a->shake = 2;
                s->delay = 1;
                Sound(s, CS_SOUND_GOLEM);
            }
        }
        else if (a->active && a->state == 2)
        {
            old = a->xOffset;
            a->xOffset += 2;
            if (old >= 72)
            {
                a->state = 0;
                s->cameraOffset = 0;
            }
            else if (!(old & 3))
            {
                a->shake = 0 - a->shake;
                s->cameraOffset = a->shake;
            }
        }
    }
    a = &s->chansey;
    if (a->active)
    {
        if (a->state == 0)
        {
            old = a->x++;
            if (old == 104)
            {
                a->state++;
                s->delay = 1;
            }
            else if (!(old & 15))
                Sound(s, CS_SOUND_CHANSEY_STEP);
        }
        if (a->state == 1)
        {
            if (s->delay == 2)
            {
                a->state++;
                a->phase = 8;
            }
            else if (s->delay == 5)
                a->active = 0;
        }
        if (a->active && a->state == 2)
        {
            if (a->phase)
                a->phase--;
            else
            {
                a->state--;
                s->egg.active = 1;
                s->egg.state = 0;
                s->egg.x = 108;
            }
        }
        // SpriteAnimFunc_SlotsChansey wrapper runs after Slots_AnimateChansey.
        if (s->delay == 2)
        {
            s->delay = 3;
            a->pose = 1;
        }
    }
    a = &s->egg;
    if (a->active)
    {
        old = a->state--;
        if (old & 1)
        {
            if (a->x >= 120)
            {
                a->active = 0;
                s->delay = 4;
                Sound(s, CS_SOUND_EGG);
            }
            else
                a->x++;
        }
    }
}

static u8 StopThirdAction(struct CrystalSlotsState *s, CrystalSlotsRandom random, void *context)
{
    u8 sample;
    if (!s->firstTwoMatch || !s->firstTwoSevens)
        return 9;
    sample = Draw(s, random, context);
    if (s->bias == 0)
    {
        if (sample >= 180) return 9; //71percent-1
        if (sample >= 120) return 16; //47percent+1
        if (sample >= 60) return 18; //24percent-1
        return 21;
    }
    if (sample >= 160) return 9; //63percent
    if (sample >= 80) return 16; //31percent+1
    return 18;
}

static void PayoutFrame(struct CrystalSlotsState *s)
{
    u8 old = s->delay++;
    if (!(old & 1))
        return;
    if (!s->payout)
    {
        s->main++;
        s->phase = 0;
        return;
    }
    s->payout--;
    // Literal separate high/low comparisons in Slots_CheckCoinCaseFull.
    if (!((s->coins >> 8) >= 39 && (s->coins & 255) >= 15))
    {
        s->coins++;
        s->events |= CS_EVENT_COINS;
    }
    if (s->delay & 7)
        Sound(s, CS_SOUND_COIN);
}

static bool8 MainAction(struct CrystalSlotsState *s, const struct CrystalSlotsInput *input, CrystalSlotsRandom random, void *context)
{
    u8 i, old;
    switch (s->main)
    {
    case 0:
        s->main++;
        s->phase = 0;
        s->firstTwoMatch = s->firstTwoSevens = 0;
        s->matched = NONE;
        break;
    case 1:
        if (!s->phase)
        {
            Text(s, CS_UI_BET);
            s->phase = 1;
            return 0;
        }
        if (s->phase == 1)
        {
            if (input->menu == NONE)
                return 0;
            if (input->menu == 0)
            {
                s->main = 18;
                s->phase = 0;
                break;
            }
            if (input->menu > 3)
                return 0;
            s->bet = input->menu;
            if ((s->coins >> 8) == 0 && (s->coins & 255) < s->bet)
            {
                Text(s, CS_UI_INSUFFICIENT);
                s->phase = 4;
                return 0;
            }
            s->coins -= s->bet;
            s->events |= CS_EVENT_COINS;
            Sound(s, CS_SOUND_PAY);
            Text(s, CS_UI_START);
            s->phase = 2;
            return 0;
        }
        if (s->phase == 4)
        {
            if (!(input->pressed & (A_KEY | B_KEY)))
                return 0;
            s->phase = 0;
            return 0;
        }
        if (!input->textDone || !input->audioDone)
            return 0;
        s->phase = 0;
        s->ui = CS_UI_NONE;
        s->main++;
        if (s->bias != 0)
            s->bias = CrystalSlotBias(s->bias, s->lucky, Draw(s, random, context));
        s->delay = 32;
        for (i = 0; i < 3; i++)
        {
            s->reels[i].action = 4;
            s->reels[i].manipCounter = 4;
        }
        Sound(s, CS_SOUND_START);
        break;
    case 2:
        if (s->delay)
            s->delay--;
        else
        {
            s->main++;
            s->joySum = 0;
        }
        break;
    case 3:
        if (!(s->joySum & A_KEY)) break;
        s->main++;
        s->reels[0].action = 7;
    case 4:
        if (s->reels[0].action != 0) break;
        Sound(s, CS_SOUND_STOP);
        CrystalSlotsCurrentWindow(s, 0, s->stopped[0]);
        s->main++;
        s->joySum = 0;
    case 5:
        if (!(s->joySum & A_KEY)) break;
        s->main++;
        s->reels[1].action = 8;
        if (s->bet >= 2 && (s->bias == 0 || s->bias == NONE))
        {
            for (i = 0; i < 3 && s->stopped[0][i] != 0; i++);
            if (i < 3 && Draw(s, random, context) < 80)
                s->reels[1].action = 10;
        }
    case 6:
        if (s->reels[1].action != 0) break;
        Sound(s, CS_SOUND_STOP);
        CrystalSlotsCurrentWindow(s, 1, s->stopped[1]);
        s->main++;
        s->joySum = 0;
    case 7:
        if (!(s->joySum & A_KEY)) break;
        s->main++;
        s->reels[2].action = StopThirdAction(s, random, context);
    case 8:
        if (s->reels[2].action != 0) break;
        Sound(s, CS_SOUND_STOP);
        CrystalSlotsCurrentWindow(s, 2, s->stopped[2]);
        s->main++;
        s->joySum = 0;
        break;
    case 9: case 10: case 11:
        s->main++;
        break;
    case 12:
        if (s->matched == NONE)
        {
            s->main += 2;
            break;
        }
        s->main++;
        s->delay = 16;
    case 13:
        old = s->delay;
        if (old)
        {
            s->delay--;
            if (old >> 1) s->events |= CS_EVENT_FLASH;
        }
        else s->main++;
        break;
    case 14:
        s->firstTwoMatch = s->firstTwoSevens = 0;
        s->payout = CrystalSlotPayout(s->matched);
        s->delay = 0;
        s->phase = 0;
        s->main++;
        break;
    case 15:
        if (!s->phase)
        {
            if (s->matched != NONE)
            {
                Sound(s, s->matched == 0 ? CS_SOUND_SEVENS : s->matched == 4 ? CS_SOUND_BALLS : CS_SOUND_OTHER);
                s->phase = 1;
                return 0;
            }
            s->phase = 2;
        }
        if (s->phase == 1)
        {
            if (!input->audioDone) return 0;
            if (s->matched == 0 && (Draw(s, random, context) & (s->keepSevenChance ? 28 : 20)))
                s->bias = NONE;
            s->phase = 2;
        }
        if (s->phase == 2)
        {
            Text(s, CS_UI_PAYOUT);
            s->phase = 3;
            return 0;
        }
        if (!input->textDone) return 0;
        s->phase = 0;
        s->main++;
    case 16:
        PayoutFrame(s);
        break;
    case 17:
        if (!s->phase)
        {
            if (!(input->pressed & (A_KEY | B_KEY))) return 0;
            Text(s, s->coins ? CS_UI_PLAY_AGAIN : CS_UI_RAN_OUT);
            s->phase = s->coins ? 1 : 3;
            return 0;
        }
        if (s->phase == 3)
        {
            if (!input->textDone) return 0;
            s->waitFrames = 60;
            s->resumeKind = RESUME_QUIT;
            return 0;
        }
        if (input->menu == NONE) return 0;
        s->main = input->menu == 0 ? 0 : 18;
        s->phase = 0;
        s->ui = CS_UI_NONE;
        break;
    case 18:
        s->main |= 128;
        s->events |= CS_EVENT_QUIT;
        break;
    }
    return 1;
}

void CrystalSlotsCoreInit(struct CrystalSlotsState *s, u16 coins, bool8 lucky, CrystalSlotsRandom random, void *context)
{
    struct CrystalSlotsState empty = {0};
    *s = empty;
    s->coins = coins;
    s->lucky = lucky != 0;
    s->bias = NONE;
    s->matched = NONE;
    // Original .OAM starts position14 and immediately updates it to0.
    s->keepSevenChance = (Draw(s, random, context) & 42) == 0;
}

void CrystalSlotsCoreStep(struct CrystalSlotsState *s, const struct CrystalSlotsInput *input, CrystalSlotsRandom random, void *context)
{
    u8 i = 0;
    s->frames++;
    s->events = 0;
    s->sound = CS_SOUND_NONE;
    s->joySum |= input->pressed;
    if (s->main & 128)
        return;
    if (s->resumeKind)
    {
        if (s->waitFrames && --s->waitFrames)
            return;
        if (s->resumeKind == RESUME_QUIT)
        {
            s->resumeKind = RESUME_NONE;
            s->main = 18;
            return;
        }
        i = s->resumeReel;
        if (s->resumeKind == RESUME_AUDIO)
        {
            if (!input->audioDone)
                return;
            s->resumeKind = RESUME_NONE;
        }
        else
            ResumeReel(s, random, context, input->audioDone);
        SpinAdvance(&s->reels[i++]);
    }
    else if (!MainAction(s, input, random, context))
        return;
    for (; i < 3; i++)
    {
        if (!(s->reels[i].distance & 15) && !ReelAction(s, i, random, context, input->audioDone))
            return;
        SpinAdvance(&s->reels[i]);
    }
    BonusSprites(s);
}
