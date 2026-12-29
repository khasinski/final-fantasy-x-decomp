/* tu_277 0x254028-0x254a38: medium; decode (config/tu_map.tsv) */
/* Three unrelated parts. The spline functions find the point of a curve that is nearest to a given position; the
 * battle camera uses them to stay near its path. The movie functions turn the camera data in a movie stream into view
 * and screen matrices for the 3D scene. The last ones unpack compressed data by the method in its first byte, for the
 * CD reader and the movie sound. */
#include "common.h"
#include "ffx/field_particle.h"
#include "ffx/yi_map.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

int Native_d000_DebugAbilityMap(Actor *a, AtelOpState *b, ScriptCtx *ctx) {
    AtelPopStackInteger(a, ctx);
    return 0;
}

extern float g_SplineNearT;
extern float g_SplineNearLength;
float spline_get_near_point(ScriptSpline *sp, float x, float y, float z, float *ox, float *oy, float *oz, int flag)
{
    float p[4];
    float a[4];
    float b[4];
    float dx;
    float dy;
    float dz;
    float d0;
    float d1;
    float d2;
    float d;
    int i;
    int count = sp->count;
    Vec4 *pts = sp->points;
    float step = 10.0f / g_SplineNearLength;

    for (i = 0; i < 40; i++) {
        d = step / (float)(i * i + 1);
        if (flag == 0) {
            TkMtCalcSpline(a, pts, count, g_SplineNearT - d);
        } else {
            TkMtCalcSpline3(a, pts, count, g_SplineNearT - d);
        }
        dx = a[0] - x;
        dy = a[1] - y;
        dz = a[2] - z;
        d0 = dx * dx + dy * dy + dz * dz;
        if (flag == 0) {
            TkMtCalcSpline(b, pts, count, g_SplineNearT + d);
        } else {
            TkMtCalcSpline3(b, pts, count, g_SplineNearT + d);
        }
        dx = b[0] - x;
        dy = b[1] - y;
        dz = b[2] - z;
        d1 = dx * dx + dy * dy + dz * dz;
        if (flag == 0) {
            TkMtCalcSpline(p, pts, count, g_SplineNearT);
        } else {
            TkMtCalcSpline3(p, pts, count, g_SplineNearT);
        }
        dx = p[0] - x;
        dy = p[1] - y;
        dz = p[2] - z;
        d2 = dx * dx + dy * dy + dz * dz;
        if (d0 == d1) {
            *ox = p[0];
            *oy = p[1];
            *oz = p[2];
            return g_SplineNearT;
        }
        if (d0 < d1) {
            if (d0 < d2) {
                g_SplineNearT -= d;
                if (g_SplineNearT < 0.0f) {
                    *ox = p[0];
                    *oy = p[1];
                    *oz = p[2];
                    return g_SplineNearT + d;
                }
                *ox = a[0];
                *oy = a[1];
                *oz = a[2];
            } else {
                *ox = p[0];
                *oy = p[1];
                *oz = p[2];
            }
        } else {
            if (d1 < d2) {
                g_SplineNearT += d;
                if (g_SplineNearT > 1.0f) {
                    *ox = p[0];
                    *oy = p[1];
                    *oz = p[2];
                    return g_SplineNearT - d;
                }
                *ox = b[0];
                *oy = b[1];
                *oz = b[2];
            } else {
                *ox = p[0];
                *oy = p[1];
                *oz = p[2];
            }
        }
    }
    return g_SplineNearT;
}

float sqrtf(float);

float spline_get_near_point_init(ScriptSpline *sp, float x, float y, float z, int flag)
{
    float p[4];
    float prev[4];
    float diff[4];
    float rx = x;
    float rz = z;
    float ry = y;
    int count;
    Vec4 *pts;
    float t;
    float step;
    float min_d2;

    *(s32 *)&g_SplineNearLength = 0;
    t = g_SplineNearLength;
    g_SplineNearT = t;
    pts = sp->points;
    count = sp->count;
    step = 1.0f / (float)(count * 10);
    min_d2 = 999999.0f;
    if (flag == 0) {
        TkMtCalcSpline(prev, pts, count, t);
    } else {
        TkMtCalcSpline3(prev, pts, count, t);
    }
    for (;;) {
        float d2;
        if (flag == 0) {
            TkMtCalcSpline(p, pts, count, t);
        } else {
            TkMtCalcSpline3(p, pts, count, t);
        }
        diff[0] = p[0] - prev[0];
        diff[1] = p[1] - prev[1];
        diff[2] = p[2] - prev[2];
        g_SplineNearLength += sqrtf(diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2]);
        diff[0] = p[0] - rx;
        diff[1] = p[1] - ry;
        diff[2] = p[2] - rz;
        d2 = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
        if (d2 < min_d2) {
            min_d2 = d2;
            g_SplineNearT = t;
        }
        t += step;
        prev[0] = p[0];
        prev[1] = p[1];
        prev[2] = p[2];
        if (t > 1.0f) {
            break;
        }
    }
    return spline_get_near_point(sp, rx, ry, rz, &diff[0], &diff[1], &diff[2], flag);
}

extern float g_MovieCameraScreenDepth;
void yiRenderEnable(int a);
void yiSetOverrideMatrix(void *a, void *b);

#define MAP_LOCK_FIRST_FRAME 0x406

void set_movie_matrix_sub(MovieStrWork *work)
{
    int i;

    g_MovieCameraScreenDepth = work->screenDepth;
    MsCameraMatrix(work->viewMatrix, work->eye, work->lookAt, work->up, 0.0f);
    MsSetCameraMatrix(work->screenDepth, 1, work->screenMatrix, work->viewMatrix, work->lookAt, work->eye);
    switch (work->mapLock) {
    case 1:
        if (work->frame >= MAP_LOCK_FIRST_FRAME) {
            work->mapLock = 2;
        }
        break;
    case 2:
        yiRenderEnable(YI_RENDER_LOCK_MATRICES);
        yiSetOverrideMatrix(work->lastScreenMatrix, work->lastViewMatrix);
        break;
    }
    for (i = 0; i < 16; i++) {
        work->lastViewMatrix[i] = work->viewMatrix[i];
        work->lastScreenMatrix[i] = work->screenMatrix[i];
    }
}

float tanf(float);
void sceVu0ViewScreenMatrix(float *, float, float, float, float, float, float, float, float, float);

void set_movie_camera_data(float *data, int width, int height, MovieStrWork *work)
{
    MsScreen *screen = &ms_screen[0];
    float w = (float)width;
    float pi = 3.1415f;
    float halfTurn = 180.0f;
    float four = 4.0f;
    float aspect = ((float)height * four) / (w * 3.0f);
    float halfFov;
    float depth;
    float scaleX;

    {
        float fov = data[9];
        float prod = fov * pi;
        fov = prod / halfTurn;
        halfFov = fov * 0.5f;
    }

    halfFov = tanf(halfFov);

    if (work->cameraUsesFov == 0) {
        work->screenDepth = 1024.0f;
    } else {
        work->screenDepth = (w * 0.5f) / halfFov;
    }
    depth = work->screenDepth;
    scaleX = w / ((depth + depth) * halfFov);
    sceVu0ViewScreenMatrix(work->screenMatrix, depth, scaleX, scaleX * aspect,
        screen->originX, screen->originY,
        screen->minZ, screen->maxZ,
        screen->nearPlane, screen->farPlane);
    work->eye[0] = data[0];
    work->eye[1] = -data[1];
    work->eye[2] = -data[2];
    work->eye[3] = 1.0f;
    work->lookAt[0] = data[3];
    work->lookAt[1] = -data[4];
    work->lookAt[2] = -data[5];
    work->lookAt[3] = 1.0f;
    work->up[0] = data[6] - data[0];
    work->up[1] = -(data[7] - data[1]);
    work->up[2] = -(data[8] - data[2]);
    work->up[3] = 1.0f;
}

int sa_meth00dec(u8 *p, void *dst, int *out)
{
    int len = p[1] + (p[2] << 8) + (p[3] << 16) + (p[4] << 24);

    memcpy(dst, p + 5, len);
    *out = len;
    return len;
}

int sa_decode(void *dst, u8 *p)
{
    int out;

    g_SaDecodeMethods[*p](p, dst, &out);
    return out;
}

int sa_get_decode_size(u8 *p)
{
    if (p[0] != 1) {
        movie_err(g_SaDecodeAssertZeroStr, g_SaDecodeSrcFileName, 0x40);
    }
    return p[1] + (p[2] << 8) + (p[3] << 16) + (p[4] << 24);
}

#ifndef FFX_PARTIAL_EE
AtelOperation g_AtelNativeDebugOpTable[1] PAL_DATA("atel13") = {
    { .intResult = (AtelIntResult)Native_d000_DebugAbilityMap }
};

int sa_meth01dec(const u8 *src, u8 *dst, s32 *size);
int sa_meth02dec(const u8 *src, u8 *dst, s32 *size);

/* The EE dispatcher reads the output size through the third argument
 * and ignores the decoder's return register. */
typedef void (*SaDecodeMethod)(u8 *src, void *dst, int *out);
SaDecodeMethod g_SaDecodeMethods[3] PAL_DATA("sa_decode") __attribute__((aligned(4))) = {
    (SaDecodeMethod)sa_meth00dec,
    (SaDecodeMethod)sa_meth01dec,
    (SaDecodeMethod)sa_meth02dec,
};
#endif
