/* tu_038 0x1201b0-0x120cf8: low; ~Sg (config/tu_map.tsv) */
/* Rotation math of the characters: a direction vector from two angles in degrees, a matrix from a direction,
 * conversion between matrix and quaternion, and blending of two quaternions (slerp). The head turning in ch_neck.c
 * and the bone matrices in ch_1074A8.c blend with the quaternions; the wind in ch_113FF8.c and the shadows in
 * ch_10AD70.c take their direction from the angles. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

#ifdef FFX_TARGET_OPM
#include "vu0.h"
extern char g_SgRadianError[];
extern char g_SgCommonHeader[];
extern char g_SgRadianErrorFmt[];
void Sg_AssertMsg(int flag, const char *expr, const char *file, int line, char *fmt, int pc, ...);
#endif

static inline float sg_1201B0_deg2rad(float deg)
{
    float rad = deg * 3.141592f / 180.0f;
#ifdef FFX_TARGET_OPM
    if (!(rad < 62.83184f && rad > -62.83184f)) {
        s32 ra;

        MIPS_STORE_RA_T7(&ra);
        Sg_AssertMsg(2, g_SgRadianError, g_SgCommonHeader, 119, g_SgRadianErrorFmt, ra, rad);
        return rad;
    }
#endif
    while (rad > 3.141592f) {
        rad -= 3.141592f * 2.0f;
    }
    while (rad < -3.141592f) {
        rad += 3.141592f * 2.0f;
    }
    return rad;
}

void Sg_CreateVectorFromHV(float *v, float a, float b)
{
    v[1] = sinf(sg_1201B0_deg2rad(b));
    v[0] = sinf(sg_1201B0_deg2rad(a)) * cosf(sg_1201B0_deg2rad(b));
    v[2] = cosf(sg_1201B0_deg2rad(a)) * cosf(sg_1201B0_deg2rad(b));
    v[3] = 1.0f;
}

void sceVu0OuterProduct(void *a, void *b, void *c);

void Sg_VectorToMatrix2(float (*m)[4], float *v)
{
    float tmp[4];
    float v1[4];
    float v2[4];
    float v3[4];
    float up[4];

    up[0] = 0.0f;
    up[1] = -1.0f;
    up[2] = 0.0f;
    tmp[0] = v[0];
    tmp[1] = v[1];
    tmp[2] = v[2];
    tmp[3] = 1.0f;
    sceVu0Normalize(v2, tmp);
    sceVu0OuterProduct(tmp, up, v2);
    sceVu0Normalize(v1, tmp);
    sceVu0OuterProduct(tmp, v1, v2);
    sceVu0Normalize(v3, tmp);
    sceVu0UnitMatrix(m);
    m[0][0] = v2[0];
    m[0][1] = v2[1];
    m[0][2] = v2[2];
    m[1][0] = v3[0];
    m[1][1] = v3[1];
    m[1][2] = v3[2];
    m[2][0] = v1[0];
    m[2][1] = v1[1];
    m[2][2] = v1[2];
}

typedef struct {
    int a[3];
} Next3;
extern const Next3 g_SgMatrixToQuatNextAxis;

void Sg_MatrixToQuaternion(float (*m)[4], float *q)
{
    float tmp[4];
    Next3 nxt = g_SgMatrixToQuatNextAxis;
    float tr = m[0][0] + m[1][1] + m[2][2];
    float s;

    if ((double)tr > 0.0) {
        s = sqrtf(tr + 1.0);
        q[3] = s * 0.5;
        s = 0.5 / s;
        q[0] = (m[1][2] - m[2][1]) * s;
        q[1] = (m[2][0] - m[0][2]) * s;
        q[2] = (m[0][1] - m[1][0]) * s;
    } else {
        int i = 0;
        int j;
        int k;

        if (m[1][1] > m[0][0]) {
            i = 1;
        }
        if (m[2][2] > m[i][i]) {
            i = 2;
        }
        j = nxt.a[i];
        k = nxt.a[j];
        s = sqrtf((m[i][i] - (m[j][j] + m[k][k])) + 1.0);
        tmp[i] = s * 0.5;
        if ((double)s != 0.0) {
            s = 0.5 / s;
        }
        tmp[3] = (m[j][k] - m[k][j]) * s;
        tmp[j] = (m[i][j] + m[j][i]) * s;
        tmp[k] = (m[i][k] + m[k][i]) * s;
        q[0] = tmp[0];
        q[1] = tmp[1];
        q[2] = tmp[2];
        q[3] = tmp[3];
    }
}

void Sg_QuaternionToMatrix(float *q, float (*m)[4]) {
    float qx = q[0];
    float qy = q[1];
    float qz = q[2];
    float x2 = 2.0f * qx;
    float y2 = 2.0f * qy;
    float qw = q[3];
    float z2 = 2.0f * qz;
    float xx = qx * x2;
    float zz = qz * z2;
    float wy = qw * y2;
    float yz = qy * z2;
    float xy = qx * y2;
    float xz = qx * z2;
    float wz = qw * z2;
    float wx = qw * x2;
    float yy = qy * y2;
    float m11;

    m[0][0] = (float)(1.0 - (double)(yy + zz));
    m[1][0] = xy - wz;
    m[2][0] = xz + wy;
    m[0][1] = xy + wz;
    m[3][0] = 0.0f;
    m11 = (float)(1.0 - (double)(xx + zz));
    m[2][1] = yz - wx;
    m[0][2] = xz - wy;
    m[1][2] = yz + wx;
    m[1][1] = m11;
    m[3][1] = 0.0f;
    m[2][2] = (float)(1.0 - (double)(xx + yy));
    m[0][3] = 0.0f;
    m[3][3] = 1.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[3][2] = 0.0f;
}

extern double acos(double);

void Sg_QuaternionSlerp(float *q0, float *q1, float *out, float t)
{
    float tmp[4];
    float dot = q0[0] * q1[0] + q0[1] * q1[1] + q0[2] * q1[2] + q0[3] * q1[3];
    float s0;
    float s1;

    if ((double)dot < 0.0) {
        dot = -dot;
        tmp[0] = -q1[0];
        tmp[1] = -q1[1];
        tmp[2] = -q1[2];
        tmp[3] = -q1[3];
    } else {
        tmp[0] = q1[0];
        tmp[1] = q1[1];
        tmp[2] = q1[2];
        tmp[3] = q1[3];
    }

    if ((double)(1.0f - dot) > 0.0001) {
        float omega = acos((double)dot);
        float sinom = sin((double)omega);
        s0 = sin((double)((1.0f - t) * omega)) / (double)sinom;
        s1 = sin((double)(t * omega)) / (double)sinom;
    } else {
        s0 = 1.0f - t;
        s1 = t;
    }

    out[0] = s0 * q0[0] + s1 * tmp[0];
    out[1] = s0 * q0[1] + s1 * tmp[1];
    out[2] = s0 * q0[2] + s1 * tmp[2];
    out[3] = s0 * q0[3] + s1 * tmp[3];
}
