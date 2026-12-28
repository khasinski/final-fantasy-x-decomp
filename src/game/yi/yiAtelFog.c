/* tu_141 0x18df18-0x18e228: medium; unk_18DF18 (config/tu_map.tsv) */
/* Atel script functions 8034 to 803d of native table 8. The first prints a debug list of the field particle effects,
 * the next two start or stop, and show or hide, a whole group of these effects. The others set and read the three fog
 * parameters of the map (near distance, far distance and strength), together or one at a time. */
#include "common.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

int Native_8034_FpDispDebug(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    pppFpDispDebug_thunk();
    return 1;
}

int Native_8035_FpRunGroup(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);

    if (on) {
        Fp_RestartGroup(id);
    } else {
        Fp_EndGroup(id);
    }
    return on;
}

int Native_8036_FpShowGroup(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);

    if (on) {
        pppFpGroupDispOn(id);
    } else {
        pppFpGroupDispOff(id);
    }
    return on;
}

int Native_8037_FogSetParams(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f0, f1, f2;

    f2 = AtelPopStackFloat(a, ctx);
    f1 = AtelPopStackFloat(a, ctx);
    f0 = AtelPopStackFloat(a, ctx);
    yiSetFogParam(f0, f1, f2);
    return 1;
}

int Native_8038_FogSetParam0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x, y, z;

    yiGetFogParam(&x, &y, &z);
    x = AtelPopStackFloat(a, ctx);
    yiSetFogParam(x, y, z);
    return 1;
}

float Native_8039_FogGetParam0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x, y, z;

    yiGetFogParam(&x, &y, &z);
    return x;
}

int Native_803a_FogSetParam1(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x, y, z;

    yiGetFogParam(&x, &y, &z);
    y = AtelPopStackFloat(a, ctx);
    yiSetFogParam(x, y, z);
    return 1;
}

float Native_803b_FogGetParam1(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x, y, z;

    yiGetFogParam(&x, &y, &z);
    return y;
}

int Native_803c_FogSetParam2(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x, y, z;

    yiGetFogParam(&x, &y, &z);
    z = AtelPopStackFloat(a, ctx);
    yiSetFogParam(x, y, z);
    return 1;
}

float Native_803d_FogGetParam2(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x, y, z;

    yiGetFogParam(&x, &y, &z);
    return z;
}
