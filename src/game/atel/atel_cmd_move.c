/* tu_047 0x127970-0x128a58: low; unk_127970 (config/tu_map.tsv) */
/* Native functions of the Atel event script, reached through native table 0, that move and turn a worker: they set
 * speed, step and duration of a move or turn and the target angles of a turn, start it and wait for its end, or set
 * the rotation at once. A few others jump to another map, return the current or last map jump, and compute the yaw or
 * pitch from a worker to a point. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

struct ActorMovement *AtelGetCurMoveBlock(Actor *a);

void Native_001c_MoveSetFrames(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorMovement *s = &a->movements[a->slotIdx];
    float x = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);

    s->durationOrStep = x;
    s->progress = y;
}

float Native_001d_TurnSetFrames(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    ActorRotation *info = AtelGetSlotBind(a, a->slotIdx)->rotation;
    float scale = AtelPopStackFloat(a, ctx);
    float offset = AtelPopStackFloat(a, ctx);

    if (scale > 0.0f) {
        info->durationOrStep = scale;
    } else {
        info->durationOrStep = 1.0f;
    }
    info->progress = offset;
    return offset;
}

float Native_001e_FloatDropTop(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPopStackFloat(a, ctx);
    return AtelPopStackFloat(a, ctx);
}

int Native_000d_GetLastEventJumpId(void) {
    return AtelGetLastEventJumpId();
}

int Native_000e_GetLastEventJumpIndex(void) {
    return AtelGetLastEventJumpIndex();
}

int Native_000f_GetNowEventJumpId(void) {
    return AtelGetNowEventJumpId();
}

int Native_0010_GetNowEventJumpIndex(void) {
    return AtelGetNowEventJumpIndex();
}

float Native_00b1_MoveSetArcStartSpeedY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorMovement *s = &a->movements[a->slotIdx];

    return s->startSpeedY = AtelPopStackFloat(a, ctx);
}

int Native_0018_MoveStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int p3 = AtelPopStackInteger(a, ctx);
    int p2 = AtelPopStackInteger(a, ctx);
    int p1 = AtelPopStackInteger(a, ctx);
    ActorMovement *w = AtelGetCurMoveBlock(a);

    AtelSetMoveHokanMode(a, 0);
    switch (p2 & ~ATEL_MOVE_OPTIONS) {
    case ATEL_MOVE_LINEAR: {
        ActorState *st = AtelGetPosWorkAdrs(a);
        w->start.x = st->x;
        w->start.y = st->y;
        w->start.z = st->z;
        w->startSpeedY = 0.0f;
        w->progress = 0.0f;
        break;
    }
    case ATEL_MOVE_SPLINE:
    case ATEL_MOVE_SPLINE_ALT:
        w->progress = 0.0f;
        break;
    case ATEL_MOVE_ARC: {
        float dy, h, t;
        AtelGetPosWorkAdrs(a);
        dy = w->target.y - w->start.y;
        if (dy > 0.0f) {
            h = -w->startSpeedY;
        } else {
            h = w->startSpeedY;
        }
        t = (dy - h) * 2.0f;
        if (t < 0.0f) {
            t = -t;
            h = dy - t * 0.5f;
        }
        w->acceleration = t;
        w->startSpeedY = h;
        w->progress = 0.0f;
        break;
    }
    default:
        if (w->durationOrStep != 0.0f) {
            w->durationOrStep = 1.0f / w->durationOrStep;
        }
        break;
    }
    if (w->arrivalRadius == 0.0f) {
        p2 |= ATEL_MOVE_SNAP_POSITION;
    }
    Atel_StartMoveBlock(a, p1, p2, p3);
    return 0;
}

int Native_0019_TurnStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int p3 = AtelPopStackInteger(a, ctx);
    int p2 = AtelPopStackInteger(a, ctx);
    int p1 = AtelPopStackInteger(a, ctx);
    ActorRotation *info = AtelGetSlotBind(a, a->slotIdx)->rotation;

    AtelSetMoveHokanMode(a, 0);
    switch (p2 & ~ATEL_ROT_OPTIONS) {
    case 2: {
        int v = (int)info->delta.yaw;
        if ((p2 & ATEL_ROT_POSITIVE) && (float)v > 0.0f) {
            v = (int)((float)v - 6.2831854820251465f);
        }
        if ((p2 & ATEL_ROT_NEGATIVE) && (float)v < 0.0f) {
            v = (int)((float)v + 6.2831854820251465f);
        }
        info->progress = 0.0f;
        info->durationOrStep = __builtin_fabsf((info->speed * 0.8333333134651184f) / (float)v);
        break;
    }
    case 3:
    case 4:
        break;
    default:
        if (info->durationOrStep != 0.0f) {
            info->durationOrStep = 1.0f / info->durationOrStep;
        }
        break;
    }
    AtelStartTurnBlock(a, p1, p2, p3);
    return 0;
}

int Native_001a_MoveWait(Actor *a) {
    return (a->movements[a->slotIdx].flags & ATEL_MOVE_MODE) ? 0 : ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}

int Native_001b_TurnWait(Actor *a) {
    return (AtelGetSlotBind(a, a->slotIdx)->rotation->flags & ATEL_ROT_MODE) ? 0 : ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}

float Native_0016_MoveSetSpeed(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    AtelSetCurMoveSpeed(a, v);
    return v;
}

float Native_006c_MoveSetSpeedAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    AtelSetMoveSpeedAll(a, v);
    return v;
}

float Native_002d_SetArriveRadiusAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    AtelSetMoveArrivalRadiusAll(a, v);
    return v;
}

int Native_0011_MapChange(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    AtelSetEventJump2(y, x, 1);
    return 0;
}

int Native_00ab_MapChange(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    AtelSetEventJump2(y, x, 1);
    return 0;
}

int Native_010b_MapJump(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    AtelSetEventJump2(y, x, 0);
    return 0;
}

int Native_010c_MapChangeDefault(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    AtelSetEventJump2(y, x, 0);
    return 0;
}

float Native_001f_GetYawToMoveTarget(Actor *a) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorMovement *s = &a->movements[a->slotIdx];

    return Math_Atan2XZ(st->x, st->z, s->target.x, s->target.z);
}

float Native_00f4_AngleToPoint(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    float x = AtelPopStackFloat(a, ctx);
    float z;

    AtelPopStackFloat(a, ctx); /* skipped operand */
    z = AtelPopStackFloat(a, ctx);
    return Math_Atan2XZ(st->x, st->z, z, x);
}

float Native_0020_GetPitchToMoveTarget(Actor *a) {
    float outA, outB;
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorMovement *s = &a->movements[a->slotIdx];

    Math_YawPitchTo(&outA, &outB, st->x, st->y, st->z, s->target.x, s->target.y, s->target.z);
    return outB;
}

float Native_00f5_PitchToPoint(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float outA, outB;
    ActorState *st = AtelGetPosWorkAdrs(a);
    float p = AtelPopStackFloat(a, ctx);
    float q = AtelPopStackFloat(a, ctx);
    float r = AtelPopStackFloat(a, ctx);

    Math_YawPitchTo(&outA, &outB, st->x, st->y, st->z, r, q, p);
    return outB;
}

float Native_0023_SetMoveYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return st->moveYaw = AtelPopStackFloat(a, ctx);
}

float Native_0024_SetMovePitch(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return st->movePitch = AtelPopStackFloat(a, ctx);
}

void Native_0021_MoveSetYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorMovement *s = &a->movements[a->slotIdx];

    s->yaw = Math_WrapAngle(AtelPopStackFloat(a, ctx));
}

void Native_0022_TurnSetAngle(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorMovement *s = &a->movements[a->slotIdx];

    s->turnAngle = Math_WrapAngle(AtelPopStackFloat(a, ctx));
}

float Native_0028_TurnSetYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    float v = Math_WrapAngle(AtelPopStackFloat(a, ctx));
    ActorRotation *s = &a->rotations[a->slotIdx];

    s->target.yaw = v;
    s->delta.yaw = Math_WrapAngle(st->pose.rotation.yaw - v);
    return v;
}

float Native_0029_TurnSetPitch(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    float v = Math_WrapAngle(AtelPopStackFloat(a, ctx));
    ActorRotation *s = &a->rotations[a->slotIdx];

    s->target.pitch = v;
    s->delta.pitch = Math_WrapAngle(st->pose.rotation.pitch - v);
    return v;
}

float Native_002a_TurnSetPitch(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    float v = Math_WrapAngle(AtelPopStackFloat(a, ctx));
    ActorRotation *s = &a->rotations[a->slotIdx];

    s->target.roll = v;
    s->delta.roll = Math_WrapAngle(st->pose.rotation.roll - v);
    return v;
}

float Native_0025_PosSetYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return st->pose.rotation.yaw = Math_WrapAngle(AtelPopStackFloat(a, ctx));
}

float Native_0026_SetRotPitch(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return st->pose.rotation.pitch = Math_WrapAngle(AtelPopStackFloat(a, ctx));
}

float Native_0027_SetRotRoll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return st->pose.rotation.roll = Math_WrapAngle(AtelPopStackFloat(a, ctx));
}

float Native_002b_MoveSetYawStep(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    return AtelSetMoveYawStep(a, a->slotIdx, v);
}

float Native_002c_MoveSetPitchStep(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    return AtelSetMovePitchStep(a, a->slotIdx, v);
}

float Native_002e_TurnSetSpeed(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    return AtelSetTurnSpeed(a, a->slotIdx, v);
}

float Native_00e3_TurnSetAlternateSpeed(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    return AtelSetTurnAlternateSpeed(a, a->slotIdx, v);
}

float Native_002f_TurnSetPitchStep(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    return AtelSetTurnPitchStep(a, a->slotIdx, v);
}

float Native_0030_TurnSetRollStep(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    return AtelSetTurnRollStep(a, a->slotIdx, v);
}

float Native_006d_MoveSetYawStepAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    AtelSetMoveYawStepAll(a, v);
    return v;
}

float Native_006e_MoveSetPitchStepAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    AtelSetMovePitchStepAll(a, v);
    return v;
}

float Native_006f_TurnSetSpeedAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    AtelSetTurnSpeedAll(a, v);
    return v;
}

float Native_00e4_TurnSetAlternateSpeedAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    AtelSetTurnAlternateSpeedAll(a, v);
    return v;
}

float Native_0070_TurnSetPitchStepAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    AtelSetTurnPitchStepAll(a, v);
    return v;
}

float Native_0071_TurnSetRollStepAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    AtelSetTurnRollStepAll(a, v);
    return v;
}
