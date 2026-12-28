/* tu_143 0x18e788-0x18e9c8: low; unk_18E788 (config/tu_map.tsv) */
/* Atel script functions 8052 to 8057 of native table 8. They set and read the X and Y of the scale center of a 2D
 * background layer, the point of its texture that a scaled layer is centered on, at once or by a move over a number
 * of frames. */
#include "common.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

int Native_8052_MapPartSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0;
    float f0, f1;

    f1 = AtelPopStackFloat(a, ctx);
    f0 = AtelPopStackFloat(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_MapPartSetPos(n0, f0, f1);
    return 1;
}

int Native_8053_MapPartSetX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int idx = AtelPopStackInteger(a, ctx);

    Yn_MapPartSetPos(idx, f, Yn_MapPartGetPosY(idx));
    return 1;
}

int Native_8054_MapPartSetY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int idx = AtelPopStackInteger(a, ctx);

    Yn_MapPartSetPos(idx, Yn_MapPartGetPosX(idx), f);
    return 1;
}

int Native_8055_MapPartMoveTo(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1;
    float f0, f1;

    n1 = AtelPopStackInteger(a, ctx);
    f1 = AtelPopStackFloat(a, ctx);
    f0 = AtelPopStackFloat(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_MapPartMoveTo(n0, f0, f1, n1);
    return 1;
}

float Native_8056_MapPartPosX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartGetPosX(AtelPopStackInteger(a, ctx));
}

float Native_8057_MapPartPosY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartGetPosY(AtelPopStackInteger(a, ctx));
}
