/* tu_044 0x126108-0x126768: medium; unk_126108 (config/tu_map.tsv) */
/* Native functions of the event scripts, table 1 (numbers 0x1000 to 0x1014): thin wrappers that take their arguments
 * from the script stack and mostly call the math helpers of tk_2D41A8.c. They cover trigonometry, square roots,
 * conversion between radians and 15-bit or 12-bit angles, and yaw and pitch between two points. The rest of the table
 * is in tk_126768.c. Native 0x1000 is no math: it fills one of 32 entries of the current script controller. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

s32 *TkGetBuildDateStringA(void)
{
    return &g_TkBuildDateStringA;
}

s32 Native_100a_Echo(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return AtelPopStackInteger(a, ctx);
}

s32 Native_100b_ShiftLeft15(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return AtelPopStackInteger(a, ctx) << 15;
}

s32 Native_100c_FloatToFixed15(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return (s32)(AtelPopStackFloat(a, ctx) * 32768.0f);
}

s32 Native_100d_AngleTo15Bits(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return Math_AngleTo15Bits(AtelPopStackFloat(a, ctx));
}

s32 Native_100e_AngleTo12Bits(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return Math_AngleTo12Bits(AtelPopStackFloat(a, ctx));
}

float Native_100f_AngleFrom15Bits(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return Math_AngleFrom15Bits(AtelPopStackInteger(a, ctx));
}

float Native_1010_AngleFrom12Bits(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return Math_AngleFrom12Bits(AtelPopStackInteger(a, ctx));
}

typedef struct {
    u8 a;
    u8 b;
    u16 c;
    s32 d;
} Entry126228;

typedef struct {
    u8 pad[offsetof(EvGameState, subA4)];
    Entry126228 e[32];
} CtrlWork126228;

s32 Native_1000_CtrlSetSlotEntry(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 s4 = AtelPopStackInteger(a, ctx);
    s32 s2 = AtelPopStackInteger(a, ctx);
    s32 s1 = AtelPopStackInteger(a, ctx);
    s32 s0 = AtelPopStackInteger(a, ctx);
    Entry126228 *p;

    s0 = (s0 >= 0) ? ((s0 < 0x20) ? s0 : 0x1F) : 0;
    p = &((CtrlWork126228 *)AtelGetCurCtrlWork())->e[s0];
    if (s1 < 0 || s2 < 0) {
        p->a = 0;
        p->b = 0;
    } else {
        s1 /= 8;
        s2 /= 4;
        p->a = (s1 & 0x3F) | 0x80;
        p->b = s2 & 0x7F;
        p->d = s4;
        p->c = a->id;
    }
    return 1;
}

float Native_1001_Sin(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return CIsin(AtelPopStackFloat(a, ctx));
}

float Native_1002_Cos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return CIcos(AtelPopStackFloat(a, ctx));
}

float Native_1003_Tan(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return CItan(AtelPopStackFloat(a, ctx));
}

float Native_1004_Atan(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return atanf(AtelPopStackFloat(a, ctx));
}

float Native_1005_Atan2(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x = AtelPopStackFloat(a, ctx);

    return atan2f(AtelPopStackFloat(a, ctx), x);
}

float Native_1006_Sqrt(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float v = AtelPopStackFloat(a, ctx);

    return sqrtf(v);
}

float Native_1007_Rsqrt(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    return 1.0f / sqrtf(v);
}

s32 Native_1008_SinTable(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return Math_SinTable2(AtelPopStackInteger(a, ctx));
}

s32 Native_1009_CosTable(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return Math_CosTable(AtelPopStackInteger(a, ctx));
}

float Native_1011_Atan2XZ(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float w = AtelPopStackFloat(a, ctx);
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);

    return Math_Atan2XZ(AtelPopStackFloat(a, ctx), y, z, w);
}

float Native_1012_YawPitchTo(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float f25 = AtelPopStackFloat(a, ctx);
    float f24 = AtelPopStackFloat(a, ctx);
    float f23 = AtelPopStackFloat(a, ctx);
    float f22 = AtelPopStackFloat(a, ctx);
    float f21 = AtelPopStackFloat(a, ctx);
    float f20 = AtelPopStackFloat(a, ctx);
    s32 s2 = AtelPopStackInteger(a, ctx);
    float *s0 = AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx));

    Math_YawPitchTo(s0, AtelGetRealVarAdrs(a, s2), f20, f21, f22, f23, f24, f25);
    return *s0;
}

float Native_1013_WrapAngle(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return Math_WrapAngle(AtelPopStackFloat(a, ctx));
}

float Native_1014_AngleStep(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);

    return Math_AngleStep(AtelPopStackFloat(a, ctx), y, x);
}

#ifndef FFX_PARTIAL_EE
/* Opcodes 0x1015 through 0x101d are implemented in tk_126768.c. */
extern int Native_1015_FacingWithin(Actor *, AtelOpState *, ScriptCtx *);
extern int Native_1016_InRadius(Actor *, AtelOpState *, ScriptCtx *);
extern float Native_1017_CalcSpline(Actor *, AtelOpState *, ScriptCtx *);
extern float Native_1018_PolarToVector(Actor *, AtelOpState *, ScriptCtx *);
extern float Native_1019_Fabs(Actor *, AtelOpState *, ScriptCtx *);
extern float Native_101a_DistanceXZ(Actor *, AtelOpState *, ScriptCtx *);
extern float Native_101b_Distance3D(Actor *, AtelOpState *, ScriptCtx *);
extern s32 Native_101c_SetVarSlot(Actor *, AtelOpState *, ScriptCtx *);
extern s32 Native_101d_SetVarSlot(Actor *, AtelOpState *, ScriptCtx *);

AtelOperation g_AtelNativeTableId1[0x1e] __attribute__((section(".data.atel1"))) = {
    [0x00] = { .intResult = (AtelIntResult)Native_1000_CtrlSetSlotEntry },
    [0x01] = { .floatResult = Native_1001_Sin },
    [0x02] = { .floatResult = Native_1002_Cos },
    [0x03] = { .floatResult = Native_1003_Tan },
    [0x04] = { .floatResult = Native_1004_Atan },
    [0x05] = { .floatResult = Native_1005_Atan2 },
    [0x06] = { .floatResult = Native_1006_Sqrt },
    [0x07] = { .floatResult = Native_1007_Rsqrt },
    [0x08] = { .intResult = (AtelIntResult)Native_1008_SinTable },
    [0x09] = { .intResult = (AtelIntResult)Native_1009_CosTable },
    [0x0a] = { .intResult = (AtelIntResult)Native_100a_Echo },
    [0x0b] = { .intResult = (AtelIntResult)Native_100b_ShiftLeft15 },
    [0x0c] = { .intResult = (AtelIntResult)Native_100c_FloatToFixed15 },
    [0x0d] = { .intResult = (AtelIntResult)Native_100d_AngleTo15Bits },
    [0x0e] = { .intResult = (AtelIntResult)Native_100e_AngleTo12Bits },
    [0x0f] = { .floatResult = Native_100f_AngleFrom15Bits },
    [0x10] = { .floatResult = Native_1010_AngleFrom12Bits },
    [0x11] = { .floatResult = Native_1011_Atan2XZ },
    [0x12] = { .floatResult = Native_1012_YawPitchTo },
    [0x13] = { .floatResult = Native_1013_WrapAngle },
    [0x14] = { .floatResult = Native_1014_AngleStep },
    [0x15] = { .intResult = (AtelIntResult)Native_1015_FacingWithin },
    [0x16] = { .intResult = (AtelIntResult)Native_1016_InRadius },
    [0x17] = { .floatResult = Native_1017_CalcSpline },
    [0x18] = { .floatResult = Native_1018_PolarToVector },
    [0x19] = { .floatResult = Native_1019_Fabs },
    [0x1a] = { .floatResult = Native_101a_DistanceXZ },
    [0x1b] = { .floatResult = Native_101b_Distance3D },
    [0x1c] = { .intResult = (AtelIntResult)Native_101c_SetVarSlot },
    [0x1d] = { .intResult = (AtelIntResult)Native_101d_SetVarSlot },
};
#endif
