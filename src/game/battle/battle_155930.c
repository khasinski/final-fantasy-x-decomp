/* tu_098 0x155930-0x1561a0: low; unk_155930 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

int Native_6037_CamRefResetDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = func_00154218(a, 0, 0);
    func_001A9B38(v1, 0);
    return v1;
}

int func_00155970(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = func_00154218(a, 0, 0);
    MsCameraResetMove(v1, 0);
    return v1;
}

int func_001559B0(Actor *a, AtelOpState *op)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (func_001A9C98(func_00154218(a, 0, 0), 0)) {
        r = 0;
    }
    return r;
}

int Native_6039_CamFocusIsMoving(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return func_001A9C98(func_00154218(a, 0, 0), 0);
}

int func_00155A20(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = func_00154218(a, 0, 0);
    float r = AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f;

    func_001A83F0(h, 1, 1, AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)), r);
    return h;
}

int Native_601e_CamSetFocusList(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = func_00154218(a, 0, 0);
    float r = AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f;

    func_001A83F0(h, 1, 0, AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)), r);
    return h;
}

int func_00155B80(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = func_00154218(a, 0, 0);
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float r = AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f;

    func_001A8850(h, 1, 1, AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)), r, y, z);
    return h;
}

int func_00155C68(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = func_00154218(a, 0, 0);
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float r = AtelPopStackFloat(a, ctx) * 3.1415927f / 180.0f;

    func_001A8850(h, 1, 0, AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)), r, y, z);
    return h;
}

int Native_6042_CamRefMoveStat(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = func_00154218(a, 0, 0);

    func_001A6E10(h, 0, AtelPopStackInteger(a, ctx) ^ 0xFFFF);
    return h;
}

int func_00155DB8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int h = func_00154218(a, 0, 0);

    func_001A6E10(h, 1, AtelPopStackInteger(a, ctx) ^ 0xFFFF);
    return h;
}

int func_00155E20(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    u8 *id = func_00144158(a);
    int h = func_00154218(a, 2, 0);
    float scale = AtelPopStackFloat(a, ctx) / 100.0f;
    int n1 = AtelPopStackInteger(a, ctx);
    int n2 = AtelPopStackInteger(a, ctx);

    MsCameraSetBtl(h, which, *id, 0, n2, n1, scale, 0.0f, 0.0f, 0.0f);
    return h;
}

int func_00155F00(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which, int mode)
{
    u8 *id = func_00144158(a);
    int h = func_00154218(a, 2, 0);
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
    func_00155E20(a, op, ctx, 1);
    return 0;
}

int func_00156090(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00155E20(a, op, ctx, 0);
    return 0;
}

int func_001560B0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00155F00(a, op, ctx, 1, 1);
    return 0;
}

int func_001560D8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00155F00(a, op, ctx, 0, 1);
    return 0;
}

int func_00156100(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00155F00(a, op, ctx, 1, 2);
    return 0;
}

int func_00156128(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00155F00(a, op, ctx, 0, 2);
    return 0;
}

int Native_604c_CamEyeSetBtlPc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00155F00(a, op, ctx, 1, 3);
    return 0;
}

int func_00156178(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00155F00(a, op, ctx, 1, 4);
    return 0;
}
