/* tu_142 0x18e228-0x18e788: medium; unk_18E228 (config/tu_map.tsv) */
/* Atel script functions 803e to 8051 of native table 8. Two groups set and read the fog color and the back color of
 * the map, all of it or one of red, green and blue. The last group sets and reads the X and Y scale of a 2D
 * background layer (map part), at once or by a change over a number of frames. */
#include "common.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

int Native_803e_FogSetColor(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    v[3] = 0;
    v[2] = AtelPopStackInteger(a, ctx);
    v[1] = AtelPopStackInteger(a, ctx);
    v[0] = AtelPopStackInteger(a, ctx);
    yiSetFogColor(v);
    return 1;
}

int Native_803f_FogSetRed(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    yiGetFogColor(v);
    v[0] = AtelPopStackInteger(a, ctx);
    yiSetFogColor(v);
    return 1;
}

int Native_8040_FogSetGreen(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    yiGetFogColor(v);
    v[1] = AtelPopStackInteger(a, ctx);
    yiSetFogColor(v);
    return 1;
}

int Native_8041_FogSetBlue(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    yiGetFogColor(v);
    v[2] = AtelPopStackInteger(a, ctx);
    yiSetFogColor(v);
    return 1;
}

int Native_8042_FogGetRed(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    yiGetFogColor(v);
    return v[0];
}

int Native_8043_FogGetGreen(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    yiGetFogColor(v);
    return v[1];
}

int Native_8044_FogGetBlue(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    yiGetFogColor(v);
    return v[2];
}

int Native_8045_BackSetColor(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    v[3] = 0;
    v[2] = AtelPopStackInteger(a, ctx);
    v[1] = AtelPopStackInteger(a, ctx);
    v[0] = AtelPopStackInteger(a, ctx);
    yiSetBackColor(v);
    return 1;
}

int Native_8046_BackSetRed(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    yiGetBackColor(v);
    v[0] = AtelPopStackInteger(a, ctx);
    yiSetBackColor(v);
    return 1;
}

int Native_8047_BackSetGreen(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    yiGetBackColor(v);
    v[1] = AtelPopStackInteger(a, ctx);
    yiSetBackColor(v);
    return 1;
}

int Native_8048_BackSetBlue(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    yiGetBackColor(v);
    v[2] = AtelPopStackInteger(a, ctx);
    yiSetBackColor(v);
    return 1;
}

int Native_8049_BackGetRed(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    yiGetBackColor(v);
    return v[0];
}

int Native_804a_BackGetGreen(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    yiGetBackColor(v);
    return v[1];
}

int Native_804b_BackGetBlue(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[4];

    yiGetBackColor(v);
    return v[2];
}

int Native_804c_MapPartSetScale(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);

    Yn_MapPartSetScale(AtelPopStackInteger(a, ctx), f, f);
    return 1;
}

int Native_804d_MapPartSetScaleX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);

    Yn_MapPartSetScale(AtelPopStackInteger(a, ctx), f, 0.0f);
    return 1;
}

int Native_804e_MapPartSetScaleY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f0;
    int n0;

    f0 = AtelPopStackFloat(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_MapPartSetScale(n0, 0.0f, f0);
    return 1;
}

int Native_804f_MapPartScaleTo(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    float f = AtelPopStackFloat(a, ctx);

    Yn_MapPartScaleTo(AtelPopStackInteger(a, ctx), f, f, n);
    return 1;
}

float Native_8050_MapPartScaleX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartGetScaleX(AtelPopStackInteger(a, ctx));
}

float Native_8051_MapPartScaleY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartGetScaleY(AtelPopStackInteger(a, ctx));
}
