/* tu_098 0x155930-0x1561a0: low; unk_155930 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

int Native_6037_CamRefResetDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraResetDirVector(v1, 0);
    return v1;
}

int Native_6034_CamFocusCut(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsCameraResetMove(v1, 0);
    return v1;
}

int Native_6038_CamFocusWait(Actor *a, AtelOpState *op)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (Cam_IsMoving(MsAtelGetCamera(a, 0, 0), 0)) {
        r = 0;
    }
    return r;
}

int Native_6039_CamFocusIsMoving(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Cam_IsMoving(MsAtelGetCamera(a, 0, 0), 0);
}

int Native_601c_CamSetFocusList(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float r = AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f;

    MsCameraSetFocusList(h, 1, 1, AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)), r);
    return h;
}

int Native_601e_CamSetFocusList(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float r = AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f;

    MsCameraSetFocusList(h, 1, 0, AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)), r);
    return h;
}

int Native_601d_CamSetTargetPolar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float r = AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f;

    MsCameraSetTargetPolar(h, 1, 1, AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)), r, y, z);
    return h;
}

int Native_601f_CamSetTargetPolar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = MsAtelGetCamera(a, 0, 0);
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float r = AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f;

    MsCameraSetTargetPolar(h, 1, 0, AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)), r, y, z);
    return h;
}

int Native_6042_CamRefMoveStat(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = MsAtelGetCamera(a, 0, 0);

    MsCameraSetFadeSkipMask(h, 0, AtelPopStackInteger(a, ctx) ^ 0xFFFF);
    return h;
}

int func_00155DB8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = MsAtelGetCamera(a, 0, 0);

    MsCameraSetFadeSkipMask(h, 1, AtelPopStackInteger(a, ctx) ^ 0xFFFF);
    return h;
}

int MsAtelCameraSetBtl(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    u8 *id = AtelGetBattleIdAdrs2(a);
    int h = MsAtelGetCamera(a, 2, 0);
    float scale = AtelPopStackFloat(a, ctx) / 100.0f;
    int n1 = AtelPopStackInteger(a, ctx);
    int n2 = AtelPopStackInteger(a, ctx);

    MsCameraSetBtl(h, which, *id, 0, n2, n1, scale, 0.0f, 0.0f, 0.0f);
    return h;
}

int MsAtelCameraSetBtlPc(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    u8 *id = AtelGetBattleIdAdrs2(a);
    int h = MsAtelGetCamera(a, 2, 0);
    float w = AtelPopStackFloat(a, ctx) / 100.0f;
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx) / 100.0f;
    int n1 = AtelPopStackInteger(a, ctx);
    int n2 = AtelPopStackInteger(a, ctx);

    z = z * 3.1415927f / 180.0f;
    y = y * 3.1415927f / 180.0f;
    MsCameraSetBtl(h, which, *id, mode, n2, n1, x, y, z, w);
    return h;
}

int Native_603e_CamSetBtl(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraSetBtl(a, op, ctx, 1);
    return 0;
}

int Native_603f_CamRefSetBtl(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraSetBtl(a, op, ctx, 0);
    return 0;
}

int Native_6040_CamEyeOrbitScaled(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraSetBtlPc(a, op, ctx, 1, 1);
    return 0;
}

int Native_6041_CamFocusOrbitScaled(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraSetBtlPc(a, op, ctx, 0, 1);
    return 0;
}

int Native_6044_CamEyeOrbit(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraSetBtlPc(a, op, ctx, 1, 2);
    return 0;
}

int Native_6045_CamFocusOrbit(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraSetBtlPc(a, op, ctx, 0, 2);
    return 0;
}

int Native_604c_CamEyeSetBtlPc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraSetBtlPc(a, op, ctx, 1, 3);
    return 0;
}

int Native_604d_CamEyeOrbit(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsAtelCameraSetBtlPc(a, op, ctx, 1, 4);
    return 0;
}
