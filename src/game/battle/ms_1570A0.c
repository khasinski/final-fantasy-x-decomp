/* tu_100 0x1570a0-0x157798: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/assert_funcs.h"
#include "ffx/yi_map.h"
#include "ffx/cd_hdd_install.h"

int func_001570A0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001ABFD8(func_00154218(a, 0, 0), 0);
    return 0;
}

int func_001570D0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001ABFD8(func_00154218(a, 0, 0), 1);
    return 0;
}

int Native_6061_ScreenResetShake(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsScreenResetShake(AtelPopStackInteger(a, ctx));
    return 0;
}

int func_00157128(Actor *a, AtelOpState *op)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (func_001AC0B8(func_00154218(a, 0, 0), 1)) {
        r = 0;
    }
    return r;
}

int func_00157168(Actor *a, AtelOpState *op)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (func_001AC0B8(func_00154218(a, 0, 0), 0)) {
        r = 0;
    }
    return r;
}

void func_001571A8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    op->screenShake.screen = AtelPopStackInteger(a, ctx);
}

int func_001571D8(Actor *a, AtelOpState *op)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (func_001AC128(op->screenShake.screen)) {
        r = 0;
    }
    return r;
}

ScriptSpline *func_00157208(Actor *a, int i)
{
    ScriptSpline *rec;

    if ((u32)i < 2) {
        rec = &D_0058F9F0[i].path;
        if (D_0058F9E0[i] < 3) {
            return 0;
        }
        rec->count = D_0058F9E0[i];
    } else {
        rec = AtelGetRealVarAdrs(a, i);
    }
    return rec;
}

int func_00157278(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = func_00154218(a, 0, 0);
    int n = AtelPopStackInteger(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    ScriptSpline *v = func_00157208(a, AtelPopStackInteger(a, ctx));

    if (v) {
        MsCameraSetSpline(h, which, v, x, y, n);
    }
    return h;
}

int func_00157350(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return func_00157278(a, op, ctx, 1);
}

int func_00157370(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return func_00157278(a, op, ctx, 0);
}

int func_00157390(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = func_00154218(a, 0, 0);
    func_001574A8(v1, 1);
    return v1;
}

int func_001573D0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = func_00154218(a, 0, 0);
    func_001574F8(v1, 1);
    return v1;
}

int func_00157410(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = func_00154218(a, 0, 0);
    func_001574A8(v1, 0);
    return v1;
}

int func_00157450(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = func_00154218(a, 0, 0);
    func_001574F8(v1, 0);
    return v1;
}

void MsSplineInit(void)
{
    D_0058F9E0[0] = 0;
    D_0058F9E0[1] = 0;
}

void func_001574A8(int h, int which)
{
    if (func_001A6738(h) == h) {
        which &= 1;
        D_0058F9E0[which] = 0;
    }
}

void func_001574F8(int h, int which) {
    int cur = func_001A6738(h);
    if (cur == h) {
        which &= 1;
        if (D_0058F9E0[which] < 32) {
            int i;
            float *dst = D_0058F9F0[which].slots[++D_0058F9E0[which]];
            MsCameraState *u = &D_00314840[(u8)cur];
            float *src = u->rec[which].v50;
            for (i = 0; i < 3; i++) {
                dst[i] = src[i];
            }
            dst[3] = MsNearRag(0.0f, u->fC9C);
        }
    }
}

int func_001575D8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    ScriptSpline *v2;

    v1 = AtelPopStackInteger(a, ctx);
    v2 = func_00157208(a, AtelPopStackInteger(a, ctx));
    if (v2) {
        func_001A8C28(func_00154218(a, 0, 0), 0, v2, 0.0f, v1);
    }
    return 0;
}

int func_00157668(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    float f;
    ScriptSpline *v2;

    v1 = AtelPopStackInteger(a, ctx);
    f = AtelPopStackFloat(a, ctx);
    v2 = func_00157208(a, AtelPopStackInteger(a, ctx));
    if (v2) {
        func_001A8C28(func_00154218(a, 0, 0), 0, v2, f, v1);
    }
    return 0;
}

int func_00157710(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    ScriptSpline *v2;

    v1 = AtelPopStackInteger(a, ctx);
    v2 = func_00157208(a, AtelPopStackInteger(a, ctx));
    if (v2) {
        func_001A7530(func_00154218(a, 0, 0), 1, v2, v1);
    }
    return 0;
}
