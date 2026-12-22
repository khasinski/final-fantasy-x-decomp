/* tu_178 0x1ac0b8-0x1acfd8: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/battle_party_stats.h"
#include "ffx/yi_snd_req.h"
#include "ms_vu0.h"

int MsCameraCheckShake(int id, int which) {
    int r = 0;
    int i;
    MsCameraState *u;
    MsCameraTrack *rec;

    which &= 1;
    u = &g_MsCameras[id & 0xFF];
    rec = &u->rec[which];
    for (i = 0; i < 3; i++) {
        if (rec->e5B0[i].mode != 0) {
            r = -1;
            break;
        }
    }
    return r;
}

int MsScreenCheckShake(u32 i) {
    int r = 0;
    int j;
    MsScreen *p;
    if (i < 3) {
        p = &ms_screen[i];
        for (j = 0; j < 2; j++) {
            if (p->shake[j].mode != 0) {
                r = -1;
                break;
            }
        }
    }
    return r;
}

void MsMulMatrix(Vec4 *dst, const Vec4 *matrix, const Vec4 *rhs)
{
    ms_load_matrix(matrix);
    VU0_LQC2(8, 0, rhs);
    VU0_LQC2(9, 0x10, rhs);
    MS_TRANSFORM(12, 8);
    VU0_LQC2(10, 0x20, rhs);
    MS_TRANSFORM(13, 9);
    VU0_SQC2(12, 0, dst);
    VU0_LQC2(11, 0x30, rhs);
    MS_TRANSFORM(14, 10);
    VU0_SQC2(13, 0x10, dst);
    MS_TRANSFORM(15, 11);
    VU0_SQC2(14, 0x20, dst);
    VU0_SQC2(15, 0x30, dst);
}

void MsApplyMatrix(Vec4 *dst, const Vec4 *matrix, const Vec4 *src)
{
    ms_load_matrix(matrix);
    VU0_LQC2(8, 0, src);
    MS_TRANSFORM(12, 8);
    VU0_SQC2(12, 0, dst);
}

void MsVectorNormal(float *dst, const float *src)
{
    VU0_LQC2(4, 0, src);
    ms_normalize();
    VU0_SQC2(4, 0, dst);
}

void MsVectorNormal2(float *dst, float *src, float *origin, float scale)
{
    ms_load_direction(src, origin, scale);
    ms_normalize();
    ms_store_scaled(dst);
}

void MsMiddlePoint(float *dst, float *a, float *b, float weightA, float weightB)
{
    VU0_WEIGHTED_BLEND_XYZ(dst, a, b, weightA, weightB);
}

/* vf4 holds the displacement. Planar distances omit the Y component. */
static __inline__ float vectorLength(int includeY)
{
    float result;
    volatile float saved; /* DEBT(FAKE): Both reads of the stacked VU result occur in the original. */

    if (includeY) {
        result = ms_length_xyz();
    } else {
        result = ms_length_xz();
    }
    saved = result;
    saved;
    return saved;
}

float MsVectorLen(float *v)
{
    VU0_LQC2(4, 0, v);
    return vectorLength(1);
}

float MsVectorLen2D(float *v)
{
    VU0_LQC2(4, 0, v);
    return vectorLength(0);
}

float MsPointLen2D(float *a, float *b)
{
    MS_LOAD_DELTA_XZ(a, b);
    return vectorLength(0);
}

float MsPointLen(float *a, float *b)
{
    MS_LOAD_DELTA_XYZ(a, b);
    return vectorLength(1);
}

void MsAddPoint(float *dst, float *a, float *b)
{
    vu0_add_xyz_vf4(dst, a, b);
}

void MsSubPoint(float *dst, float *a, float *b)
{
    vu0_sub_xyz_vf4(dst, a, b);
}

void MsApplyMatrixTrans(Vec4 *dst, const Vec4 *matrix, const Vec4 *translation)
{
    ms_load_matrix(matrix);
    ms_load_translation(translation);
    MS_TRANSFORM(11, 11);
    ms_store_translation(dst);
}

float func_002E8648(float);
float func_002E89C0(float);

float MsRotTransPers(s32 *dst, float *m, float *v, int unusedMode)
{
    float out[4];

    ms_project_point(out, m, v);
    dst[0] = (s32)(out[0] * 16.0);
    dst[1] = (s32)(out[1] * 16.0);
    dst[3] = (s32)out[3];
    dst[2] = (s32)out[2];
    return 1.0f / out[3];
}

void MsRotMatrixX(float *dst, float *src, float a)
{
    float v0[4];
    float v1[4];
    float *p1;
    float s, ns, c;

    v0[1] = func_002E8648(a);
    s = func_002E89C0(a);
    ns = -s;
    c = v0[1];
    v0[2] = s;
    v1[2] = c;
    p1 = v1;
    v1[1] = ns;
    MS_ROTATE_MATRIX_X(dst, src, v0, p1);
}

void MsRotMatrixY(float *dst, float *src, float a)
{
    float v0[4];
    float v1[4];
    float *p1;
    float s, ns, c;

    v0[0] = func_002E8648(a);
    s = func_002E89C0(a);
    ns = -s;
    c = v0[0];
    v0[2] = s;
    v1[2] = c;
    p1 = v1;
    v1[0] = ns;
    MS_ROTATE_MATRIX_Y(dst, src, v0, p1);
}

void MsRotMatrixZ(float *dst, float *src, float a)
{
    float v0[4];
    float v1[4];
    float *p1;
    float s, ns, c;

    v0[0] = func_002E8648(a);
    s = func_002E89C0(a);
    ns = -s;
    c = v0[0];
    v0[1] = s;
    v1[1] = c;
    p1 = v1;
    v1[0] = ns;
    MS_ROTATE_MATRIX_Z(dst, src, v0, p1);
}

void MsVectorPolar2Rect(float *dst, const float *org, float a, float b, float r)
{
    float v0[4];
    float v1[4];
    float *p1;

    v0[0] = func_002E8648(b);
    v0[1] = func_002E89C0(b);
    v1[0] = func_002E8648(a);
    v1[2] = func_002E89C0(a);
    p1 = v1;
    ms_polar_to_vector(v0, p1, r);
    if (org != 0) {
        ms_add_origin(org);
    }
    VU0_SQC2(7, 0, dst);
}

extern char g_MsPolarErrorFmt[];
extern float _ms_atanf(float x) __asm__("func_002E8370");
extern int _ms_printf(const char *, ...) __asm__("func_002EF240");

void MsVectorRect2Polar(const void *src, const void *org, float *yaw, float *pitch, float *dist)
{
    register u32 bits __asm__("$3");
    float v[4];
    float len[4];
    float *plen = len;
    u32 exp;

    VU0_LQC2(6, 0, src);
    if (org != 0) {
        ms_sub_origin(org);
    }
    ms_store_vector_lengths(v, plen);

    if (yaw != 0) {
        register float ratio __asm__("$f20") = v[2] / v[0];
        float ratio2;
        u32 mask = 0x7F800000;
        {
            union { float f; u32 u; } _u;
            _u.f = ratio;
            exp = _u.u;
        }
        __asm__("" :  : "r"(exp));
        exp &= mask;
        ratio2 = ratio;
        if (exp == mask) {
            if ((double)v[2] >= 0.0) {
                *yaw = 1.5707963705062866f;
            } else {
                *yaw = -1.5707963705062866f;
            }
        } else {
            if ((double)v[0] > 0.0) {
                *yaw = _ms_atanf(ratio);
            } else {
                *yaw = _ms_atanf(ratio) - 3.1415927410125732f;
            }
        }
        if (*yaw < -62.83185577392578f || *yaw > 62.83185577392578f) {
            _ms_printf(g_MsPolarErrorFmt, (double)*yaw, (double)v[2], (double)v[0], (double)ratio2, exp);
        }
    }

    if (pitch != 0) {
        float ratio = v[1] / len[1];
        u32 mask = 0x7F800000;
        {
            union { float f; u32 u; } _u;
            _u.f = ratio;
            exp = _u.u;
        }
        __asm__("" :  : "r"(exp));
        exp &= mask;
        if (exp == mask) {
            if ((double)v[1] >= 0.0) {
                *pitch = 1.5707963705062866f;
            } else {
                *pitch = -1.5707963705062866f;
            }
        } else {
            if ((double)len[1] > 0.0) {
                *pitch = _ms_atanf(ratio);
            } else {
                *pitch = _ms_atanf(ratio) - 3.1415927410125732f;
            }
        }
    }

    if (dist != 0) {
        if (len[0] >= 0.0f) {
            *dist = len[0];
        } else {
            *dist = -len[0];
            if (pitch != 0) {
                *pitch = -*pitch;
            }
        }
    }
}

void MsScaleAboutPoint(float *a, float *b, float *c)
{
    ms_scale_load(a, c);
    if (b != 0) {
        ms_scale_sub_center(b);
    }
    ms_scale_store(a);
}

void MsMulVector(float *v, float scale)
{
    ms_scale_xyzw(v, scale);
}

void MsDivVector(float *v, float scale)
{
    ms_div_xyzw(v, scale);
}

void MsCameraMatrix(float *dst, float *eye, float *at, float *up, float roll)
{
    float *p_dst = dst;
    float *p1;
    float *p_eye = eye;
    float *p_at = at;
    float v0[4];
    float v1[4];
    float *p_up = up;
    float s, ns, c;

    v0[0] = func_002E8648(roll);
    s = func_002E89C0(roll);
    ns = -s;
    c = v0[0];
    v0[1] = s;
    v1[1] = c;
    p1 = v1;
    v1[0] = ns;
    ms_look_at(p_dst, p_eye, p_at, p_up, v0, p1);
}

void MsScreenMatrix(Vec4 *dst, const Vec4 *screen)
{
    const Vec4 *offset = screen + 7;
    const Vec4 *scale = screen + 1;
    const Vec4 *origin = screen + 2;
    const Vec4 *center = screen + 3;
    const Vec4 *viewport = screen + 5;

    screen += 4;
    ms_screen_matrix(dst, scale, origin, center, viewport, screen, offset);
}

int MsVectorGetSide(float x, float z, float x2, float z2)
{
    struct { float a[4], b[4], c[4]; } v;

    v.a[0] = x;
    v.a[2] = z;
    v.b[0] = x2;
    v.b[2] = z2;
    v.a[1] = 0;
    v.b[1] = 0;
    ms_cross(v.c, v.a, v.b);
    if (v.c[1] < 0.0) {
        return -1;
    }
    return 0;
}


int Rng_ClockSeed(void) {
    u8 b[8];
    sceCdReadClock(b);
    return (b[0] ^ b[1] ^ b[2] ^ b[3] ^ b[4] ^ b[5] ^ b[6] ^ b[7]) + 1;
}

void MsRandMize(s32 arg0)
{
    s32 *output;
    s32 seed;
    s32 remaining;

    remaining = 0x43;
    seed = Rng_ClockSeed();
    seed *= arg0 + 1;
    /* DEBT(ORDER): independent seed updates retain original scheduling. */
    g_MsRndSeed = (seed * 0x420C56D7) + 0x2E0A;
    g_MsRndSeedClock = (seed * 0x599E67E6) + 0x301D;
    MsRnd();
    output = g_MsRandState;
    do
    {
        remaining -= 1;
        *output = MsRnd();
        output += 1;
    } while (remaining >= 0);
}

/* random number generator: LCG with multiplier 0x5D588B65 on the seed g_MsRndSeed */
int MsRnd(void) {
    s32 seed = g_MsRndSeed * 0x5D588B65 + 0x3C35;
    g_MsRndSeed = (seed >> 16) + (seed << 16);
    return g_MsRndSeed & 0x7FFFFFFF;
}

float frnd(void) {
    union { u32 u; float f; } v;

    v.u = (MsRnd() & 0x7FFFFF) | 0x3F800000;
    return v.f;
}

int MsRndClock(void) {
    int v;

    /* DEBT(TYPE): TkGetTotalSyncVCounter returns s64; this caller was compiled against an int prototype */
    v = g_MsRndSeedClock * 0x6C078965 + ((int (*)(void))TkGetTotalSyncVCounter)() + 0x4F07;
    g_MsRndSeedClock = (v >> 16) + (v << 16);
    return g_MsRndSeedClock & 0x7FFFFFFF;
}

int brnd(int i) {
    int v;
    g_MsRandState[i] = g_MsRandState[i] * g_BrndMulTable[i];
    g_MsRandState[i] ^= g_BrndXorTable[i];
    v = g_MsRandState[i];
    g_MsRandState[i] = (v >> 16) + (v << 16);
    return g_MsRandState[i] & 0x7FFFFFFF;
}

u8 *MsGetVectorBuildDateString(void) {
    return g_MsVectorBuildDateString;
}
