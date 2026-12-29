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

int Native_00c5_SetTurnMotions(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int d = AtelPopStackInteger(a, ctx);
    int c = AtelPopStackInteger(a, ctx);
    int b = AtelPopStackInteger(a, ctx);

    a->scriptValues.args[0] = AtelPopStackInteger(a, ctx);
    a->scriptValues.args[1] = b;
    a->scriptValues.args[2] = c;
    a->scriptValues.args[3] = d;
    return 0;
}

float AtelGetHalfTurnAngle(void);

s32 Native_00c6_GetTurnKind(Actor *a) {
    float f = a->rotations[a->slotIdx].delta.yaw;
    s32 r = 0;

    if (f > 0.0f) {
        r = 1;
    }
    if (f < 0.0f) {
        f = -f;
    }
    if ((AtelGetHalfTurnAngle() * 3.1415927f) / 180.0f <= f) {
        r |= 2;
    }
    return r;
}

int Native_00c7_GetTurnMotion(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return a->scriptValues.args[AtelPopStackInteger(a, ctx)];
}

float fabsf(float x);

int Native_00c8_GetTurnFrames(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *s = AtelGetPosWorkAdrs(a);
    ActorRotation *slot = &a->rotations[a->slotIdx];
    int p1 = AtelPopStackInteger(a, ctx);
    int p2 = AtelPopStackInteger(a, ctx);
    int flags = AtelPopStackInteger(a, ctx);
    float ang = Math_WrapAngle(slot->target.yaw - s->pose.rotation.yaw);
    float f;
    float t;

    ang = fabsf(ang);
    if (flags & 2) {
        f = 1.0f - (1.0f - ang / 3.1415927f) * 1.2f;
        if (f < 0.0f) {
            t = 0.0f;
        } else if (f > 1.0f) {
            t = 1.0f;
        } else {
            t = f;
        }
        return (int)((float)p1 * t);
    } else {
        f = 1.0f - (1.0f - ang / 1.5707964f);
        if (f < 0.0f) {
            t = 0.0f;
        } else if (f > 1.0f) {
            t = 1.0f;
        } else {
            t = f;
        }
        return (int)((float)p2 * t);
    }
}

int Native_0228_TurnTargetDistance(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorRotation *s = &a->rotations[a->slotIdx];
    int v1 = AtelPopStackInteger(a, ctx);
    int v2 = AtelPopStackInteger(a, ctx);
    int v3 = AtelPopStackInteger(a, ctx);
    float diff = __builtin_fabsf(Math_WrapAngle(s->target.yaw - st->pose.rotation.yaw));
    float res;

    if (v3 & 2) {
        diff /= 3.1415927f;
        if (diff >= 1.0f) {
            diff = 1.0f;
        }
        res = (float)v1 * diff;
    } else {
        diff /= 1.5707964f;
        if (diff >= 1.0f) {
            diff = 1.0f;
        }
        res = (float)v2 * diff;
    }
    return (int)res;
}

float Native_00c9_GetEntranceAtCameraEntry(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetCameraInfo(a, AtelPopStackInteger(a, ctx))->entrance;
}
