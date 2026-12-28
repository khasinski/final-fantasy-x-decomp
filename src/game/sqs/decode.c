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

void set_movie_matrix_sub(MovieStrWork *a)
{
    int i;

    g_MovieCameraScreenDepth = a->f50510;
    MsCameraMatrix(a->m0, a->v0, a->v1, a->v2, 0.0f);
    MsSetCameraMatrix(a->f50510, 1, a->m1, a->m0, a->v1, a->v0);
    switch (a->b50773) {
    case 1:
        if (a->w50528 >= 0x406) {
            a->b50773 = 2;
        }
        break;
    case 2:
        yiRenderEnable(0x800);
        yiSetOverrideMatrix(a->m3, a->m2);
        break;
    }
    for (i = 0; i < 16; i++) {
        a->m2[i] = a->m0[i];
        a->m3[i] = a->m1[i];
    }
}

float tanf(float);
void sceVu0ViewScreenMatrix(float *, float, float, float, float, float, float, float, float, float);

void set_movie_camera_data(float *a0, int a1, int a2, MovieStrWork *a3)
{
    MsScreen *scr = &ms_screen[0];
    float f20 = (float)a1;
    float pi = 3.1415f;
    float d180 = 180.0f;
    float f4 = 4.0f;
    float aspect = ((float)a2 * f4) / (f20 * 3.0f);
    float t;
    float d;
    float sx;

    {
        float fov = a0[9];
        float prod = fov * pi;
        fov = prod / d180;
        t = fov * 0.5f;
    }

    t = tanf(t);

    if (a3->b5076C == 0) {
        a3->f50510 = 1024.0f;
    } else {
        a3->f50510 = (f20 * 0.5f) / t;
    }
    d = a3->f50510;
    sx = f20 / ((d + d) * t);
    sceVu0ViewScreenMatrix(a3->m1, d, sx, sx * aspect,
        scr->f20, scr->f24,
        scr->f00, scr->f04,
        scr->f08, scr->f0C);
    a3->v0[0] = a0[0];
    a3->v0[1] = -a0[1];
    a3->v0[2] = -a0[2];
    a3->v0[3] = 1.0f;
    a3->v1[0] = a0[3];
    a3->v1[1] = -a0[4];
    a3->v1[2] = -a0[5];
    a3->v1[3] = 1.0f;
    a3->v2[0] = a0[6] - a0[0];
    a3->v2[1] = -(a0[7] - a0[1]);
    a3->v2[2] = -(a0[8] - a0[2]);
    a3->v2[3] = 1.0f;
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
AtelOperation g_AtelNativeDebugOpTable[1] __attribute__((section(".data.atel13"))) = {
    { .intResult = (AtelIntResult)Native_d000_DebugAbilityMap }
};

int sa_meth01dec(const u8 *src, u8 *dst, s32 *size);
int sa_meth02dec(const u8 *src, u8 *dst, s32 *size);

/* The EE dispatcher reads the output size through the third argument
 * and ignores the decoder's return register. */
typedef void (*SaDecodeMethod)(u8 *src, void *dst, int *out);
SaDecodeMethod g_SaDecodeMethods[3] __attribute__((section(".data.sa_decode"), aligned(4))) = {
    (SaDecodeMethod)sa_meth00dec,
    (SaDecodeMethod)sa_meth01dec,
    (SaDecodeMethod)sa_meth02dec,
};
#endif
