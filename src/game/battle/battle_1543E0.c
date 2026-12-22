/* tu_097 0x1543e0-0x155930: low; unk_1543E0 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

void func_001543E0(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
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

void func_00154B08(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);

    func_001A8B38(h, which, mode, AtelPopStackFloat(a, ctx), f2, f3);
}

void MsAtelCameraMoveFrame(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode, int total)
{
    int h = MsAtelGetCamera(a, 0, 0);

    func_001A9550(h, which, mode, AtelPopStackInteger(a, ctx), total);
}

void MsAtelCameraMoveAcc(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    int h = MsAtelGetCamera(a, 0, 0);
    int n4 = AtelPopStackInteger(a, ctx);
    int n3 = AtelPopStackInteger(a, ctx);
    int n2 = AtelPopStackInteger(a, ctx);

    func_001A96A8(h, which, mode, AtelPopStackInteger(a, ctx), n2, n3, n4);
}

void MsAtelCameraMoveDivide(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float f4 = AtelPopStackFloat(a, ctx);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);

    func_001A9860(h, which, AtelPopStackFloat(a, ctx), f2, f3, f4);
}

void MsAtelCameraDirVector(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);

    MsCameraSetDirVector(h, which, AtelPopStackFloat(a, ctx), f2, f3);
}

int Native_6000_CamSuspend(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), 0, 0);
    MsCameraSleep(v1, 1);
    return v1;
}

int Native_6001_CamResume(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), 0, 0);
    MsCameraSleep(v1, 0);
    return v1;
}

int Native_6076_CamFreeAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    MsBattleCameraFree();
    return 0;
}

int Native_603a_CamSetRoll(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = MsAtelGetCamera(a, 0, 0);

    MsCameraSetRoll(h, AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f);
    return h;
}

int Native_603b_CamSetScreenDepth(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraSetScrDpt(v1, AtelPopStackFloat(a, ctx));
    return v1;
}

float Native_6077_CamGetRoll_ResultF(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsNearRag(0.0f, MsCameraGetRollNow()) * 180.0f / 3.1415927f;
}

float Native_6078_CamGetScreenDepth(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsCameraGetScrDpt();
}

int Native_6002_CamSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001543E0(a, op, ctx, 1);
    return 0;
}

int Native_6003_CamGetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_CamGetVars(a, op, ctx, 1);
    return 0;
}

int Native_6085_CamGetEyeVars(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_CamGetRefVars(a, op, ctx, 1);
    return 0;
}

int Native_6004_CamSetPolar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraPolar(a, op, ctx, 1, 0);
    return 0;
}

int Native_6005_CamSetPolar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraPolar(a, op, ctx, 1, -1);
    return 0;
}

int Native_6006_CamEyeAddArea(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraEyeAddArea(a, op, ctx, 1, -1);
    return 0;
}

int Native_6007_CamEyeAddArea(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraEyeAddArea(a, op, ctx, 1, 0);
    return 0;
}

int Native_6008_CamEyeAddArea(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraEyeAddArea(a, op, ctx, 1, 1);
    return 0;
}

int Native_6009_CamSetTarget(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraFocus(a, op, ctx, 1);
    return 0;
}

int Native_603c_CamSetYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraYaw(a, op, ctx, 1);
    return 0;
}

int Native_600a_CamLineFilter(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraLineFilter(a, op, ctx, 1, 0);
    return 0;
}

int Native_600b_CamAddLineArea(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraLineFilter(a, op, ctx, 1, 1);
    return 0;
}

int Native_600c_CamEyeAddCircleArea(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154B08(a, op, ctx, 1, 0);
    return 0;
}

int Native_600d_CamAddCircleArea(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154B08(a, op, ctx, 1, 1);
    return 0;
}

int Native_600f_CamClearAreas(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraResetFilter(v1, 1);
    return v1;
}

int func_001552C8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = MsAtelGetCamera(a, 0, 0);

    func_001A8DA0(h, 1, AtelPopStackInteger(a, ctx) & 1);
    return h;
}

int Native_6010_CamMove(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 1, 0, 1);
    return 0;
}

int func_00155358(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 1, 1, 1);
    return 0;
}

int func_00155380(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 1, 0, 3);
    return 0;
}

int Native_6013_CamEyeMoveFrame(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 1, 1, 3);
    return 0;
}

int Native_6014_CamMoveEased(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveAcc(a, op, ctx, 1, 0);
    return 0;
}

int Native_6015_CamMoveEased(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveAcc(a, op, ctx, 1, 1);
    return 0;
}

int Native_6017_CamMoveDivide(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveDivide(a, op, ctx, 1);
    return 0;
}

int Native_6018_CamSetDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraDirVector(a, op, ctx, 1);
    return 0;
}

int Native_6019_CamResetDirVector(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraResetDirVector(v1, 1);
    return v1;
}

int Native_6016_CamMoveFinish(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraResetMove(v1, 1);
    return v1;
}

int Native_601a_CamWait(Actor *a, AtelOpState *op)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (Cam_IsMoving(MsAtelGetCamera(a, 0, 0), 1)) {
        r = 0;
    }
    return r;
}

int Native_601b_CamIsMoving(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Cam_IsMoving(MsAtelGetCamera(a, 0, 0), 1);
}

int Native_6020_CamRefSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001543E0(a, op, ctx, 0);
    return 0;
}

int Native_6021_CamRefGetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_CamGetVars(a, op, ctx, 0);
    return 0;
}

int Native_6086_CamGetRefVars(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_CamGetRefVars(a, op, ctx, 0);
    return 0;
}

int Native_6022_CamRefSetPolar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraPolar(a, op, ctx, 0, 0);
    return 0;
}

int Native_6023_CamRefAddPolar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraPolar(a, op, ctx, 0, -1);
    return 0;
}

int Native_6024_CamEyeAddAreaMinus1(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraEyeAddArea(a, op, ctx, 0, -1);
    return 0;
}

int Native_6025_CamEyeAddArea0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraEyeAddArea(a, op, ctx, 0, 0);
    return 0;
}

int Native_6026_CamEyeAddArea1(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraEyeAddArea(a, op, ctx, 0, 1);
    return 0;
}

int Native_6027_CamRefSetTarget(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraFocus(a, op, ctx, 0);
    return 0;
}

int Native_603d_CamRefSetYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraYaw(a, op, ctx, 0);
    return 0;
}

int Native_6028_CamRefAddLineArea(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraLineFilter(a, op, ctx, 0, 0);
    return 0;
}

int Native_6029_CamRefAddLineArea(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraLineFilter(a, op, ctx, 0, 1);
    return 0;
}

int Native_602a_CamRefAddCircleArea(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154B08(a, op, ctx, 0, 0);
    return 0;
}

int Native_602b_CamRefAddCircleArea(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154B08(a, op, ctx, 0, 1);
    return 0;
}

int Native_602d_CamRefClearAreas(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraResetFilter(v1, 0);
    return v1;
}

int func_00155798(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = MsAtelGetCamera(a, 0, 0);

    func_001A8DA0(h, 0, AtelPopStackInteger(a, ctx) & 1);
    return h;
}

int Native_602e_CamFocusTimeLinear(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 0, 0, 1);
    return 0;
}

int Native_602f_CamRefMoveFrame(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 0, 1, 1);
    return 0;
}

int func_00155850(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 0, 0, 3);
    return 0;
}

int Native_6031_CamRefMoveFrame3(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveFrame(a, op, ctx, 0, 1, 3);
    return 0;
}

int Native_6032_CamFocusTimeEase(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveAcc(a, op, ctx, 0, 0);
    return 0;
}

int Native_6033_CamRefMoveAcc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveAcc(a, op, ctx, 0, 1);
    return 0;
}

int Native_6035_CamRefMoveDivide(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraMoveDivide(a, op, ctx, 0);
    return 0;
}

int Native_6036_CamRefSetDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraDirVector(a, op, ctx, 0);
    return 0;
}
