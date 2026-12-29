/* tu_100 0x1570a0-0x157798: low; ~Ms (config/tu_map.tsv) */
/* ATEL script functions of the camera group (0x60xx) for ending shakes and for camera paths. They stop a shake or
 * wait for its end, and move the camera position or the look-at point (ref) along a spline. The spline comes from the
 * script data or from one of two buffers of up to 32 points, which scripts fill with the current camera or look-at
 * position; a buffer needs at least 3 points. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/assert_funcs.h"
#include "ffx/yi_map.h"
#include "ffx/cd_hdd_install.h"

int Native_605f_refResetShake(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsCameraResetShake(MsAtelGetCamera(a, 0, 0), 0);
    return 0;
}

int Native_6060_camResetShake(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsCameraResetShake(MsAtelGetCamera(a, 0, 0), 1);
    return 0;
}

int Native_6061_camResetScreenShake(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsScreenResetShake(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_6063_camWaitShake(Actor *a, AtelOpState *op)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (MsCameraCheckShake(MsAtelGetCamera(a, 0, 0), 1)) {
        r = 0;
    }
    return r;
}

int Native_6062_refWaitShake(Actor *a, AtelOpState *op)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (MsCameraCheckShake(MsAtelGetCamera(a, 0, 0), 0)) {
        r = 0;
    }
    return r;
}

void Native_6064_camWaitScreenShake(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    op->screenShake.screen = AtelPopStackInteger(a, ctx);
}

int Native_6064_camWaitScreenShake_Poll(Actor *a, AtelOpState *op)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (MsScreenCheckShake(op->screenShake.screen)) {
        r = 0;
    }
    return r;
}

ScriptSpline *MsAtelGetSpline(Actor *a, int i)
{
    ScriptSpline *rec;

    if ((u32)i < 2) {
        rec = &g_BtlSplineBuf[i].path;
        if (g_BtlSplineCounts[i] < 3) {
            return 0;
        }
        rec->count = g_BtlSplineCounts[i];
    } else {
        rec = AtelGetRealVarAdrs(a, i);
    }
    return rec;
}

int MsAtelCameraSpline(Actor *a, AtelOpState *op, ScriptCtx *ctx, int which)
{
    int h = MsAtelGetCamera(a, 0, 0);
    int n = AtelPopStackInteger(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    ScriptSpline *v = MsAtelGetSpline(a, AtelPopStackInteger(a, ctx));

    if (v) {
        MsCameraSetSpline(h, which, v, x, y, n);
    }
    return h;
}

int Native_6046_camSetSpline(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraSpline(a, op, ctx, 1);
}

int Native_6047_refSetSpline(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsAtelCameraSpline(a, op, ctx, 0);
}

int Native_6048_camStartSpline(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsSplineSet(v1, 1);
    return v1;
}

int Native_6049_camRegSpline(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsSplineRegist(v1, 1);
    return v1;
}

int Native_604a_refStartSpline(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsSplineSet(v1, 0);
    return v1;
}

int Native_604b_refRegSpline(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = MsAtelGetCamera(a, 0, 0);
    MsSplineRegist(v1, 0);
    return v1;
}

void MsSplineInit(void)
{
    g_BtlSplineCounts[0] = 0;
    g_BtlSplineCounts[1] = 0;
}

void MsSplineSet(int h, int which)
{
    if (MsCameraGetID(h) == h) {
        which &= 1;
        g_BtlSplineCounts[which] = 0;
    }
}

void MsSplineRegist(int h, int which) {
    int cur = MsCameraGetID(h);
    if (cur == h) {
        which &= 1;
        if (g_BtlSplineCounts[which] < 32) {
            int i;
            float *dst = g_BtlSplineBuf[which].slots[++g_BtlSplineCounts[which]];
            MsCameraState *u = &g_MsCameras[(u8)cur];
            float *src = u->rec[which].goal;
            for (i = 0; i < 3; i++) {
                dst[i] = src[i];
            }
            dst[3] = MsNearRag(0.0f, u->goalRoll);
        }
    }
}

int Native_6059_refSetSplineFilter(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    ScriptSpline *v2;

    v1 = AtelPopStackInteger(a, ctx);
    v2 = MsAtelGetSpline(a, AtelPopStackInteger(a, ctx));
    if (v2) {
        MsCameraSetSplineFilter(MsAtelGetCamera(a, 0, 0), 0, v2, 0.0f, v1);
    }
    return 0;
}

int Native_605a_refSetSplineFilter2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    float f;
    ScriptSpline *v2;

    v1 = AtelPopStackInteger(a, ctx);
    f = AtelPopStackFloat(a, ctx);
    v2 = MsAtelGetSpline(a, AtelPopStackInteger(a, ctx));
    if (v2) {
        MsCameraSetSplineFilter(MsAtelGetCamera(a, 0, 0), 0, v2, f, v1);
    }
    return 0;
}

int Native_605b_camSetSpline2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    ScriptSpline *v2;

    v1 = AtelPopStackInteger(a, ctx);
    v2 = MsAtelGetSpline(a, AtelPopStackInteger(a, ctx));
    if (v2) {
        MsCameraSetSpline2(MsAtelGetCamera(a, 0, 0), 1, v2, v1);
    }
    return 0;
}
