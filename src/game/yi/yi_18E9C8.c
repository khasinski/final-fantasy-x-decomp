/* tu_144 0x18e9c8-0x18ef98: low; unk_18E9C8 (config/tu_map.tsv) */
/* Atel script functions 8058 to 806a of native table 8. The field particle ones attach an effect to a character, a
 * map object or a point, free an effect or a group, pause all updates, and restart all effects and layer animations.
 * The render ones choose the palette mode of the map and its HSV or multiply and add values. Others pick the guide
 * map, test a map object number, and enable a pass that draws the 2D layers behind the player before the map. */
#include "common.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

int Native_8058_FpSetStickChr(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    pppFpSetStickChr(x, AtelGetCharHandleFromBindPC(AtelPopStackInteger(a, ctx)), y);
    return 1;
}

int Native_8059_FpSetStickMap(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);

    pppFpSetStickMap(x, AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_805a_FpResetStick(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    pppFpResetStick(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_805b_FpSetStickPos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v[3];

    v[0] = AtelPopStackFloat(a, ctx);
    v[1] = AtelPopStackFloat(a, ctx);
    v[2] = AtelPopStackFloat(a, ctx);
    pppFpSetStickPos(AtelPopStackInteger(a, ctx), v);
    return 1;
}

int Native_805c_VideoAtEndSet(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    if (AtelPopStackInteger(a, ctx) != 0) {
        Yn_SeaWaveOn();
    } else {
        Yn_SeaWaveOff();
    }
    return 1;
}

int Native_805d_MapPartAnimeResetAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int i;

    pppFpRestartAll();
    for (i = 0; i < Yn_MapPartCount(); i++) {
        Yn_MapPartAnimeSetFrame(i, 0);
    }
    return 1;
}

int Native_805e_GuideSetMapNo(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_GuideMapSetMapNo(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_805f_FpFree(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    pppFpIDfree(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_8060_FpGroupForceOff(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    pppFpGrpForceOff(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_8061_RenderSetParam(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    yiSetRenderParam(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_8062_RenderParamOff(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    YiRenderStatus_clearBit8();
    return 1;
}

int Native_8063_SetFieldVec4(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f0, f1, f2, f3;

    f3 = AtelPopStackFloat(a, ctx);
    f2 = AtelPopStackFloat(a, ctx);
    f1 = AtelPopStackFloat(a, ctx);
    f0 = AtelPopStackFloat(a, ctx);
    yiSetPaletteHsv(f0, f1, f2, f3);
    return 1;
}

int Native_8064_SetFieldVec6(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f0, f1, f2, f3, f4, f5;

    f5 = AtelPopStackFloat(a, ctx);
    f4 = AtelPopStackFloat(a, ctx);
    f3 = AtelPopStackFloat(a, ctx);
    f2 = AtelPopStackFloat(a, ctx);
    f1 = AtelPopStackFloat(a, ctx);
    f0 = AtelPopStackFloat(a, ctx);
    yiSetPaletteMulAdd(f0, f1, f2, f3, f4, f5);
    return 1;
}

int Native_8065_CheckDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return yiCheckDObj(AtelPopStackInteger(a, ctx));
}

int Native_8066_FpStopStatus(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    pppSetUpdatePaused(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_8067_FPm173Start(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1, n2, n3;

    n3 = AtelPopStackInteger(a, ctx);
    n2 = AtelPopStackInteger(a, ctx);
    n1 = AtelPopStackInteger(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_FPm173Start(n0, n1, n2, n3);
    return 1;
}

int Native_8068_FpM173End(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_FPm173End();
    return 1;
}

int Native_8069_FpSetStickDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);

    pppFpSetStickMapDObj(x, AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_806a_BgSetChadistEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_SetChadistEnable(AtelPopStackInteger(a, ctx));
    return 1;
}
