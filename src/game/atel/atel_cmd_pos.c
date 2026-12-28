/* tu_051 0x12b4f0-0x12bc40: low; unk_12B4F0 (config/tu_map.tsv) */
/* Atel script functions of table 0, which the script interpreter calls by opcode. They move or place an actor on a
 * spline from script data, choose the actor that a trigger reacts to, set the variable parts (macros) and the colour
 * of a message window, and return the position of a worker or the distance between two workers. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

u16 Native_0097_MsgGetState(Actor *a, s32 unused, ScriptCtx *ctx)
{
    return AtelGetMesWinWork(AtelPopStackInteger(a, ctx))->status;
}

int Native_0098_VarSetCurLevel(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float f = AtelPopStackInteger(a, ctx);

    AtelSetCurMoveSpline(a, AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)));
    AtelSetCurMoveDuration(a, f);
    AtelSetCurMoveProgress(a, 0.0f);
    return 1;
}

int Native_0099_SetPosOnSpline(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float v[4];
    float f = AtelPopStackInteger(a, ctx);

    Atel_CalcSpline(v, AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)), f);
    AtelSetPos3d(a, 0, v[0], v[1], v[2]);
    return 1;
}

int Native_009c_SetPosOnSpline3(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float v[4];
    float f = AtelPopStackInteger(a, ctx);

    Atel_CalcSpline3(v, AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)), f);
    AtelSetPos3d(a, 0, v[0], v[1], v[2]);
    return 1;
}

int Native_009a_SetTargetActor(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    ActorState *st = AtelGetPosWorkAdrs(a);
    int t = a->hdr->type;

    if (t < 7) {
        if (t >= 5) {
            st->targetActor = v;
        }
    }
    return v;
}

int Native_009e_MsgSetValue(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    sptr d = AtelPopStackInteger(a, ctx);
    int c = AtelPopStackInteger(a, ctx);
    int b = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    TOSetMacroCommandBaseType(v, b, c);
    TOSetMacroCommandNumber(v, b, d);
    return v;
}

int Native_00a0_MsgSetMacroType(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int c = AtelPopStackInteger(a, ctx);
    int b = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    TOSetMacroCommandBaseType(v, b, c);
    return v;
}

int Native_009f_MsgSetMacroValue(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    sptr c = AtelPopStackInteger(a, ctx);
    int b = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    TOSetMacroCommandNumber(v, b, c);
    return v;
}

s32 Native_00a1_MsgWinSetColor(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    AtelGetMesWinWork(AtelPopStackInteger(a, ctx))->col.w = v;
    return v;
}

s32 Native_00a2_MsgWinSetColorBytes(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int p0 = AtelPopStackInteger(a, ctx);
    int p1 = AtelPopStackInteger(a, ctx);
    int p2 = AtelPopStackInteger(a, ctx);
    int p3 = AtelPopStackInteger(a, ctx);
    u32 rgba;

    p1 &= 0xFF;
    p2 &= 0xFF;
    p3 &= 0xFF;
    rgba = (p0 << 24) | (p3 << 16) | (p2 << 8) | p1;

    AtelPushStackInteger(a, ctx, rgba);
    return Native_00a1_MsgWinSetColor(a, op, ctx);
}

float Native_00a4_WorkerDistance(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int id = AtelPopStackInteger(a, ctx);
    Actor *o = AtelGetBasicWork(AtelPopStackInteger(a, ctx));
    Actor *p = AtelGetBasicWork(id);
    ActorState *s = AtelGetPosWorkAdrs(o);
    ActorState *t = AtelGetPosWorkAdrs(p);
    float dx = s->x - t->x;
    float dy = s->y - t->y;
    float dz = s->z - t->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

float Native_00a5_WorkerDistanceXZ(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int id = AtelPopStackInteger(a, ctx);
    Actor *o = AtelGetBasicWork(AtelPopStackInteger(a, ctx));
    Actor *p = AtelGetBasicWork(id);
    ActorState *s = AtelGetPosWorkAdrs(o);
    ActorState *t = AtelGetPosWorkAdrs(p);
    float dx = s->x - t->x;
    float dz = s->z - t->z;

    return sqrtf(dx * dx + dz * dz);
}

int Native_00a3_GetWorkerPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int p = AtelPopStackInteger(a, ctx);
    sptr q = AtelPopStackInteger(a, ctx);
    sptr r = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    /* DEBT(CAST): the operand variables also hold their resolved addresses, 16 off with separate variables */
    r = (sptr)AtelGetRealVarAdrs(a, r);
    q = (sptr)AtelGetRealVarAdrs(a, q);
    Script_GetWorkerPos(v, (float *)r, (float *)q, AtelGetRealVarAdrs(a, p));
    return 0;
}
