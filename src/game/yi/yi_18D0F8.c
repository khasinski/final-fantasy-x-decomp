/* tu_138 0x18d0f8-0x18d7f8: medium; unk_18D0F8 (config/tu_map.tsv) */
/* Atel script functions 8000 to 8015 of native table 8, which works on the map. Most control field particle effects:
 * start, stop, show, hide or wait for one by its id, start, hide or free all, and bind one to the character or map
 * object of the calling worker, or to a position. The others switch the drawing of map groups, choose the background
 * page, and handle the 2D background layers (map parts): show, hide, screen offset and depth. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_image.h"

s32 Native_8000_SetMapGroupDraw(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    s32 temp_18;
    s32 temp_2;

    temp_18 = AtelPopStackInteger(arg0, arg2);
    temp_2 = AtelPopStackInteger(arg0, arg2);
    TkSetMapGroupDrawStatus(temp_2, temp_18);
    return temp_2;
}

s32 Native_8001_RenderBit4OnOff(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    s32 temp_2;

    temp_2 = AtelPopStackInteger(arg0, arg2);
    if (temp_2 != 0) {
        yiRenderEnable(0x10);
    } else {
        yiRenderDisable(0x10);
    }
    return temp_2;
}

s32 Native_8002_FpRun(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    s32 temp_18;
    s32 temp_2;

    temp_18 = AtelPopStackInteger(arg0, arg2);
    temp_2 = AtelPopStackInteger(arg0, arg2);
    if (temp_18 != 0) {
        pppFpIDon(temp_2 & 0xFFFF);
    } else {
        pppFpIDoff(temp_2 & 0xFFFF);
    }
    return temp_18;
}

s32 Native_800d_FpShow(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    s32 temp_18;
    s32 temp_2;

    temp_18 = AtelPopStackInteger(arg0, arg2);
    temp_2 = AtelPopStackInteger(arg0, arg2);
    if (temp_18 != 0) {
        pppFpIDdispOn(temp_2 & 0xFFFF);
    } else {
        pppFpIDdispOff(temp_2 & 0xFFFF);
    }
    return temp_18;
}

s32 Native_8003_FpStopAfterStart(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    pppFpIDonThenStop(AtelPopStackInteger(arg0, arg2) & 0xFFFF);
    return 1;
}

void Native_MapSpriteWaitEnd(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int wait = AtelPopStackInteger(a, ctx);
    int effect = AtelPopStackInteger(a, ctx);

    op->particle.effect.value = effect;
    op->particle.wait = wait;
}

int Native_8005_MapSpriteWaitEnd_Poll(Actor *a, AtelOpState *op) {
    int ret = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    switch (Fp_IdState(op->particle.effect.id)) {
    case FP_STATE_INACTIVE:
        break;
    case FP_STATE_ACTIVE:
        ret = 0;
        break;
    case FP_STATE_STOPPING:
        if (op->particle.wait != 0) {
            ret = 0;
        }
        break;
    }
    return ret;
}

void Native_MapSpriteWait(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 1);
    Native_MapSpriteWaitEnd(a, op, ctx);
}

int Native_8004_MapSpriteWait_Poll(Actor *a, AtelOpState *op) {
    return Native_8005_MapSpriteWaitEnd_Poll(a, op);
}

void Native_8006_MapJumpToEntrance(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Atel_JumpToEntrance(AtelPopStackInteger(a, ctx));
}

int Native_8006_MapJumpToEntrance_Poll(Actor *a, AtelOpState *op) {
    return ATEL_POLL_DONE;
}

int Native_8007_FpRunAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    pppFpIDonAll();
    return 1;
}

int Native_8008_FpFreeAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    pppFpFreeAll();
    return 1;
}

int Native_8009_FpBind(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1;

    n1 = AtelPopStackInteger(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    AtelBindFp(a, n0, n1);
    return 1;
}

int Native_800a_mpfpbindpos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    int id = AtelPopStackFloat(a, ctx);

    printf(g_YiFpBindPosDebugFmt, id, x, y, z);
    AtelBindFpPos(a, id, x, y, z);
    return 1;
}

int Native_800b_FpUnbind(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelBindFpOff(a, v >= 0 ? v : 0);
    return 1;
}

int Native_800c_FpSetDisp(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;

    pppFpSetDisp(on);
    return on;
}

int Native_800e_MapPartGetCount(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartCount();
}

int Native_800f_MapPartShow(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_PreBgLayerDispOn(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_8010_MapPartHide(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Yn_PreBgLayerDispOff(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_8011_MapPartSetOffset(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1, n2;

    n2 = AtelPopStackInteger(a, ctx);
    n1 = AtelPopStackInteger(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_MapPartSetOffset(n0, n1, n2);
    return 1;
}

int Native_8012_MapPartGetOffsetX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartGet0C(AtelPopStackInteger(a, ctx));
}

int Native_8013_MapPartGetOffsetY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartGet10(AtelPopStackInteger(a, ctx));
}

int Native_8014_MapPartSetZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0;
    float f0;

    f0 = AtelPopStackFloat(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    Yn_MapPartSet14(n0, f0);
    return 1;
}

float Native_8015_MapPartGetZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Yn_MapPartGet14(AtelPopStackInteger(a, ctx));
}
