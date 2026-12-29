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

s32 Native_8000_SetMapGroupDraw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 enabled = AtelPopStackInteger(a, ctx);
    s32 group = AtelPopStackInteger(a, ctx);

    TkSetMapGroupDrawStatus(group, enabled);
    return group;
}

s32 Native_8001_RenderBit4OnOff(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 enabled = AtelPopStackInteger(a, ctx);

    if (enabled != 0) {
        yiRenderEnable(YI_RENDER_DOBJ_FIRST_PASS);
    } else {
        yiRenderDisable(YI_RENDER_DOBJ_FIRST_PASS);
    }
    return enabled;
}

s32 Native_8002_FpRun(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 run = AtelPopStackInteger(a, ctx);
    s32 effectId = AtelPopStackInteger(a, ctx);

    /* Narrow at each call so the ID mask stays in the call delay slot. */
    if (run != 0) {
        pppFpIDon((u16)effectId);
    } else {
        pppFpIDoff((u16)effectId);
    }
    return run;
}

s32 Native_800d_FpShow(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 visible = AtelPopStackInteger(a, ctx);
    s32 effectId = AtelPopStackInteger(a, ctx);

    if (visible != 0) {
        pppFpIDdispOn((u16)effectId);
    } else {
        pppFpIDdispOff((u16)effectId);
    }
    return visible;
}

s32 Native_8003_FpStopAfterStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    u16 effectId = AtelPopStackInteger(a, ctx);

    pppFpIDonThenStop(effectId);
    return 1;
}

void Native_MapSpriteWaitEnd(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int waitThroughStop = AtelPopStackInteger(a, ctx);
    int effect = AtelPopStackInteger(a, ctx);

    op->particle.effect.value = effect;
    op->particle.wait = waitThroughStop;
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
    int entrance = AtelPopStackInteger(a, ctx);

    Atel_JumpToEntrance(entrance);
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
    int target = AtelPopStackInteger(a, ctx);
    int effectId = AtelPopStackInteger(a, ctx);

    AtelBindFp(a, effectId, target);
    return 1;
}

int Native_800a_mpfpbindpos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    /* This command reads even the ID as a float, then truncates it. */
    int effectId = AtelPopStackFloat(a, ctx);

    printf(g_YiFpBindPosDebugFmt, effectId, x, y, z);
    AtelBindFpPos(a, effectId, x, y, z);
    return 1;
}

int Native_800b_FpUnbind(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int effectId = AtelPopStackInteger(a, ctx);

    /* ID zero releases all effects bound to this actor. */
    AtelBindFpOff(a, effectId >= 0 ? effectId : 0);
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
    int layer = AtelPopStackInteger(a, ctx);

    Yn_PreBgLayerDispOn(layer);
    return 1;
}

int Native_8010_MapPartHide(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int layer = AtelPopStackInteger(a, ctx);

    Yn_PreBgLayerDispOff(layer);
    return 1;
}

int Native_8011_MapPartSetOffset(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int y = AtelPopStackInteger(a, ctx);
    int x = AtelPopStackInteger(a, ctx);
    int layer = AtelPopStackInteger(a, ctx);

    Yn_MapPartSetOffset(layer, x, y);
    return 1;
}

int Native_8012_MapPartGetOffsetX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int layer = AtelPopStackInteger(a, ctx);

    return Yn_MapPartGetOffsetX(layer);
}

int Native_8013_MapPartGetOffsetY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int layer = AtelPopStackInteger(a, ctx);

    return Yn_MapPartGetOffsetY(layer);
}

int Native_8014_MapPartSetZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float depth = AtelPopStackFloat(a, ctx);
    int layer = AtelPopStackInteger(a, ctx);

    Yn_MapPartSetDepth(layer, depth);
    return 1;
}

float Native_8015_MapPartGetZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int layer = AtelPopStackInteger(a, ctx);

    return Yn_MapPartGetDepth(layer);
}

#ifndef FFX_PARTIAL_EE
#include "../atel/native_table.h"

extern AtelIntHandler Native_8016_MapPartSetTexPos, Native_8017_MapPartGetTexPosX, Native_8018_MapPartGetTexPosY;
extern AtelIntHandler Native_8019_MapPartSetSize, Native_801a_MapPartGetWidth, Native_801b_MapPartGetHeight;
extern AtelIntHandler Native_801c_MapPartAnimCount, Native_801d_MapPartSetFrame;
extern AtelIntHandler Native_801e_MapPartAnimeFlag0On, Native_801f_MapPartAnimeFlag0Off;
extern AtelIntHandler Native_8020_MapPartAnimOn, Native_8021_MapPartAnimOff, Native_8022_MapPartAnimMode;
extern AtelIntHandler Native_8023_BgSetScrOffset;
extern AtelFloatHandler Native_8024_BgGetScrOffsetX, Native_8025_BgGetScrOffsetY;
extern AtelIntHandler Native_8026_SceneShakeStart, Native_8027_SceneShakeStop, Native_8028_BgSetScrBank;
extern AtelFloatHandler Native_8029_BgGetScrBank;
extern AtelIntHandler Native_802a_SceneRollStart, Native_802b_SceneRollStop;
extern AtelIntHandler Native_802c_BgLayerDrawOn, Native_802d_BgLayerDrawOff;
extern AtelIntHandler Native_802e_MapPartAnimRate, Native_802f_MapPartLastFrame;
extern AtelIntHandler Native_8030_MapPartSetAlpha, Native_8031_MapPartGetAlpha, Native_8032_GuideMapSetLimit;
extern AtelFloatHandler Native_8033_GuideMapGetLimit;
extern AtelIntHandler Native_8034_FpDispDebug, Native_8035_FpRunGroup, Native_8036_FpShowGroup;
extern AtelIntHandler Native_8037_FogSetParams, Native_8038_FogSetParam0, Native_803a_FogSetParam1, Native_803c_FogSetParam2;
extern AtelFloatHandler Native_8039_FogGetParam0, Native_803b_FogGetParam1, Native_803d_FogGetParam2;
extern AtelIntHandler Native_803e_FogSetColor, Native_803f_FogSetRed, Native_8040_FogSetGreen, Native_8041_FogSetBlue;
extern AtelIntHandler Native_8042_FogGetRed, Native_8043_FogGetGreen, Native_8044_FogGetBlue;
extern AtelIntHandler Native_8045_BackSetColor, Native_8046_BackSetRed, Native_8047_BackSetGreen, Native_8048_BackSetBlue;
extern AtelIntHandler Native_8049_BackGetRed, Native_804a_BackGetGreen, Native_804b_BackGetBlue;
extern AtelIntHandler Native_804c_MapPartSetScale, Native_804d_MapPartSetScaleX, Native_804e_MapPartSetScaleY;
extern AtelIntHandler Native_804f_MapPartScaleTo;
extern AtelFloatHandler Native_8050_MapPartScaleX, Native_8051_MapPartScaleY;
extern AtelIntHandler Native_8052_MapPartSetPos, Native_8053_MapPartSetX, Native_8054_MapPartSetY, Native_8055_MapPartMoveTo;
extern AtelFloatHandler Native_8056_MapPartPosX, Native_8057_MapPartPosY;
extern AtelIntHandler Native_8058_FpSetStickChr, Native_8059_FpSetStickMap, Native_805a_FpResetStick, Native_805b_FpSetStickPos;
extern AtelIntHandler Native_805c_VideoAtEndSet, Native_805d_MapPartAnimeResetAll, Native_805e_GuideSetMapNo, Native_805f_FpFree;
extern AtelIntHandler Native_8060_FpGroupForceOff, Native_8061_RenderSetParam, Native_8062_RenderParamOff;
extern AtelIntHandler Native_8063_SetFieldVec4, Native_8064_SetFieldVec6, Native_8065_CheckDobj;
extern AtelIntHandler Native_8066_FpStopStatus, Native_8067_FPm173Start, Native_8068_FpM173End;
extern AtelIntHandler Native_8069_FpSetStickDobj, Native_806a_BgSetChadistEnable;

AtelOperation g_AtelNativeTableId8[107] PAL_DATA("atel8") = {
    ATEL_INT(Native_8000_SetMapGroupDraw),
    ATEL_INT(Native_8001_RenderBit4OnOff),
    ATEL_INT(Native_8002_FpRun),
    ATEL_INT(Native_8003_FpStopAfterStart),
    { Native_MapSpriteWait, Native_8004_MapSpriteWait_Poll, 0, 0 },
    { Native_MapSpriteWaitEnd, Native_8005_MapSpriteWaitEnd_Poll, 0, 0 },
    ATEL_WAIT(Native_8006_MapJumpToEntrance),
    ATEL_INT(Native_8007_FpRunAll),
    ATEL_INT(Native_8008_FpFreeAll),
    ATEL_INT(Native_8009_FpBind),
    ATEL_INT(Native_800a_mpfpbindpos),
    ATEL_INT(Native_800b_FpUnbind),
    ATEL_INT(Native_800c_FpSetDisp),
    ATEL_INT(Native_800d_FpShow),
    ATEL_INT(Native_800e_MapPartGetCount),
    ATEL_INT(Native_800f_MapPartShow),
    ATEL_INT(Native_8010_MapPartHide),
    ATEL_INT(Native_8011_MapPartSetOffset),
    ATEL_INT(Native_8012_MapPartGetOffsetX),
    ATEL_INT(Native_8013_MapPartGetOffsetY),
    ATEL_INT(Native_8014_MapPartSetZ),
    ATEL_FLOAT(Native_8015_MapPartGetZ),
    ATEL_INT(Native_8016_MapPartSetTexPos),
    ATEL_INT(Native_8017_MapPartGetTexPosX),
    ATEL_INT(Native_8018_MapPartGetTexPosY),
    ATEL_INT(Native_8019_MapPartSetSize),
    ATEL_INT(Native_801a_MapPartGetWidth),
    ATEL_INT(Native_801b_MapPartGetHeight),
    ATEL_INT(Native_801c_MapPartAnimCount),
    ATEL_INT(Native_801d_MapPartSetFrame),
    ATEL_INT(Native_801e_MapPartAnimeFlag0On),
    ATEL_INT(Native_801f_MapPartAnimeFlag0Off),
    ATEL_INT(Native_8020_MapPartAnimOn),
    ATEL_INT(Native_8021_MapPartAnimOff),
    ATEL_INT(Native_8022_MapPartAnimMode),
    ATEL_INT(Native_8023_BgSetScrOffset),
    ATEL_FLOAT(Native_8024_BgGetScrOffsetX),
    ATEL_FLOAT(Native_8025_BgGetScrOffsetY),
    ATEL_INT(Native_8026_SceneShakeStart),
    ATEL_INT(Native_8027_SceneShakeStop),
    ATEL_INT(Native_8028_BgSetScrBank),
    ATEL_FLOAT(Native_8029_BgGetScrBank),
    ATEL_INT(Native_802a_SceneRollStart),
    ATEL_INT(Native_802b_SceneRollStop),
    ATEL_INT(Native_802c_BgLayerDrawOn),
    ATEL_INT(Native_802d_BgLayerDrawOff),
    ATEL_INT(Native_802e_MapPartAnimRate),
    ATEL_INT(Native_802f_MapPartLastFrame),
    ATEL_INT(Native_8030_MapPartSetAlpha),
    ATEL_INT(Native_8031_MapPartGetAlpha),
    ATEL_INT(Native_8032_GuideMapSetLimit),
    ATEL_FLOAT(Native_8033_GuideMapGetLimit),
    ATEL_INT(Native_8034_FpDispDebug),
    ATEL_INT(Native_8035_FpRunGroup),
    ATEL_INT(Native_8036_FpShowGroup),
    ATEL_INT(Native_8037_FogSetParams),
    ATEL_INT(Native_8038_FogSetParam0),
    ATEL_FLOAT(Native_8039_FogGetParam0),
    ATEL_INT(Native_803a_FogSetParam1),
    ATEL_FLOAT(Native_803b_FogGetParam1),
    ATEL_INT(Native_803c_FogSetParam2),
    ATEL_FLOAT(Native_803d_FogGetParam2),
    ATEL_INT(Native_803e_FogSetColor),
    ATEL_INT(Native_803f_FogSetRed),
    ATEL_INT(Native_8040_FogSetGreen),
    ATEL_INT(Native_8041_FogSetBlue),
    ATEL_INT(Native_8042_FogGetRed),
    ATEL_INT(Native_8043_FogGetGreen),
    ATEL_INT(Native_8044_FogGetBlue),
    ATEL_INT(Native_8045_BackSetColor),
    ATEL_INT(Native_8046_BackSetRed),
    ATEL_INT(Native_8047_BackSetGreen),
    ATEL_INT(Native_8048_BackSetBlue),
    ATEL_INT(Native_8049_BackGetRed),
    ATEL_INT(Native_804a_BackGetGreen),
    ATEL_INT(Native_804b_BackGetBlue),
    ATEL_INT(Native_804c_MapPartSetScale),
    ATEL_INT(Native_804d_MapPartSetScaleX),
    ATEL_INT(Native_804e_MapPartSetScaleY),
    ATEL_INT(Native_804f_MapPartScaleTo),
    ATEL_FLOAT(Native_8050_MapPartScaleX),
    ATEL_FLOAT(Native_8051_MapPartScaleY),
    ATEL_INT(Native_8052_MapPartSetPos),
    ATEL_INT(Native_8053_MapPartSetX),
    ATEL_INT(Native_8054_MapPartSetY),
    ATEL_INT(Native_8055_MapPartMoveTo),
    ATEL_FLOAT(Native_8056_MapPartPosX),
    ATEL_FLOAT(Native_8057_MapPartPosY),
    ATEL_INT(Native_8058_FpSetStickChr),
    ATEL_INT(Native_8059_FpSetStickMap),
    ATEL_INT(Native_805a_FpResetStick),
    ATEL_INT(Native_805b_FpSetStickPos),
    ATEL_INT(Native_805c_VideoAtEndSet),
    ATEL_INT(Native_805d_MapPartAnimeResetAll),
    ATEL_INT(Native_805e_GuideSetMapNo),
    ATEL_INT(Native_805f_FpFree),
    ATEL_INT(Native_8060_FpGroupForceOff),
    ATEL_INT(Native_8061_RenderSetParam),
    ATEL_INT(Native_8062_RenderParamOff),
    ATEL_INT(Native_8063_SetFieldVec4),
    ATEL_INT(Native_8064_SetFieldVec6),
    ATEL_INT(Native_8065_CheckDobj),
    ATEL_INT(Native_8066_FpStopStatus),
    ATEL_INT(Native_8067_FPm173Start),
    ATEL_INT(Native_8068_FpM173End),
    ATEL_INT(Native_8069_FpSetStickDobj),
    ATEL_INT(Native_806a_BgSetChadistEnable),
};
#endif
