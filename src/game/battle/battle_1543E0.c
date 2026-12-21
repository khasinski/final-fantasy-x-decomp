/* tu_097 0x1543e0-0x155930: low; unk_1543E0 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

void func_001543E0(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = func_00154218(a, 0, 0);
    float v[3];

    v[2] = AtelPopStackFloat(a, ctx);
    v[1] = AtelPopStackFloat(a, ctx);
    v[0] = AtelPopStackFloat(a, ctx);
    MsCameraSetRect(h, which, v);
}

void func_00154470(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    Actor *actor = a;
    ScriptCtx *sc = ctx;
    float *z = AtelGetRealVarAdrs(actor, AtelPopStackInteger(actor, sc));
    float *y = AtelGetRealVarAdrs(actor, AtelPopStackInteger(actor, sc));
    float *x = AtelGetRealVarAdrs(actor, AtelPopStackInteger(actor, sc));

    func_001A9EF0(func_00154218(a, 0, 0), which, x, y, z);
}

void func_00154530(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    Actor *actor = a;
    ScriptCtx *sc = ctx;
    float *z = AtelGetRealVarAdrs(actor, AtelPopStackInteger(actor, sc));
    float *y = AtelGetRealVarAdrs(actor, AtelPopStackInteger(actor, sc));
    float *x = AtelGetRealVarAdrs(actor, AtelPopStackInteger(actor, sc));

    func_001A9F50(func_00154218(a, 0, 0), which, x, y, z);
}

void func_001545F0(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    int h = func_00154218(a, 0, 0);
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);

    y = y * 3.1415927f / 180.0f;
    x = x * 3.1415927f / 180.0f;
    if (mode == 0) {
        func_001A6E90(h, which, x, y, z);
    } else {
        func_001A76E0(h, which, x, y, z);
    }
}

void func_00154708(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    int h = func_00154218(a, 0, 0);
    float f6 = AtelPopStackFloat(a, ctx);
    float f5 = AtelPopStackFloat(a, ctx);
    float f4 = AtelPopStackFloat(a, ctx);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);
    float f1 = AtelPopStackFloat(a, ctx);

    if (mode < 0) {
        func_001A7BC0(h, which, f1, f2, f3 * 3.1415927f / 180.0f, f4, f5, f6);
    } else {
        func_001A7E00(h, which, mode, f1, f2, f3, f4, f5, f6);
    }
}

void func_00154880(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = func_00154218(a, 0, 0);
    float v[3];
    int n1;

    v[0] = 0.0f;
    v[1] = AtelPopStackFloat(a, ctx);
    v[2] = 0.0f;
    n1 = AtelPopStackInteger(a, ctx);
    MsCameraSetAct(h, which, AtelPopStackInteger(a, ctx), n1, v);
}

void func_00154928(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = func_00154218(a, 0, 0);
    float f4 = AtelPopStackFloat(a, ctx);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f;
    float f1 = AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f;

    func_001A6FA0(h, which, f1, f2, f3, f4);
}

void func_00154A20(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    int h = func_00154218(a, 0, 0);
    float f5 = AtelPopStackFloat(a, ctx);
    float f4 = AtelPopStackFloat(a, ctx);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);

    func_001A89F8(h, which, mode, AtelPopStackFloat(a, ctx), f2, f3, f4, f5);
}

void func_00154B08(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    int h = func_00154218(a, 0, 0);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);

    func_001A8B38(h, which, mode, AtelPopStackFloat(a, ctx), f2, f3);
}

void func_00154BB8(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode, int total)
{
    int h = func_00154218(a, 0, 0);

    func_001A9550(h, which, mode, AtelPopStackInteger(a, ctx), total);
}

void func_00154C40(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    int h = func_00154218(a, 0, 0);
    int n4 = AtelPopStackInteger(a, ctx);
    int n3 = AtelPopStackInteger(a, ctx);
    int n2 = AtelPopStackInteger(a, ctx);

    func_001A96A8(h, which, mode, AtelPopStackInteger(a, ctx), n2, n3, n4);
}

void func_00154D10(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = func_00154218(a, 0, 0);
    float f4 = AtelPopStackFloat(a, ctx);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);

    func_001A9860(h, which, AtelPopStackFloat(a, ctx), f2, f3, f4);
}

void func_00154DD0(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = func_00154218(a, 0, 0);
    float f3 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);

    func_001A99D0(h, which, AtelPopStackFloat(a, ctx), f2, f3);
}

int func_00154E70(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = func_00154218(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), 0, 0);
    func_001A6BE0(v1, 1);
    return v1;
}

int func_00154EC0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = func_00154218(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), 0, 0);
    func_001A6BE0(v1, 0);
    return v1;
}

int func_00154F10(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    func_00154390();
    return 0;
}

int func_00154F30(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = func_00154218(a, 0, 0);

    MsCameraSetRoll(h, AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f);
    return h;
}

int func_00154FB0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = func_00154218(a, 0, 0);
    MsCameraSetScrDpt(v1, AtelPopStackFloat(a, ctx));
    return v1;
}

float Native_6077_CamGetRoll_ResultF(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsNearRag(0.0f, func_001AA028()) * 180.0f / 3.1415927f;
}

float Native_6078_CamGetScreenDepth(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsCameraGetScrDpt();
}

int func_00155080(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001543E0(a, op, ctx, 1);
    return 0;
}

int func_001550A0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154470(a, op, ctx, 1);
    return 0;
}

int Native_6085_CamGetEyeVars(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154530(a, op, ctx, 1);
    return 0;
}

int func_001550E0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001545F0(a, op, ctx, 1, 0);
    return 0;
}

int func_00155108(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001545F0(a, op, ctx, 1, -1);
    return 0;
}

int func_00155130(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154708(a, op, ctx, 1, -1);
    return 0;
}

int func_00155158(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154708(a, op, ctx, 1, 0);
    return 0;
}

int func_00155180(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154708(a, op, ctx, 1, 1);
    return 0;
}

int Native_6009_CamSetTarget(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154880(a, op, ctx, 1);
    return 0;
}

int func_001551C8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154928(a, op, ctx, 1);
    return 0;
}

int Native_600a_CamLineFilter(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154A20(a, op, ctx, 1, 0);
    return 0;
}

int Native_600b_CamAddLineArea(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154A20(a, op, ctx, 1, 1);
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

int func_00155288(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = func_00154218(a, 0, 0);
    func_001A8D28(v1, 1);
    return v1;
}

int func_001552C8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = func_00154218(a, 0, 0);

    func_001A8DA0(h, 1, AtelPopStackInteger(a, ctx) & 1);
    return h;
}

int func_00155330(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154BB8(a, op, ctx, 1, 0, 1);
    return 0;
}

int func_00155358(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154BB8(a, op, ctx, 1, 1, 1);
    return 0;
}

int func_00155380(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154BB8(a, op, ctx, 1, 0, 3);
    return 0;
}

int Native_6013_CamEyeMoveFrame(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154BB8(a, op, ctx, 1, 1, 3);
    return 0;
}

int func_001553D0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154C40(a, op, ctx, 1, 0);
    return 0;
}

int func_001553F8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154C40(a, op, ctx, 1, 1);
    return 0;
}

int func_00155420(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154D10(a, op, ctx, 1);
    return 0;
}

int Native_6018_CamSetDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154DD0(a, op, ctx, 1);
    return 0;
}

int func_00155460(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = func_00154218(a, 0, 0);
    func_001A9B38(v1, 1);
    return v1;
}

int func_001554A0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = func_00154218(a, 0, 0);
    MsCameraResetMove(v1, 1);
    return v1;
}

int func_001554E0(Actor *a, AtelOpState *op)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (func_001A9C98(func_00154218(a, 0, 0), 1)) {
        r = 0;
    }
    return r;
}

int Native_601b_CamIsMoving(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return func_001A9C98(func_00154218(a, 0, 0), 1);
}

int func_00155550(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001543E0(a, op, ctx, 0);
    return 0;
}

int func_00155570(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154470(a, op, ctx, 0);
    return 0;
}

int Native_6086_CamGetRefVars(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154530(a, op, ctx, 0);
    return 0;
}

int Native_6022_CamRefSetPolar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001545F0(a, op, ctx, 0, 0);
    return 0;
}

int Native_6023_CamRefAddPolar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001545F0(a, op, ctx, 0, -1);
    return 0;
}

int Native_6024_CamEyeAddAreaMinus1(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154708(a, op, ctx, 0, -1);
    return 0;
}

int Native_6025_CamEyeAddArea0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154708(a, op, ctx, 0, 0);
    return 0;
}

int Native_6026_CamEyeAddArea1(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154708(a, op, ctx, 0, 1);
    return 0;
}

int func_00155678(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154880(a, op, ctx, 0);
    return 0;
}

int Native_603d_CamRefSetYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154928(a, op, ctx, 0);
    return 0;
}

int func_001556B8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154A20(a, op, ctx, 0, 0);
    return 0;
}

int func_001556E0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154A20(a, op, ctx, 0, 1);
    return 0;
}

int func_00155708(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154B08(a, op, ctx, 0, 0);
    return 0;
}

int func_00155730(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154B08(a, op, ctx, 0, 1);
    return 0;
}

int func_00155758(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = func_00154218(a, 0, 0);
    func_001A8D28(v1, 0);
    return v1;
}

int func_00155798(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = func_00154218(a, 0, 0);

    func_001A8DA0(h, 0, AtelPopStackInteger(a, ctx) & 1);
    return h;
}

int func_00155800(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154BB8(a, op, ctx, 0, 0, 1);
    return 0;
}

int Native_602f_CamRefMoveFrame(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154BB8(a, op, ctx, 0, 1, 1);
    return 0;
}

int func_00155850(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154BB8(a, op, ctx, 0, 0, 3);
    return 0;
}

int Native_6031_CamRefMoveFrame3(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154BB8(a, op, ctx, 0, 1, 3);
    return 0;
}

int func_001558A0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154C40(a, op, ctx, 0, 0);
    return 0;
}

int Native_6033_CamRefMoveAcc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154C40(a, op, ctx, 0, 1);
    return 0;
}

int func_001558F0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154D10(a, op, ctx, 0);
    return 0;
}

int Native_6036_CamRefSetDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00154DD0(a, op, ctx, 0);
    return 0;
}
