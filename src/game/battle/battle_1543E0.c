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
