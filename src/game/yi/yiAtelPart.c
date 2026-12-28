/* tu_139 0x18d7f8-0x18dbb0: low; unk_18D7F8 (config/tu_map.tsv) */
/* Atel script functions 8016 to 8025 of native table 8. They set and read the texture position and size of a 2D
 * background layer of the map (map part), read the number of frames of its animation, and set its current frame,
 * pause, reverse play and what happens at the last frame. The last three set and read the screen offset of the whole
 * background scene. */
#include "common.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

int Native_8016_MapPartSetTexPos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1, n2;

    n2 = AtelPopStackInteger(a, ctx);
    n1 = AtelPopStackInteger(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_MapPartSet24(n0, n1, n2);
    return 1;
}

int Native_8017_MapPartGetTexPosX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartGet24(AtelPopStackInteger(a, ctx));
}

int Native_8018_MapPartGetTexPosY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartGet28(AtelPopStackInteger(a, ctx));
}

int Native_8019_MapPartSetSize(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1, n2;

    n2 = AtelPopStackInteger(a, ctx);
    n1 = AtelPopStackInteger(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_MapPartSetSize(n0, n1, n2);
    return 1;
}

int Native_801a_MapPartGetWidth(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartGetWidth(AtelPopStackInteger(a, ctx));
}

int Native_801b_MapPartGetHeight(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartGetHeight(AtelPopStackInteger(a, ctx));
}

int Native_801c_MapPartAnimCount(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartAnimeGetCount(AtelPopStackInteger(a, ctx));
}

int Native_801d_MapPartSetFrame(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1;

    n1 = AtelPopStackInteger(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_MapPartAnimeSetFrame(n0, n1);
    return 1;
}

int Native_801e_MapPartAnimeFlag0On(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_MapPartAnimeFlag0On(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_801f_MapPartAnimeFlag0Off(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_MapPartAnimeFlag0Off(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_8020_MapPartAnimOn(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_MapPartAnimeOn(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_8021_MapPartAnimOff(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_MapPartAnimeOff(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_8022_MapPartAnimMode(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1;

    n1 = AtelPopStackInteger(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_MapPartAnimeSetMode(n0, n1);
    return 1;
}

int Native_8023_BgSetScrOffset(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f0, f1;

    f1 = AtelPopStackFloat(a, ctx);
    f0 = AtelPopStackFloat(a, ctx);
    Yn_PreBgSetScrOffset(f0, f1);
    return 1;
}

float Native_8024_BgGetScrOffsetX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_PreBgGetScrOffsetX();
}

float Native_8025_BgGetScrOffsetY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_PreBgGetScrOffsetY();
}
