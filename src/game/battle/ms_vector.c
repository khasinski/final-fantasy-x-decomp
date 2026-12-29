/* tu_178 0x1ac0b8-0x1acfd8: low; ~Ms (config/tu_map.tsv) */
/* Math and random numbers for the battle and camera code. After two tests for running shakes come vector and matrix
 * functions on VU0: products, lengths, rotations, polar coordinates, camera and screen matrices. Then the random
 * generators: MsRnd with one seed, brnd with 68 separate streams, and one that mixes in the vertical sync counter.
 * The seeds are set from the console clock and that counter when the starting save data is set up. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/battle_party_stats.h"
#include "ffx/yi_snd_req.h"
#include "ms_vu0.h"

enum {
    BATTLE_RNG_STREAMS = 68,
    FLOAT_EXPONENT_MASK = 0x7F800000,
    FLOAT_FRACTION_MASK = 0x007FFFFF,
    FLOAT_ONE_BITS = 0x3F800000
};

int MsCameraCheckShake(int handle, int endpoint) {
    int active = 0;
    int axis;
    MsCameraState *camera;
    MsCameraTrack *track;

    endpoint &= 1;
    camera = &g_MsCameras[handle & 0xFF];
    track = &camera->rec[endpoint];
    for (axis = 0; axis < 3; axis++) {
        if (track->shake[axis].mode != 0) {
            active = -1;
            break;
        }
    }
    return active;
}

int MsScreenCheckShake(u32 screenId) {
    int active = 0;
    int axis;
    MsScreen *screen;
    if (screenId < 3) {
        screen = &ms_screen[screenId];
        for (axis = 0; axis < 2; axis++) {
            if (screen->shake[axis].mode != 0) {
                active = -1;
                break;
            }
        }
    }
    return active;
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

/* Length of the displacement in vf4. Planar distances omit the Y component.
   DEBT(FAKE): the volatile is not proved to be original. The original stores the length on the stack, loads it twice and
   ignores the first copy. Of 21 forms of MsVectorLen only a volatile gives that: as the value of a statement expression
   without a further read; with one ordinary read a load is missing (distance 1). An ordinary float gives no stack slot in the
   statement expression or in an inline function (9), an ordinary array there a store and no load (4). */
#define VECTOR_LENGTH(length) ({ volatile float len = (length); len; })

float MsVectorLen(float *v)
{
    VU0_LQC2(4, 0, v);
    return VECTOR_LENGTH(ms_length_xyz());
}

float MsVectorLen2D(float *v)
{
    VU0_LQC2(4, 0, v);
    return VECTOR_LENGTH(ms_length_xz());
}

float MsPointLen2D(float *a, float *b)
{
    MS_LOAD_DELTA_XZ(a, b);
    return VECTOR_LENGTH(ms_length_xz());
}

float MsPointLen(float *a, float *b)
{
    MS_LOAD_DELTA_XYZ(a, b);
    return VECTOR_LENGTH(ms_length_xyz());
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

float cosf(float);
float sinf(float);

/* X and Y have four fractional bits for the GS. Return the reciprocal of W. */
float MsRotTransPers(s32 *dst, float *matrix, float *point, int unusedMode)
{
    float out[4];

    ms_project_point(out, matrix, point);
    dst[0] = (s32)(out[0] * 16.0);
    dst[1] = (s32)(out[1] * 16.0);
    dst[3] = (s32)out[3];
    dst[2] = (s32)out[2];
    return 1.0f / out[3];
}

void MsRotMatrixX(float *dst, float *src, float angle)
{
    float v0[4];
    float v1[4];
    float *p1;
    float s, ns, c;

    v0[1] = cosf(angle);
    s = sinf(angle);
    ns = -s;
    c = v0[1];
    v0[2] = s;
    v1[2] = c;
    p1 = v1;
    v1[1] = ns;
    MS_ROTATE_MATRIX_X(dst, src, v0, p1);
}

void MsRotMatrixY(float *dst, float *src, float angle)
{
    float v0[4];
    float v1[4];
    float *p1;
    float s, ns, c;

    v0[0] = cosf(angle);
    s = sinf(angle);
    ns = -s;
    c = v0[0];
    v0[2] = s;
    v1[2] = c;
    p1 = v1;
    v1[0] = ns;
    MS_ROTATE_MATRIX_Y(dst, src, v0, p1);
}

void MsRotMatrixZ(float *dst, float *src, float angle)
{
    float v0[4];
    float v1[4];
    float *p1;
    float s, ns, c;

    v0[0] = cosf(angle);
    s = sinf(angle);
    ns = -s;
    c = v0[0];
    v0[1] = s;
    v1[1] = c;
    p1 = v1;
    v1[0] = ns;
    MS_ROTATE_MATRIX_Z(dst, src, v0, p1);
}

void MsVectorPolar2Rect(float *dst, const float *origin, float yaw, float pitch, float radius)
{
    float pitchBasis[4];
    float yawBasis[4];
    float *yawVector;

    pitchBasis[0] = cosf(pitch);
    pitchBasis[1] = sinf(pitch);
    yawBasis[0] = cosf(yaw);
    yawBasis[2] = sinf(yaw);
    yawVector = yawBasis;
    ms_polar_to_vector(pitchBasis, yawVector, radius);
    if (origin != 0) {
        ms_add_origin(origin);
    }
    VU0_SQC2(7, 0, dst);
}

extern char g_MsPolarErrorFmt[];

/* len[0] is the distance from the origin, len[1] the length in the XZ plane.
 * A saturated ratio selects a right angle without calling atanf.
 * The sign checks use double zero to retain the EE fptodp and dpcmp calls. */
void MsVectorRect2Polar(const void *src, const void *org, float *yaw, float *pitch, float *dist)
{
    float v[4];
    float len[4];
    float *plen = len;
    float ratio;
    u32 exp;

    VU0_LQC2(6, 0, src);
    if (org != 0) {
        ms_sub_origin(org);
    }
    ms_store_vector_lengths(v, plen);

    if (yaw != 0) {
        float yawRatio;

        ratio = yawRatio = v[2] / v[0];
        {
            union { float f; u32 u; } _u;
            _u.f = ratio;
            exp = _u.u;
        }
        exp &= FLOAT_EXPONENT_MASK;
        if (exp == FLOAT_EXPONENT_MASK) {
            if (v[2] >= 0.0) {
                *yaw = 1.5707963705062866f;
            } else {
                *yaw = -1.5707963705062866f;
            }
        } else {
            if (v[0] > 0.0) {
                *yaw = atanf(ratio);
            } else {
                *yaw = atanf(ratio) - 3.1415927410125732f;
            }
        }
        if (*yaw < -62.83185577392578f || *yaw > 62.83185577392578f) {
            printf(g_MsPolarErrorFmt, (double)*yaw, (double)v[2], (double)v[0], (double)yawRatio, exp);
        }
    }

    if (pitch != 0) {
        ratio = v[1] / len[1];
        {
            union { float f; u32 u; } _u;
            _u.f = ratio;
            exp = _u.u;
        }
        exp &= FLOAT_EXPONENT_MASK;
        if (exp == FLOAT_EXPONENT_MASK) {
            if (v[1] >= 0.0) {
                *pitch = 1.5707963705062866f;
            } else {
                *pitch = -1.5707963705062866f;
            }
        } else {
            if (len[1] > 0.0) {
                *pitch = atanf(ratio);
            } else {
                *pitch = atanf(ratio) - 3.1415927410125732f;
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

void MsScaleAboutPoint(float *point, float *center, float *factors)
{
    ms_scale_load(point, factors);
    if (center != 0) {
        ms_scale_sub_center(center);
    }
    ms_scale_store(point);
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

    v0[0] = cosf(roll);
    s = sinf(roll);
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

/* The save seed offset and current vertical sync count are combined by the caller. */
void MsRandMize(s32 seedOffset)
{
    s32 *output;
    s32 seed;
    s32 remaining;

    remaining = BATTLE_RNG_STREAMS - 1;
    seed = Rng_ClockSeed();
    seed *= seedOffset + 1;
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

/* Fill the fraction of 1.0f to obtain a sample in [1, 2). */
float frnd(void) {
    union { u32 u; float f; } v;

    v.u = (MsRnd() & FLOAT_FRACTION_MASK) | FLOAT_ONE_BITS;
    return v.f;
}

int MsRndClock(void) {
    int v;

    /* DEBT(TYPE): TkGetTotalSyncVCounter returns s64; this caller was compiled against an int prototype */
    v = g_MsRndSeedClock * 0x6C078965 + EE_PROTO(int (*)(void), TkGetTotalSyncVCounter)() + 0x4F07;
    g_MsRndSeedClock = (v >> 16) + (v << 16);
    return g_MsRndSeedClock & 0x7FFFFFFF;
}

int brnd(int stream) {
    int v;
    g_MsRandState[stream] = g_MsRandState[stream] * g_BrndMulTable[stream];
    g_MsRandState[stream] ^= g_BrndXorTable[stream];
    v = g_MsRandState[stream];
    g_MsRandState[stream] = (v >> 16) + (v << 16);
    return g_MsRandState[stream] & 0x7FFFFFFF;
}

u8 *MsGetVectorBuildDateString(void) {
    return g_MsVectorBuildDateString;
}

#ifndef FFX_PARTIAL_EE
/* MsRandMize reseeds the two generators used by MsRnd and MsRndClock. */
s32 g_MsRndSeed PAL_DATA("ms_rnd_seed") = 1;
s32 g_MsRndSeedClock PAL_DATA("ms_rnd_seed_clock") = 1;

/* MsRandMize initializes 68 battle RNG states. brnd uses the multiplier
 * and XOR mask at the same stream index before swapping the halfwords. */
s32 g_BrndMulTable[BATTLE_RNG_STREAMS] PAL_DATA("brnd_multipliers") = {
    0x7d2b89dd, 0x65542e9b, 0x0ebb6bd7, 0x35256ba6,
    0x509d2660, 0x5d2d3695, 0x5b147842, 0x1e80017c,
    0x67b5316a, 0x17bb3f01, 0x4c302a37, 0x01402228,
    0x464279a5, 0x2fdb6f1d, 0x43642f54, 0x5f580f83,
    0x38c90cf4, 0xca6dd8a7, 0xbe8e2b3e, 0x87fcb865,
    0xebcecf08, 0xdab84ab0, 0x85d359d2, 0xdf31b81b,
    0xffadd5bc, 0xf85288bf, 0x97551d91, 0x523bf81e,
    0x35f042c4, 0xb7e893e2, 0x9c14cfb9, 0xb33c0c51,
    0x6293079a, 0x1779156f, 0xced4b944, 0x6d883085,
    0x3863428b, 0x4a65c695, 0x9b9f0a9d, 0x82546d1d,
    0xd75c27f8, 0x3bd78424, 0x5fd4df1d, 0xdd1c81cf,
    0x4c9a8652, 0x7708a851, 0xf9a41118, 0x70251aba,
    0x1c62248c, 0x12536864, 0x4cef37da, 0x09afa9e8,
    0xf3418857, 0xbc4a5cf2, 0xb42a28bd, 0x58776fd1,
    0xa306320e, 0x53e6b0ee, 0x47e4cbee, 0xa45dee02,
    0x2614b577, 0x22abb5af, 0x456a386d, 0xaa5ee91e,
    0x542aa806, 0xa451100a, 0xef0398b0, 0x2a14c998,
};

u16 g_BrndXorTable[BATTLE_RNG_STREAMS] PAL_DATA("brnd_xor_masks") = {
    0x2813, 0x5ff3, 0x2ba9, 0xde78, 0xb475, 0xc2a2, 0x69c5, 0x04e9,
    0xac84, 0xdcf5, 0x7921, 0xb61a, 0xfb8d, 0xb409, 0xe307, 0x3322,
    0x4c28, 0xba54, 0x52ab, 0x3f77, 0x023e, 0x48e2, 0xec4f, 0xa44a,
    0x9e54, 0x3551, 0x1f71, 0x6319, 0x249d, 0xbf35, 0x5a75, 0x7fdf,
    0x73a5, 0xabed, 0x40ef, 0x3af2, 0xaaf7, 0xc892, 0x6f45, 0x9918,
    0x9c95, 0x807d, 0xa1b8, 0x04f3, 0x3c4c, 0x836d, 0x9145, 0xe319,
    0x3f88, 0xe911, 0xd19f, 0x2d08, 0x92d0, 0x47fb, 0xe9b3, 0xc131,
    0x598a, 0x5e94, 0xf543, 0xdbb1, 0xd816, 0x2599, 0xe116, 0x1d9c,
    0xdc95, 0xc038, 0xa2c7, 0x8e6a,
};
#endif
