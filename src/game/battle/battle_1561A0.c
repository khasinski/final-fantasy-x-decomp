/* tu_099 0x1561a0-0x1570a0: low; unk_1561A0 (config/tu_map.tsv) */
/* ATEL script functions of the camera group (0x60xx): camera priority, focus, blur and reset. They also place, link
 * and move the three screen windows, and wait for such a move. The rest starts shakes: of the camera position, of the
 * look-at point (ref) or of a whole screen. They take their arguments from the script stack and call the camera
 * module in ms_1A56F8.c; only one, a random number, uses brnd in ms_1AC0B8.c. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/assert_funcs.h"
#include "ffx/yi_map.h"

int Native_6065_camPriority(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraPriority(v1, AtelPopStackInteger(a, ctx));
    return v1;
}

int Native_607d_camBlur(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraBlurIfCurrent(v1, AtelPopStackInteger(a, ctx));
    return v1;
}

int Native_607e_camFocus(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraSetFocusEnable(v1, AtelPopStackInteger(a, ctx));
    return v1;
}

int Native_607f_camSetFocus(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    int v2;

    v1 = MsAtelGetCamera(a, 0, 0);
    v2 = AtelPopStackInteger(a, ctx);
    MsCameraSetFocus(v1, AtelPopStackInteger(a, ctx), v2);
    return v1;
}

int Native_6080_camRand(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return brnd((AtelPopStackInteger(a, ctx) & 1) | 0xE);
}

int Native_6087_refReset(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraReset(v1, 0);
    return v1;
}

int Native_6088_camReset(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraReset(v1, 1);
    return v1;
}

int Native_604e_camScrSet(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int p1;
    int p2;
    int p3;
    int p4;
    int p5;
    int p6;

    p1 = AtelPopStackInteger(a, ctx);
    p2 = AtelPopStackInteger(a, ctx);
    p3 = AtelPopStackInteger(a, ctx);
    p4 = AtelPopStackInteger(a, ctx);
    p5 = AtelPopStackInteger(a, ctx);
    p6 = AtelPopStackInteger(a, ctx);
    Cam_SetScreenCameraOn(p6, 1);
    MsSetScreenData(p6, p5, p4, p3, p2, p1, 0);
    return 0;
}

int Native_6075_camScrSetCam(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    Cam_SetScreenCameraNo(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_604f_camScrOff(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    MsSetScreenInfo(v1, 0, v1);
    return 0;
}

int Native_6050_camDrawSet(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int p1;
    int p2;
    int p3;
    int p4;
    int p5;

    p1 = AtelPopStackInteger(a, ctx);
    p2 = AtelPopStackInteger(a, ctx);
    p3 = AtelPopStackInteger(a, ctx);
    p4 = AtelPopStackInteger(a, ctx);
    p5 = AtelPopStackInteger(a, ctx);
    MsSetDrawData(p5, p4, p3, p2, p1);
    return 0;
}

int Native_6052_camScrLink(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    MsScreenLinkSet(AtelPopStackInteger(a, ctx), 0, v1);
    return 0;
}

int Native_6051_camDrawLink(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    MsScreenLinkSet(AtelPopStackInteger(a, ctx), 1, v1);
    return 0;
}

int Native_6053_camScrMove(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    MsScreenMove(AtelPopStackInteger(a, ctx), 0, v1, 1);
    return 0;
}

int Native_6054_camScrMoveCos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    MsScreenMove(AtelPopStackInteger(a, ctx), 0, v1, 3);
    return 0;
}

int Native_6055_camScrMoveAcc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int p1;
    int p2;
    int p3;
    int p4;

    p1 = AtelPopStackInteger(a, ctx);
    p2 = AtelPopStackInteger(a, ctx);
    p3 = AtelPopStackInteger(a, ctx);
    p4 = AtelPopStackInteger(a, ctx);
    MsScreenMoveAcc(p4, 0, p3, p2, p1);
    return 0;
}

int Native_6056_camDrawMove(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    MsScreenMove(AtelPopStackInteger(a, ctx), 1, v1, 1);
    return 0;
}

int Native_6057_camDrawMoveCos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    MsScreenMove(AtelPopStackInteger(a, ctx), 1, v1, 3);
    return 0;
}

int Native_6058_camDrawMoveAcc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int p1;
    int p2;
    int p3;
    int p4;

    p1 = AtelPopStackInteger(a, ctx);
    p2 = AtelPopStackInteger(a, ctx);
    p3 = AtelPopStackInteger(a, ctx);
    p4 = AtelPopStackInteger(a, ctx);
    MsScreenMoveAcc(p4, 1, p3, p2, p1);
    return 0;
}

int Native_6079_camScrResetMove(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsScreenMoveReset(AtelPopStackInteger(a, ctx), 0);
    return 0;
}

int Native_607a_camDrawResetMove(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsScreenMoveReset(AtelPopStackInteger(a, ctx), 1);
    return 0;
}

void Native_607c_camDrawWait(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    AtelGetBattleIdAdrs2(a);
    op->battleMessage.screen = AtelPopStackInteger(a, ctx);
}

int Native_607c_camDrawWait_Poll(Actor *a, AtelOpState *op)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (MsScreenMoveCheck(op->battleMessage.screen, 1)) {
        r = 0;
    }
    return r;
}

void Native_607b_camScrWait(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    AtelGetBattleIdAdrs2(a);
    op->battleMessage.screen = AtelPopStackInteger(a, ctx);
}

int Native_607b_camScrWait_Poll(Actor *a, AtelOpState *op)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (MsScreenMoveCheck(op->battleMessage.screen, 0)) {
        r = 0;
    }
    return r;
}

int MsAtelCameraShake(Actor *a, AtelOpState *op, ScriptCtx *ctx, int d, int e)
{
    int h = MsAtelGetCamera(a, 0, 0);
    int v1 = AtelPopStackInteger(a, ctx);
    int v2 = AtelPopStackInteger(a, ctx);
    int v3 = AtelPopStackInteger(a, ctx);
    float f = AtelPopStackFloat(a, ctx);

    MsCameraShake(h, d, AtelPopStackInteger(a, ctx), e, f, v3, v2, v1);
    return h;
}

int Native_605c_refSetShake(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 0, 1);
}

int Native_605d_camSetShake(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 1, 1);
}

int Native_6066_refSetShakeB(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 0, 2);
}

int Native_6067_camSetShakeB(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 1, 2);
}

int Native_6069_refSetShake2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 0, 3);
}

int Native_606a_camSetShake2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 1, 3);
}

int Native_606c_refSetShake2B(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 0, 4);
}

int Native_606d_camSetShake2B(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 1, 4);
}

int Native_606f_refSetShake3(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 0, 5);
}

int Native_6070_camSetShake3(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 1, 5);
}

int Native_6072_refSetShake3B(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 0, 6);
}

int Native_6073_camSetShake3B(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 1, 6);
}

int Native_6081_refSetShake4(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 0, 7);
}

int Native_6082_camSetShake4(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 1, 7);
}

int Native_6083_refSetShake5(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 0, 8);
}

int Native_6084_camSetShake5(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraShake(a, op, ctx, 1, 8);
}

int MsAtelScreenShake(Actor *a, AtelOpState *op, ScriptCtx *ctx, int d)
{
    int v1 = AtelPopStackInteger(a, ctx);
    int v2 = AtelPopStackInteger(a, ctx);
    int v3 = AtelPopStackInteger(a, ctx);
    float f = AtelPopStackFloat(a, ctx);
    int v5 = AtelPopStackInteger(a, ctx);

    MsScreenShake(AtelPopStackInteger(a, ctx), v5, d, f, v3, v2, v1);
    return 0;
}

int Native_605e_camSetScreenShake(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelScreenShake(a, op, ctx, 1);
    return 0;
}

int Native_6068_camSetScreenShakeB(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelScreenShake(a, op, ctx, 2);
    return 0;
}

int Native_606b_camSetScreenShake2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelScreenShake(a, op, ctx, 3);
    return 0;
}

int Native_606e_camSetScreenShake2B(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelScreenShake(a, op, ctx, 4);
    return 0;
}

int Native_6071_camSetScreenShake3(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelScreenShake(a, op, ctx, 5);
    return 0;
}

int Native_6074_camSetScreenShake3B(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelScreenShake(a, op, ctx, 6);
    return 0;
}

#ifndef FFX_BTL_LEGACY
int Native_6089_ScreenShakeKind9(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1 = AtelPopStackInteger(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);
    int v3 = AtelPopStackInteger(a, ctx);
    float f4 = AtelPopStackFloat(a, ctx);
    int v5 = AtelPopStackInteger(a, ctx);
    int v6 = AtelPopStackInteger(a, ctx);
    int v7 = AtelPopStackInteger(a, ctx);

    MsScreenShake2(AtelPopStackInteger(a, ctx), v7, 9, v6, v5, f4, v3, f2, v1);
    return 0;
}
#endif
