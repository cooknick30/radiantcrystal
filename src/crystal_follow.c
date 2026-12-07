// A follow command for ported Crystal scripts (`follow LEADER, FOLLOWER`):
// while active, each time the leader finishes a step onto a new tile the
// follower steps onto the tile the leader just left.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "task.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "overworld.h"
#include "battle.h"
#include "constants/battle.h"
#include "constants/map_scripts.h"
#include "script.h"
#include "constants/event_objects.h"

u8 GetDirectionToFace(s16 x1, s16 y1, s16 x2, s16 y2);

static void Task_CrystalFollow(u8 taskId);

#define tLeader   data[0]
#define tFollower data[1]
#define tLastX    data[2]
#define tLastY    data[3]
#define tCount    data[4]
#define TRAIL     5
#define TRAIL_LEN 5

static u8 ObjectIdFor(u16 localId)
{
    return GetObjectEventIdByLocalIdAndMap(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
}

// VAR_0x8004: leader local id, VAR_0x8005: follower local id (OBJ_EVENT_ID_PLAYER for the player).
void Crystal_StartFollow(void)
{
    u8 taskId;
    u8 leader = ObjectIdFor(gSpecialVar_0x8004);
    u8 follower = ObjectIdFor(gSpecialVar_0x8005);

    if (leader >= OBJECT_EVENTS_COUNT || follower >= OBJECT_EVENTS_COUNT)
        return;
    taskId = FindTaskIdByFunc(Task_CrystalFollow);
    if (taskId == 0xFF)
        taskId = CreateTask(Task_CrystalFollow, 80);
    gTasks[taskId].tLeader = leader;
    gTasks[taskId].tFollower = follower;
    gTasks[taskId].tLastX = gObjectEvents[leader].currentCoords.x;
    gTasks[taskId].tLastY = gObjectEvents[leader].currentCoords.y;
    gTasks[taskId].tCount = 0;
}

// While someone follows the player, the following Pokémon stays in its ball.
bool8 Crystal_IsFollowActive(void)
{
    return FindTaskIdByFunc(Task_CrystalFollow) != 0xFF;
}

void Crystal_StopFollow(void)
{
    u8 taskId = FindTaskIdByFunc(Task_CrystalFollow);
    if (taskId != 0xFF)
        DestroyTask(taskId);
}

static void Task_CrystalFollow(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct ObjectEvent *leader = &gObjectEvents[tLeader];
    struct ObjectEvent *follower = &gObjectEvents[tFollower];
    s16 fx, fy, tx, ty;
    u8 i;

    if (!leader->active || !follower->active)
    {
        DestroyTask(taskId);
        return;
    }
    // Record each tile the leader leaves (a short trail, so a faster leader is not lost).
    if ((leader->currentCoords.x != tLastX || leader->currentCoords.y != tLastY) && tCount < TRAIL_LEN)
    {
        data[TRAIL + tCount * 2] = tLastX;
        data[TRAIL + tCount * 2 + 1] = tLastY;
        tCount++;
        tLastX = leader->currentCoords.x;
        tLastY = leader->currentCoords.y;
    }
    if (tCount == 0)
        return;
    if (ObjectEventIsHeldMovementActive(follower) && !ObjectEventClearHeldMovementIfFinished(follower))
        return;

    tx = data[TRAIL];
    ty = data[TRAIL + 1];
    for (i = 1; i < tCount; i++)
    {
        data[TRAIL + (i - 1) * 2] = data[TRAIL + i * 2];
        data[TRAIL + (i - 1) * 2 + 1] = data[TRAIL + i * 2 + 1];
    }
    tCount--;
    fx = follower->currentCoords.x;
    fy = follower->currentCoords.y;
    // Only adjacent steps; anything else means the scene moved someone by hand.
    if ((fx == tx && (fy - ty == 1 || ty - fy == 1)) || (fy == ty && (fx - tx == 1 || tx - fx == 1)))
    {
        u8 dir = GetDirectionToFace(fx, fy, tx, ty);
        ObjectEventSetHeldMovement(follower, tCount > 0 ? GetWalkFastMovementAction(dir) : GetWalkNormalMovementAction(dir));
    }
}

// Crystal's `warpcheck`: take the warp event under the player, if there is one.
// VAR_RESULT is TRUE when a warp was started (the script should waitstate).
void Crystal_WarpCheck(void)
{
    s16 x, y;
    u8 i;
    const struct MapEvents *events = gMapHeader.events;

    gSpecialVar_Result = FALSE;
    PlayerGetDestCoords(&x, &y);
    x -= 7;
    y -= 7;
    for (i = 0; i < events->warpCount; i++)
    {
        const struct WarpEvent *w = &events->warps[i];
        if (w->x == x && w->y == y)
        {
            SetWarpDestination(w->mapGroup, w->mapNum, w->warpId, -1, -1);
            DoWarp();
            ResetInitialPlayerAvatarState();
            gSpecialVar_Result = TRUE;
            return;
        }
    }
}

// Crystal's startbattle leaves WIN (0), LOSE (1) or DRAW (2) in the script result;
// map Emerald's battle outcome onto those for converted `ifequal LOSE` checks.
void Crystal_GetBattleResult(void)
{
    switch (gBattleOutcome)
    {
    case B_OUTCOME_LOST:
        gSpecialVar_Result = 1;
        break;
    case B_OUTCOME_DREW:
        gSpecialVar_Result = 2;
        break;
    default:
        gSpecialVar_Result = 0;
        break;
    }
}

// Crystal's stonetable: when a pushed boulder stops on one of the listed warps,
// run that entry's script (Ice Path / Blackthorn Gym boulders falling through holes).
// Table entries: u8 warpId, u8 localId, u8 pad[2], u32 script; ends with 0xFF.
void Crystal_CheckStoneTable(struct ObjectEvent *boulder)
{
    const u8 *t = MapHeaderGetScriptTable(MAP_SCRIPT_CRYSTAL_STONETABLE);
    const struct MapEvents *events = gMapHeader.events;
    s16 x = boulder->currentCoords.x - 7;
    s16 y = boulder->currentCoords.y - 7;

    if (t == NULL)
        return;
    for (; t[0] != 0xFF; t += 8)
    {
        const struct WarpEvent *w;
        if (t[0] >= events->warpCount || t[1] != boulder->localId)
            continue;
        w = &events->warps[t[0]];
        if (w->x == x && w->y == y)
        {
            ScriptContext1_SetupScript((const u8 *)(t[4] | (t[5] << 8) | (t[6] << 16) | (t[7] << 24)));
            return;
        }
    }
}
