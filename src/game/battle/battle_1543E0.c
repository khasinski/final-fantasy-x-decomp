/* tu_097 0x1543e0-0x155930: low; unk_1543E0 (config/tu_map.tsv) */
/* Camera natives of the Atel scripts (function table 6). Most of them work on one of the two points of a script
 * camera: cam is the camera position (index 1), ref the point it looks at (index 0). They set or read the point, move
 * it over a number of frames, add filters or inertia, or wait for the end of the move. Others set the roll and screen
 * depth or switch the camera off and on. The work is done by the battle camera module ms_1A56F8.c. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

void MsAtelCameraRect(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float v[3];

    v[2] = AtelPopStackFloat(a, ctx);
    v[1] = AtelPopStackFloat(a, ctx);
    v[0] = AtelPopStackFloat(a, ctx);
    MsCameraSetRect(h, which, v);
}

void Atel_CamGetVars(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    Actor *actor = a;
    ScriptCtx *sc = ctx;
    float *z = AtelGetRealVarAdrs(actor, AtelPopStackInteger(actor, sc));
    float *y = AtelGetRealVarAdrs(actor, AtelPopStackInteger(actor, sc));
    float *x = AtelGetRealVarAdrs(actor, AtelPopStackInteger(actor, sc));

    Cam_GetPos(MsAtelGetCamera(a, 0, 0), which, x, y, z);
}

void Atel_CamGetRefVars(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    Actor *actor = a;
    ScriptCtx *sc = ctx;
    float *z = AtelGetRealVarAdrs(actor, AtelPopStackInteger(actor, sc));
    float *y = AtelGetRealVarAdrs(actor, AtelPopStackInteger(actor, sc));
    float *x = AtelGetRealVarAdrs(actor, AtelPopStackInteger(actor, sc));

    Cam_GetRefPos(MsAtelGetCamera(a, 0, 0), which, x, y, z);
}

void MsAtelCameraPolar(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);

    y = y * 3.1415927f / 180.0f;
    x = x * 3.1415927f / 180.0f;
    if (mode == 0) {
        Cam_SetPolar(h, which, x, y, z);
    } else {
        Cam_AddPolar(h, which, x, y, z);
    }
}

void MsAtelCameraEyeAddArea(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float f6 = AtelPopStackFloat(a, ctx);
    float f5 = AtelPopStackFloat(a, ctx);
    float f4 = AtelPopStackFloat(a, ctx);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);
    float f1 = AtelPopStackFloat(a, ctx);

    if (mode < 0) {
        MsCameraSetAimPolar(h, which, f1, f2, f3 * 3.1415927f / 180.0f, f4, f5, f6);
    } else {
        MsCameraSetAimPolar2(h, which, mode, f1, f2, f3, f4, f5, f6);
    }
}

void MsAtelCameraFocus(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float v[3];
    int n1;

    v[0] = 0.0f;
    v[1] = AtelPopStackFloat(a, ctx);
    v[2] = 0.0f;
    n1 = AtelPopStackInteger(a, ctx);
    MsCameraSetAct(h, which, AtelPopStackInteger(a, ctx), n1, v);
}

void MsAtelCameraYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float f4 = AtelPopStackFloat(a, ctx);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f;
    float f1 = AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f;

    MsCameraSetAtelYaw(h, which, f1, f2, f3, f4);
}

void MsAtelCameraLineFilter(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float f5 = AtelPopStackFloat(a, ctx);
    float f4 = AtelPopStackFloat(a, ctx);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);

    MsCameraAddLineFilter(h, which, mode, AtelPopStackFloat(a, ctx), f2, f3, f4, f5);
}

void MsAtelCameraYFilter(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);

    MsCameraAddYFilter(h, which, mode, AtelPopStackFloat(a, ctx), f2, f3);
}

void MsAtelCameraMoveFrame(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode, int total)
{
    int h = MsAtelGetCamera(a, 0, 0);

    MsCameraSetMoveFrame(h, which, mode, AtelPopStackInteger(a, ctx), total);
}

void MsAtelCameraMoveAcc(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    int h = MsAtelGetCamera(a, 0, 0);
    int n4 = AtelPopStackInteger(a, ctx);
    int n3 = AtelPopStackInteger(a, ctx);
    int n2 = AtelPopStackInteger(a, ctx);

    MsCameraSetMoveAcc(h, which, mode, AtelPopStackInteger(a, ctx), n2, n3, n4);
}

void MsAtelCameraMoveDivide(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float f4 = AtelPopStackFloat(a, ctx);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);

    MsCameraSetMoveDivide(h, which, AtelPopStackFloat(a, ctx), f2, f3, f4);
}

void MsAtelCameraDirVector(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);

    MsCameraSetDirVector(h, which, AtelPopStackFloat(a, ctx), f2, f3);
}

int Native_6000_camSleep(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), 0, 0);
    MsCameraSleep(v1, 1);
    return v1;
}

int Native_6001_camWakeUp(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), 0, 0);
    MsCameraSleep(v1, 0);
    return v1;
}

int Native_6076_camFreeBattle(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    MsBattleCameraFree();
    return 0;
}

int Native_603a_camSetRoll(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = MsAtelGetCamera(a, 0, 0);

    MsCameraSetRoll(h, AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f);
    return h;
}

int Native_603b_camSetScrDpt(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraSetScrDpt(v1, AtelPopStackFloat(a, ctx));
    return v1;
}

float Native_6077_camGetRoll_ResultF(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsNearRag(0.0f, MsCameraGetRollNow()) * 180.0f / 3.1415927f;
}

float Native_6078_camGetScrDpt(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsCameraGetScrDpt();
}

int Native_6002_camSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraRect(a, op, ctx, 1);
    return 0;
}

int Native_6003_camGetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_CamGetVars(a, op, ctx, 1);
    return 0;
}

int Native_6085_camGetRealPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_CamGetRefVars(a, op, ctx, 1);
    return 0;
}

int Native_6004_camSetPolar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraPolar(a, op, ctx, 1, 0);
    return 0;
}

int Native_6005_camSetPolarOffset(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraPolar(a, op, ctx, 1, -1);
    return 0;
}

int Native_6006_camSetHypot(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraEyeAddArea(a, op, ctx, 1, -1);
    return 0;
}

int Native_6007_camSetHypot2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraEyeAddArea(a, op, ctx, 1, 0);
    return 0;
}

int Native_6008_camSetHypot3(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraEyeAddArea(a, op, ctx, 1, 1);
    return 0;
}

int Native_6009_camSetAct(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraFocus(a, op, ctx, 1);
    return 0;
}

int Native_603c_camSetAct2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraYaw(a, op, ctx, 1);
    return 0;
}

int Native_600a_camSetFilter(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraLineFilter(a, op, ctx, 1, 0);
    return 0;
}

int Native_600b_camSetFilter2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraLineFilter(a, op, ctx, 1, 1);
    return 0;
}

int Native_600c_camSetFilterY(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraYFilter(a, op, ctx, 1, 0);
    return 0;
}

int Native_600d_camSetFilterY2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraYFilter(a, op, ctx, 1, 1);
    return 0;
}

int Native_600f_camResetFilter(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraResetFilter(v1, 1);
    return v1;
}

int Native_600e_camSleepFilter(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = MsAtelGetCamera(a, 0, 0);

    MsCameraSleepFilter(h, 1, AtelPopStackInteger(a, ctx) & 1);
    return h;
}

int Native_6010_camMove(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 1, 0, 1);
    return 0;
}

int Native_6011_camMovePolar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 1, 1, 1);
    return 0;
}

int Native_6012_camMoveCos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 1, 0, 3);
    return 0;
}

int Native_6013_camMovePolarCos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 1, 1, 3);
    return 0;
}

int Native_6014_camMoveAcc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveAcc(a, op, ctx, 1, 0);
    return 0;
}

int Native_6015_camMovePolarAcc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveAcc(a, op, ctx, 1, 1);
    return 0;
}

int Native_6017_camSetInertia(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveDivide(a, op, ctx, 1);
    return 0;
}

int Native_6018_camSetDirVector(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraDirVector(a, op, ctx, 1);
    return 0;
}

int Native_6019_camResetDirVector(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraResetDirVector(v1, 1);
    return v1;
}

int Native_6016_camResetMove(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraResetMove(v1, 1);
    return v1;
}

int Native_601a_camWait(Actor *a, AtelOpState *op)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (Cam_IsMoving(MsAtelGetCamera(a, 0, 0), 1)) {
        r = 0;
    }
    return r;
}

int Native_601b_camCheck(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Cam_IsMoving(MsAtelGetCamera(a, 0, 0), 1);
}

int Native_6020_refSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraRect(a, op, ctx, 0);
    return 0;
}

int Native_6021_refGetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_CamGetVars(a, op, ctx, 0);
    return 0;
}

int Native_6086_refGetRealPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_CamGetRefVars(a, op, ctx, 0);
    return 0;
}

int Native_6022_refSetPolar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraPolar(a, op, ctx, 0, 0);
    return 0;
}

int Native_6023_refSetPolarOffset(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraPolar(a, op, ctx, 0, -1);
    return 0;
}

int Native_6024_refSetHypot(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraEyeAddArea(a, op, ctx, 0, -1);
    return 0;
}

int Native_6025_refSetHypot2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraEyeAddArea(a, op, ctx, 0, 0);
    return 0;
}

int Native_6026_refSetHypot3(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraEyeAddArea(a, op, ctx, 0, 1);
    return 0;
}

int Native_6027_refSetAct(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraFocus(a, op, ctx, 0);
    return 0;
}

int Native_603d_refSetAct2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraYaw(a, op, ctx, 0);
    return 0;
}

int Native_6028_refSetFilter(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraLineFilter(a, op, ctx, 0, 0);
    return 0;
}

int Native_6029_refSetFilter2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraLineFilter(a, op, ctx, 0, 1);
    return 0;
}

int Native_602a_refSetFilterY(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraYFilter(a, op, ctx, 0, 0);
    return 0;
}

int Native_602b_refSetFilterY2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraYFilter(a, op, ctx, 0, 1);
    return 0;
}

int Native_602d_refResetFilter(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraResetFilter(v1, 0);
    return v1;
}

int Native_602c_refSleepFilter(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = MsAtelGetCamera(a, 0, 0);

    MsCameraSleepFilter(h, 0, AtelPopStackInteger(a, ctx) & 1);
    return h;
}

int Native_602e_refMove(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 0, 0, 1);
    return 0;
}

int Native_602f_refMovePolar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 0, 1, 1);
    return 0;
}

int Native_6030_refMoveCos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 0, 0, 3);
    return 0;
}

int Native_6031_refMovePolarCos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 0, 1, 3);
    return 0;
}

int Native_6032_refMoveAcc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveAcc(a, op, ctx, 0, 0);
    return 0;
}

int Native_6033_refMovePolarAcc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveAcc(a, op, ctx, 0, 1);
    return 0;
}

int Native_6035_refSetInertia(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveDivide(a, op, ctx, 0);
    return 0;
}

int Native_6036_refSetDirVector(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraDirVector(a, op, ctx, 0);
    return 0;
}

#ifndef FFX_PARTIAL_EE
#include "../atel/native_table.h"

extern AtelIntHandler Native_601c_camSetDataPoint, Native_601d_camSetDataPointHypot;
extern AtelIntHandler Native_601e_camSetDataPoint2, Native_601f_camSetDataPointHypot2;
extern int Native_6038_refWait(Actor *, AtelOpState *);
extern AtelIntHandler Native_6040_camSetBtlPolar, Native_6041_refSetBtlPolar, Native_6042_refMoveStat, Native_6043_camMoveStat;
extern AtelIntHandler Native_6044_camSetBtlPolar2, Native_6045_refSetBtlPolar2;
extern AtelIntHandler Native_604c_camSetChrPolar, Native_604d_camSetChrPolar2, Native_604e_camScrSet;
extern AtelIntHandler Native_6050_camDrawSet, Native_6055_camScrMoveAcc, Native_6058_camDrawMoveAcc;
extern AtelIntHandler Native_605a_refSetSplineFilter2;
extern int Native_6062_refWaitShake(Actor *, AtelOpState *), Native_6063_camWaitShake(Actor *, AtelOpState *);
extern void Native_6064_camWaitScreenShake(Actor *, AtelOpState *, ScriptCtx *);
extern int Native_6064_camWaitScreenShake_Poll(Actor *, AtelOpState *);
extern void Native_607b_camScrWait(Actor *, AtelOpState *, ScriptCtx *);
extern int Native_607b_camScrWait_Poll(Actor *, AtelOpState *);
extern void Native_607c_camDrawWait(Actor *, AtelOpState *, ScriptCtx *);
extern int Native_607c_camDrawWait_Poll(Actor *, AtelOpState *);
extern AtelIntHandler Native_6080_camRand, Native_6089_ScreenShakeKind9;

AtelOperation g_AtelNativeTableId6[138] __attribute__((section(".data.atel6"))) = {
    ATEL_INT(Native_6000_camSleep),
    ATEL_INT(Native_6001_camWakeUp),
    ATEL_INT(Native_6002_camSetPos),
    ATEL_INT(Native_6003_camGetPos),
    ATEL_INT(Native_6004_camSetPolar),
    ATEL_INT(Native_6005_camSetPolarOffset),
    ATEL_INT(Native_6006_camSetHypot),
    ATEL_INT(Native_6007_camSetHypot2),
    ATEL_INT(Native_6008_camSetHypot3),
    ATEL_INT(Native_6009_camSetAct),
    ATEL_INT(Native_600a_camSetFilter),
    ATEL_INT(Native_600b_camSetFilter2),
    ATEL_INT(Native_600c_camSetFilterY),
    ATEL_INT(Native_600d_camSetFilterY2),
    ATEL_INT(Native_600e_camSleepFilter),
    ATEL_INT(Native_600f_camResetFilter),
    ATEL_INT(Native_6010_camMove),
    ATEL_INT(Native_6011_camMovePolar),
    ATEL_INT(Native_6012_camMoveCos),
    ATEL_INT(Native_6013_camMovePolarCos),
    ATEL_INT(Native_6014_camMoveAcc),
    ATEL_INT(Native_6015_camMovePolarAcc),
    ATEL_INT(Native_6016_camResetMove),
    ATEL_INT(Native_6017_camSetInertia),
    ATEL_INT(Native_6018_camSetDirVector),
    ATEL_INT(Native_6019_camResetDirVector),
    { 0, Native_601a_camWait, 0, 0 },
    ATEL_INT(Native_601b_camCheck),
    ATEL_INT(Native_601c_camSetDataPoint),
    ATEL_INT(Native_601d_camSetDataPointHypot),
    ATEL_INT(Native_601e_camSetDataPoint2),
    ATEL_INT(Native_601f_camSetDataPointHypot2),
    ATEL_INT(Native_6020_refSetPos),
    ATEL_INT(Native_6021_refGetPos),
    ATEL_INT(Native_6022_refSetPolar),
    ATEL_INT(Native_6023_refSetPolarOffset),
    ATEL_INT(Native_6024_refSetHypot),
    ATEL_INT(Native_6025_refSetHypot2),
    ATEL_INT(Native_6026_refSetHypot3),
    ATEL_INT(Native_6027_refSetAct),
    ATEL_INT(Native_6028_refSetFilter),
    ATEL_INT(Native_6029_refSetFilter2),
    ATEL_INT(Native_602a_refSetFilterY),
    ATEL_INT(Native_602b_refSetFilterY2),
    ATEL_INT(Native_602c_refSleepFilter),
    ATEL_INT(Native_602d_refResetFilter),
    ATEL_INT(Native_602e_refMove),
    ATEL_INT(Native_602f_refMovePolar),
    ATEL_INT(Native_6030_refMoveCos),
    ATEL_INT(Native_6031_refMovePolarCos),
    ATEL_INT(Native_6032_refMoveAcc),
    ATEL_INT(Native_6033_refMovePolarAcc),
    ATEL_INT(Native_6034_refResetMove),
    ATEL_INT(Native_6035_refSetInertia),
    ATEL_INT(Native_6036_refSetDirVector),
    ATEL_INT(Native_6037_refResetDirVector),
    { 0, Native_6038_refWait, 0, 0 },
    ATEL_INT(Native_6039_refCheck),
    ATEL_INT(Native_603a_camSetRoll),
    ATEL_INT(Native_603b_camSetScrDpt),
    ATEL_INT(Native_603c_camSetAct2),
    ATEL_INT(Native_603d_refSetAct2),
    ATEL_INT(Native_603e_camSetBtl),
    ATEL_INT(Native_603f_refSetBtl),
    ATEL_INT(Native_6040_camSetBtlPolar),
    ATEL_INT(Native_6041_refSetBtlPolar),
    ATEL_INT(Native_6042_refMoveStat),
    ATEL_INT(Native_6043_camMoveStat),
    ATEL_INT(Native_6044_camSetBtlPolar2),
    ATEL_INT(Native_6045_refSetBtlPolar2),
    ATEL_INT(Native_6046_camSetSpline),
    ATEL_INT(Native_6047_refSetSpline),
    ATEL_INT(Native_6048_camStartSpline),
    ATEL_INT(Native_6049_camRegSpline),
    ATEL_INT(Native_604a_refStartSpline),
    ATEL_INT(Native_604b_refRegSpline),
    ATEL_INT(Native_604c_camSetChrPolar),
    ATEL_INT(Native_604d_camSetChrPolar2),
    ATEL_INT(Native_604e_camScrSet),
    ATEL_INT(Native_604f_camScrOff),
    ATEL_INT(Native_6050_camDrawSet),
    ATEL_INT(Native_6051_camDrawLink),
    ATEL_INT(Native_6052_camScrLink),
    ATEL_INT(Native_6053_camScrMove),
    ATEL_INT(Native_6054_camScrMoveCos),
    ATEL_INT(Native_6055_camScrMoveAcc),
    ATEL_INT(Native_6056_camDrawMove),
    ATEL_INT(Native_6057_camDrawMoveCos),
    ATEL_INT(Native_6058_camDrawMoveAcc),
    ATEL_INT(Native_6059_refSetSplineFilter),
    ATEL_INT(Native_605a_refSetSplineFilter2),
    ATEL_INT(Native_605b_camSetSpline2),
    ATEL_INT(Native_605c_refSetShake),
    ATEL_INT(Native_605d_camSetShake),
    ATEL_INT(Native_605e_camSetScreenShake),
    ATEL_INT(Native_605f_refResetShake),
    ATEL_INT(Native_6060_camResetShake),
    ATEL_INT(Native_6061_camResetScreenShake),
    { 0, Native_6062_refWaitShake, 0, 0 },
    { 0, Native_6063_camWaitShake, 0, 0 },
    ATEL_WAIT(Native_6064_camWaitScreenShake),
    ATEL_INT(Native_6065_camPriority),
    ATEL_INT(Native_6066_refSetShakeB),
    ATEL_INT(Native_6067_camSetShakeB),
    ATEL_INT(Native_6068_camSetScreenShakeB),
    ATEL_INT(Native_6069_refSetShake2),
    ATEL_INT(Native_606a_camSetShake2),
    ATEL_INT(Native_606b_camSetScreenShake2),
    ATEL_INT(Native_606c_refSetShake2B),
    ATEL_INT(Native_606d_camSetShake2B),
    ATEL_INT(Native_606e_camSetScreenShake2B),
    ATEL_INT(Native_606f_refSetShake3),
    ATEL_INT(Native_6070_camSetShake3),
    ATEL_INT(Native_6071_camSetScreenShake3),
    ATEL_INT(Native_6072_refSetShake3B),
    ATEL_INT(Native_6073_camSetShake3B),
    ATEL_INT(Native_6074_camSetScreenShake3B),
    ATEL_INT(Native_6075_camScrSetCam),
    ATEL_INT(Native_6076_camFreeBattle),
    ATEL_FLOAT(Native_6077_camGetRoll_ResultF),
    ATEL_FLOAT(Native_6078_camGetScrDpt),
    ATEL_INT(Native_6079_camScrResetMove),
    ATEL_INT(Native_607a_camDrawResetMove),
    ATEL_WAIT(Native_607b_camScrWait),
    ATEL_WAIT(Native_607c_camDrawWait),
    ATEL_INT(Native_607d_camBlur),
    ATEL_INT(Native_607e_camFocus),
    ATEL_INT(Native_607f_camSetFocus),
    ATEL_INT(Native_6080_camRand),
    ATEL_INT(Native_6081_refSetShake4),
    ATEL_INT(Native_6082_camSetShake4),
    ATEL_INT(Native_6083_refSetShake5),
    ATEL_INT(Native_6084_camSetShake5),
    ATEL_INT(Native_6085_camGetRealPos),
    ATEL_INT(Native_6086_refGetRealPos),
    ATEL_INT(Native_6087_refReset),
    ATEL_INT(Native_6088_camReset),
    ATEL_INT(Native_6089_ScreenShakeKind9),
};
#endif
