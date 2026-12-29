/* tu_054 0x12c2d0-0x12c788: low; unk_12C2D0 (config/tu_map.tsv) */
/* Atel script functions of table 0, which the script interpreter calls by opcode; most serve the turn of an actor.
 * They tell whether a turn or a move is running, keep the four turn motions of the script, tell the direction of the
 * turn and whether it is a half turn, and shorten the turn motion frames when the angle left is small. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

int Native_00c3_TurnIsActive(Actor *a) {
    return (AtelGetSlotBind(a, a->slotIdx)->rotation->flags & ATEL_ROT_MODE) != 0;
}

int Native_00c4_MoveIsActive(Actor *a) {
    return (a->movements[a->slotIdx].flags & ATEL_MOVE_MODE) != 0;
}

/* The yaw sign selects the second motion in each pair. A half turn
 * selects the second pair. GetTurnKind returns this same array index. */
int Native_00c5_SetTurnMotions(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int halfPositive = AtelPopStackInteger(a, ctx);
    int halfNegative = AtelPopStackInteger(a, ctx);
    int positive = AtelPopStackInteger(a, ctx);
    int negative = AtelPopStackInteger(a, ctx);

    a->scriptValues.args[0] = negative;
    a->scriptValues.args[ATEL_TURN_POSITIVE] = positive;
    a->scriptValues.args[ATEL_TURN_HALF] = halfNegative;
    a->scriptValues.args[ATEL_TURN_HALF | ATEL_TURN_POSITIVE] = halfPositive;
    return 0;
}

float AtelGetHalfTurnAngle(void);

s32 Native_00c6_GetTurnKind(Actor *a) {
    float yaw = a->rotations[a->slotIdx].delta.yaw;
    s32 kind = 0;

    if (yaw > 0.0f) {
        kind = ATEL_TURN_POSITIVE;
    }
    if (yaw < 0.0f) {
        yaw = -yaw;
    }
    if ((AtelGetHalfTurnAngle() * 3.1415927f) / 180.0f <= yaw) {
        kind |= ATEL_TURN_HALF;
    }
    return kind;
}

int Native_00c7_GetTurnMotion(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int kind = AtelPopStackInteger(a, ctx);
    return a->scriptValues.args[kind];
}

float fabsf(float x);

/* Scale the frame budget by the remaining angle. Half turns lose
 * the last 30 degrees of animation, while quarter turns scale linearly. */
int Native_00c8_GetTurnFrames(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *position = AtelGetPosWorkAdrs(a);
    ActorRotation *turn = &a->rotations[a->slotIdx];
    int halfFrames = AtelPopStackInteger(a, ctx);
    int quarterFrames = AtelPopStackInteger(a, ctx);
    int kind = AtelPopStackInteger(a, ctx);
    float angle = Math_WrapAngle(turn->target.yaw - position->pose.rotation.yaw);
    float fraction;
    float scale;

    angle = fabsf(angle);
    if (kind & ATEL_TURN_HALF) {
        fraction = 1.0f - (1.0f - angle / 3.1415927f) * 1.2f;
        if (fraction < 0.0f) {
            scale = 0.0f;
        } else if (fraction > 1.0f) {
            scale = 1.0f;
        } else {
            scale = fraction;
        }
        return (int)(halfFrames * scale);
    } else {
        fraction = 1.0f - (1.0f - angle / 1.5707964f);
        if (fraction < 0.0f) {
            scale = 0.0f;
        } else if (fraction > 1.0f) {
            scale = 1.0f;
        } else {
            scale = fraction;
        }
        return (int)(quarterFrames * scale);
    }
}

int Native_0228_TurnTargetDistance(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *position = AtelGetPosWorkAdrs(a);
    ActorRotation *turn = &a->rotations[a->slotIdx];
    int halfDistance = AtelPopStackInteger(a, ctx);
    int quarterDistance = AtelPopStackInteger(a, ctx);
    int kind = AtelPopStackInteger(a, ctx);
    float fraction = __builtin_fabsf(Math_WrapAngle(turn->target.yaw - position->pose.rotation.yaw));
    float distance;

    if (kind & ATEL_TURN_HALF) {
        fraction /= 3.1415927f;
        if (fraction >= 1.0f) {
            fraction = 1.0f;
        }
        distance = halfDistance * fraction;
    } else {
        fraction /= 1.5707964f;
        if (fraction >= 1.0f) {
            fraction = 1.0f;
        }
        distance = quarterDistance * fraction;
    }
    return (int)distance;
}

float Native_00c9_GetEntranceAtCameraEntry(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int cameraIndex = AtelPopStackInteger(a, ctx);
    return AtelGetCameraInfo(a, cameraIndex)->entrance;
}
