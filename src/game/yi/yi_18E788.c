/* tu_143 0x18e788-0x18e9c8: low; unk_18E788 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

int Native_8052_MapPartSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0;
    float f0, f1;

    f1 = AtelPopStackFloat(a, ctx);
    f0 = AtelPopStackFloat(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    func_0019CB18(n0, f0, f1);
    return 1;
}

int Native_8053_MapPartSetX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int idx = AtelPopStackInteger(a, ctx);

    func_0019CB18(idx, f, func_0019CC98(idx));
    return 1;
}

int Native_8054_MapPartSetY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int idx = AtelPopStackInteger(a, ctx);

    func_0019CB18(idx, func_0019CC38(idx), f);
    return 1;
}

int Native_8055_MapPartMoveTo(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1;
    float f0, f1;

    n1 = AtelPopStackInteger(a, ctx);
    f1 = AtelPopStackFloat(a, ctx);
    f0 = AtelPopStackFloat(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    func_0019CB98(n0, f0, f1, n1);
    return 1;
}

float Native_8056_MapPartPosX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_0019CC38(AtelPopStackInteger(a, ctx));
}

float Native_8057_MapPartPosY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_0019CC98(AtelPopStackInteger(a, ctx));
}
