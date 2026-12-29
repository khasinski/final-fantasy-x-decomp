/* tu_140 0x18dbb0-0x18df18: low; unk_18DBB0 (config/tu_map.tsv) */
/* Atel script functions 8026 to 8033 of native table 8, mostly for the 2D background scene of the map. They start and
 * stop a sine wave that shakes its screen offset and another one that rocks its bank angle, set the bank angle
 * directly, and switch the drawing of its layers on and off. The rest set the animation speed and alpha of one layer,
 * jump to its last animation frame, and set the height limit of the guide map camera. */
#include "common.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

int Native_8026_SceneWaveC0Start(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1, n2, n3;
    float f0;

    n3 = AtelPopStackInteger(a, ctx);
    n2 = AtelPopStackInteger(a, ctx);
    n1 = AtelPopStackInteger(a, ctx);
    f0 = AtelPopStackFloat(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_SceneShakeStart(n0, f0, n1, n2, n3);
    return 1;
}

int Native_8027_SceneWaveC0Stop(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_SceneWaveC0Stop();
    return 1;
}

int Native_8028_BgSetScrBank(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_PreBgSetScrBank(AtelPopStackFloat(a, ctx));
    return 1;
}

float Native_8029_BgGetScrBank(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_PreBgGetScrBank();
}

int Native_802a_SceneWaveDCStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1;
    float f0, f1;

    f1 = AtelPopStackFloat(a, ctx);
    n1 = AtelPopStackInteger(a, ctx);
    f0 = AtelPopStackFloat(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_SceneRollStart(n0, f0, n1, f1);
    return 1;
}

int Native_802b_SceneWaveDCStop(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_SceneWaveDCStop();
    return 1;
}

int Native_802c_BgLayerDrawOn(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    YnMapChain_setBit0();
    return 1;
}

int Native_802d_BgLayerDrawOff(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    YnMapChain_clearBit0();
    return 1;
}

int Native_802e_MapPartAnimRate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1;

    n1 = AtelPopStackInteger(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_MapPartAnimeSetRate(n0, n1);
    return 1;
}

int Native_802f_MapPartLastFrame(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_MapPartAnimeSetLastFrame(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_8030_MapPartSetAlpha(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1;

    n1 = AtelPopStackInteger(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_MapPartSetAlpha(n0, n1);
    return 1;
}

int Native_8031_MapPartGetAlpha(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartGetAlpha(AtelPopStackInteger(a, ctx));
}

int Native_8032_GuideMapSetLimit(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_GuideMapSetLimit(AtelPopStackFloat(a, ctx));
    return 1;
}

float Native_8033_GuideMapGetLimit(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_GuideMapGetLimit();
}
