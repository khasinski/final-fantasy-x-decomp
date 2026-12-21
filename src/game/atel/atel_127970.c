/* tu_047 0x127970-0x128a58: low; unk_127970 (config/tu_map.tsv) */
/* Field-script opcode handlers (module name unknown; no source-file string found). See ffx/w1.h. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

struct ActorMovement *func_0013BCC8(Actor *a);

void func_00127970(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorMovement *s = &a->movements[a->slotIdx];
    float x = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);

    s->durationOrStep = x;
    s->progress = y;
}

float func_001279E0(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    ActorRotation *info = get_ptr32_func(a, a->slotIdx)->rotation;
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
    return func_0013A1B8();
}

int Native_000e_GetLastEventJumpIndex(void) {
    return func_0013A218();
}

int Native_000f_GetNowEventJumpId(void) {
    return func_0013A238();
}

int Native_0010_GetNowEventJumpIndex(void) {
    return func_0013A258();
}

float func_00127B38(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorMovement *s = &a->movements[a->slotIdx];

    return s->f18 = AtelPopStackFloat(a, ctx);
}

int func_00127B78(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int p3 = AtelPopStackInteger(a, ctx);
    int p2 = AtelPopStackInteger(a, ctx);
    int p1 = AtelPopStackInteger(a, ctx);
    ActorMovement *w = func_0013BCC8(a);

    AtelSetMoveHokanMode(a, 0);
    switch (p2 & ~ATEL_MOVE_OPTIONS) {
    case ATEL_MOVE_LINEAR: {
        ActorState *st = AtelGetPosWorkAdrs(a);
        w->start.x = st->x;
        w->start.y = st->y;
        w->start.z = st->z;
        w->f18 = 0.0f;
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
            h = -w->f18;
        } else {
            h = w->f18;
        }
        t = (dy - h) * 2.0f;
        if (t < 0.0f) {
            t = -t;
            h = dy - t * 0.5f;
        }
        w->acceleration = t;
        w->f18 = h;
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

int func_00127D40(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int p3 = AtelPopStackInteger(a, ctx);
    int p2 = AtelPopStackInteger(a, ctx);
    int p1 = AtelPopStackInteger(a, ctx);
    ActorRotation *info = get_ptr32_func(a, a->slotIdx)->rotation;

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
    func_0013C170(a, p1, p2, p3);
    return 0;
}

int func_00127F08(Actor *a) {
    return (a->movements[a->slotIdx].flags & ATEL_MOVE_MODE) ? 0 : 5;
}

int func_00127F30(Actor *a) {
    return (get_ptr32_func(a, a->slotIdx)->rotation->flags & ATEL_ROT_MODE) ? 0 : 5;
}

float func_00127F60(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    func_0013B440(a, v);
    return v;
}

float func_00127FA8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    func_0013B4B8(a, v);
    return v;
}

float func_00127FF0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    func_0013B410(a, v);
    return v;
}

int func_00128038(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_001280F8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    AtelSetEventJump2(y, x, 0);
    return 0;
}

int func_00128158(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    AtelSetEventJump2(y, x, 0);
    return 0;
}

float func_001281B8(Actor *a) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorMovement *s = &a->movements[a->slotIdx];

    return Math_Atan2XZ(st->x, st->z, s->target.x, s->target.z);
}

float func_00128208(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    float x = AtelPopStackFloat(a, ctx);
    float z;

    AtelPopStackFloat(a, ctx); /* skipped operand */
    z = AtelPopStackFloat(a, ctx);
    return Math_Atan2XZ(st->x, st->z, z, x);
}

float func_00128288(Actor *a) {
    float outA, outB;
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorMovement *s = &a->movements[a->slotIdx];

    Math_YawPitchTo(&outA, &outB, st->x, st->y, st->z, s->target.x, s->target.y, s->target.z);
    return outB;
}

float func_001282E8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float outA, outB;
    ActorState *st = AtelGetPosWorkAdrs(a);
    float p = AtelPopStackFloat(a, ctx);
    float q = AtelPopStackFloat(a, ctx);
    float r = AtelPopStackFloat(a, ctx);

    Math_YawPitchTo(&outA, &outB, st->x, st->y, st->z, r, q, p);
    return outB;
}

float func_00128388(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return st->moveYaw = AtelPopStackFloat(a, ctx);
}

float func_001283D8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return st->movePitch = AtelPopStackFloat(a, ctx);
}

void Native_0021_MoveSetYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorMovement *s = &a->movements[a->slotIdx];

    s->f44 = Math_WrapAngle(AtelPopStackFloat(a, ctx));
}

void Native_0022_TurnSetAngle(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorMovement *s = &a->movements[a->slotIdx];

    s->f48 = Math_WrapAngle(AtelPopStackFloat(a, ctx));
}

float func_001284B8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    float v = Math_WrapAngle(AtelPopStackFloat(a, ctx));
    ActorRotation *s = &a->rotations[a->slotIdx];

    s->target.yaw = v;
    s->delta.yaw = Math_WrapAngle(st->pose.rotation.yaw - v);
    return v;
}

float func_00128540(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

float func_001286A8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return st->pose.rotation.pitch = Math_WrapAngle(AtelPopStackFloat(a, ctx));
}

float func_00128700(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return st->pose.rotation.roll = Math_WrapAngle(AtelPopStackFloat(a, ctx));
}

float func_00128758(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    return func_0013B4E8(a, a->slotIdx, v);
}

float func_00128790(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    return func_0013B500(a, a->slotIdx, v);
}

float func_001287C8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    return func_0013B518(a, a->slotIdx, v);
}

float func_00128800(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    return func_0013B530(a, a->slotIdx, v);
}

float func_00128838(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    return func_0013B548(a, a->slotIdx, v);
}

float func_00128870(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    return func_0013B560(a, a->slotIdx, v);
}

float func_001288A8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    func_0013B578(a, v);
    return v;
}

float func_001288F0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    func_0013B638(a, v);
    return v;
}

float func_00128938(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    func_0013B698(a, v);
    return v;
}

float func_00128980(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    func_0013B5D8(a, v);
    return v;
}

float func_001289C8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    func_0013B6F8(a, v);
    return v;
}

float func_00128A10(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    func_0013B758(a, v);
    return v;
}
