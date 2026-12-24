/* tu_045 0x126768-0x126d68: medium; unk_126768 (config/tu_map.tsv) */
/* Native functions of the event scripts, the rest of table 1 (numbers 0x1015 to 0x101d) and two of table 0. Table 1:
 * tests for facing and radius, distances, a point on a spline, a vector from length and two angles, and the setting
 * of one of the 8 variable slots of the script controller. Table 0: the wait for a number of frames, whose poll
 * function counts down, and the empty halt. Except for the distances, the larger calculations are in tk_2D41A8.c. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_fx_slot.h"

int Native_1015_FacingWithin(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float f6 = AtelPopStackFloat(a, ctx);
    float f5 = AtelPopStackFloat(a, ctx);
    float f4 = AtelPopStackFloat(a, ctx);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);
    float f1 = AtelPopStackFloat(a, ctx);

    return Math_FacingWithin(f1, f2, f3, f4, f5, f6);
}

int Native_1016_InRadius(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float a0 = AtelPopStackFloat(a, ctx);
    float b0 = AtelPopStackFloat(a, ctx);
    float c0 = AtelPopStackFloat(a, ctx);
    float a1 = AtelPopStackFloat(a, ctx);
    float b1 = AtelPopStackFloat(a, ctx);
    float c1 = AtelPopStackFloat(a, ctx);

    return Math_InRadius(AtelPopStackFloat(a, ctx), c0 - c1, b0 - b1, a0 - a1);
}

float Native_1017_CalcSpline(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float f = AtelPopStackFloat(a, ctx);
    int c = AtelPopStackInteger(a, ctx);
    sptr x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    x = (sptr)AtelGetRealVarAdrs(a, x); /* DEBT(CAST): reuse the input operand register for the resolved point table. */
    TkMtCalcSpline(AtelGetRealVarAdrs(a, y), (Vec4 *)x, c, f);
    return 0.0f;
}

float Native_1018_PolarToVector(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);

    Math_PolarToVector(AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)), x, y, z);
    return 0.0f;
}

float Native_1019_Fabs(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return __builtin_fabsf(AtelPopStackFloat(a, ctx));
}

float Native_101a_DistanceXZ(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float x0 = AtelPopStackFloat(a, ctx);
    float z0 = AtelPopStackFloat(a, ctx);
    float x1 = AtelPopStackFloat(a, ctx);
    float z1 = AtelPopStackFloat(a, ctx);

    x1 -= x0;
    z1 -= z0;
    return sqrtf(z1 * z1 + x1 * x1);
}

float Native_101b_Distance3D(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float x0 = AtelPopStackFloat(a, ctx);
    float y0 = AtelPopStackFloat(a, ctx);
    float z0 = AtelPopStackFloat(a, ctx);
    float x1 = AtelPopStackFloat(a, ctx);
    float y1 = AtelPopStackFloat(a, ctx);
    float z1 = AtelPopStackFloat(a, ctx);

    x1 -= x0;
    y1 -= y0;
    z1 -= z0;
    return sqrtf(z1 * z1 + y1 * y1 + x1 * x1);
}

static inline int Clamp8(int i)
{
    int k;

    if (i >= 0) {
        if (i > 7) {
            k = 7;
        } else {
            k = i;
        }
    } else {
        k = 0;
    }
    return k;
}

Pair32 *AtelSetVarSlotFromStack(Actor *a, void *op, ScriptCtx *ctx)
{
    sptr v = AtelPopStackInteger(a, ctx);
    int i = AtelPopStackInteger(a, ctx);
    Pair32 *p;

    i = Clamp8(i);
    p = &AtelGetCurCtrlWork()->pairs1A4[i];

    if (v != 0) {
        v = (sptr)AtelGetRealVarAdrs(a, v);
    }
    p->w0 = v;
    return p;
}

s32 Native_101c_SetVarSlot(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    AtelSetVarSlotFromStack(a, op, ctx)->w4 = 0;
    return 0;
}

s32 Native_101d_SetVarSlot(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    AtelSetVarSlotFromStack(a, op, ctx)->w4 = 1;
    return 0;
}

s32 *TkGetBuildDateStringB(void)
{
    return &g_TkBuildDateStringB;
}

s32 Native_005f_halt(void)
{
    return 0;
}

void Native_0000_WaitFrames(Actor *a, s32 *out, ScriptCtx *ctx)
{
    *out = AtelPopStackInteger(a, ctx);
}

s32 Native_0000_WaitFrames_Poll(s32 unused, s32 *p)
{
    return --*p < 1;
}
