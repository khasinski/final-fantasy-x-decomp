/* tu_351 0x2dce38-0x2ddb48: low; ~FFXVu0InnerProduct (config/tu_map.tsv) */
/* Matrix and vector library on VU0 (sceVu0*), used by the graphics modules and the battle-effect overlays. It has
 * products, normalizing, interpolation, number conversion and rotation about the axes, the camera, view-screen, light
 * and drop-shadow matrices, and the projection and clip test of points. The last function resets VIF0 and VU0 and
 * sends VIF0 a reset packet; Sg_MainInit calls it at program start. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/vu0_dev.h"
#include "ffx/vu0_lib.h"

void sceVu0MulMatrix(void *dst, const void *left, const void *right)
{
    libvu0_mul_matrix(dst, left, right);
}

void sceVu0OuterProduct(void *dst, const void *lhs, const void *rhs)
{
    libvu0_cross(dst, lhs, rhs);
}

/* dot product of the xyz of two vectors */
float sceVu0InnerProduct(const void *lhs, const void *rhs)
{
    return libvu0_dot(lhs, rhs);
}

void sceVu0Normalize(void *dst, void *src)
{
    libvu0_normalize(dst, src);
}

void sceVu0TransposeMatrix(void *dst, const void *src)
{
    libvu0_transpose(dst, src);
}

void sceVu0InversMatrix(void *dst, const void *src)
{
    libvu0_inverse_rigid(dst, src);
}

void sceVu0DivVector(void *dst, const void *src, float divisor)
{
    libvu0_div(dst, src, divisor);
}

void sceVu0DivVectorXYZ(void *dst, const void *src, float divisor)
{
    libvu0_div_xyz(dst, src, divisor);
}

void sceVu0InterVector(void *dst, const void *lhs, const void *rhs, float weight)
{
    libvu0_lerp(dst, lhs, rhs, weight);
}

void sceVu0AddVector(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    libvu0_add(dst, lhs, rhs);
}

void sceVu0SubVector(Vec4 *dst, Vec4 *lhs, Vec4 *rhs)
{
    libvu0_sub(dst, lhs, rhs);
}

void sceVu0MulVector(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    libvu0_mul(dst, lhs, rhs);
}

void sceVu0ScaleVector(void *dst, void *src, float scale)
{
    libvu0_scale(dst, src, scale);
}

void sceVu0TransMatrix(Blk64 *dst, Blk64 *src, float *offset)
{
    libvu0_translate(dst, src, offset);
}

void sceVu0CopyVector(void *pa, void *pb)
{
    libvu0_copy_vector(pa, pb);
}

void sceVu0CopyMatrix(void *pa, void *pb)
{
    libvu0_copy_matrix(pa, pb);
}

void sceVu0FTOI4Vector(void *dst, const void *src)
{
    libvu0_ftoi4(dst, src);
}

void sceVu0FTOI0Vector(void *dst, const void *src)
{
    libvu0_ftoi0(dst, src);
}

void sceVu0ITOF4Vector(void *dst, const void *src)
{
    libvu0_itof4(dst, src);
}

void sceVu0ITOF0Vector(void *dst, const void *src)
{
    libvu0_itof0(dst, src);
}

void sceVu0UnitMatrix(void *dst)
{
    libvu0_unit_matrix(dst);
}


#if VU0_ASM
void _sceVu0ecossin(int unused0, int unused1, int unused2, int negate);
INCLUDE_HASM("game/platform/vu0_math", _sceVu0ecossin);

INCLUDE_HASM("game/platform/vu0_math", sceVu0RotMatrixZ);

INCLUDE_HASM("game/platform/vu0_math", sceVu0RotMatrixX);

INCLUDE_HASM("game/platform/vu0_math", sceVu0RotMatrixY);
#else
extern float g_Vu0SinCoeffs[4]; /* Taylor coefficients of the sine: x^9, x^7, x^5, x^3 */

/* sine and cosine of an angle, from x = pi / 2 - |angle| and the sign of the angle */
static inline void libvu0_ecossin(float x, int negative, float *sine, float *cosine)
{
    float square = x * x;
    float power = x * square;
    float sum = x;
    float root;
    int i;

    for (i = 3; i >= 0; i--) {
        sum += g_Vu0SinCoeffs[i] * power;
        power *= square;
    }
    root = vu0m_sqrt(1.0f - sum * sum);
    *sine = negative ? 0.0f - root : root;
    *cosine = sum;
}

/* The part shared by the three functions below in the original, with its arguments and results in VU0 registers:
 * $vf6.x = x, $vf4 = (sine, cosine, 0, 0), $vf5 = 0. Nothing calls it here. */
void _sceVu0ecossin(int unused0, int unused1, int unused2, int negate)
{
    float sine, cosine;

    libvu0_ecossin(vu0_regs.vf[6].f[0], negate, &sine, &cosine);
    vu0_regs.vf[4] = vu0m_vec(sine, cosine, 0.0f, 0.0f);
    vu0_regs.vf[5] = vu0m_vec(0.0f, 0.0f, 0.0f, 0.0f);
}

static inline void libvu0_rotate(void *dst, const void *src, int axis, float angle)
{
    float x = 1.5707963705062866f - (angle < 0.0f ? 0.0f - angle : angle);
    float sine, cosine;

    libvu0_ecossin(x, angle < 0.0f, &sine, &cosine);
    vu0m_rotate(dst, src, axis, sine, cosine);
}

/* dst = R * src, R being the rotation about one axis by an angle from -pi to pi */
void sceVu0RotMatrixZ(void *dst, void *src, float angle)
{
    libvu0_rotate(dst, src, 2, angle);
}

void sceVu0RotMatrixX(void *dst, void *src, float angle)
{
    libvu0_rotate(dst, src, 0, angle);
}

void sceVu0RotMatrixY(void *dst, void *src, float angle)
{
    libvu0_rotate(dst, src, 1, angle);
}
#endif

void sceVu0RotMatrix(void *m, void *src, float *v)
{
    sceVu0RotMatrixZ(m, src, v[2]);
    sceVu0RotMatrixY(m, m, v[1]);
    sceVu0RotMatrixX(m, m, v[0]);
}

void sceVu0ClampVector(void *dst, const void *src, float lower, float upper)
{
    libvu0_clamp(dst, src, lower, upper);
}

void sceVu0CameraMatrix(void *dst, float *position, void *direction, s32 *up) {
    u8 sp[0x10];
    u8 sp10[0x10];
    u8 sp20[0x20];
    u8 sp40[0x10];

    sceVu0UnitMatrix(sp);
    sceVu0OuterProduct(sp40, up, direction);
    sceVu0Normalize(sp, sp40);
    sceVu0Normalize(sp20, direction);
    sceVu0OuterProduct(sp10, sp20, sp);
    sceVu0TransMatrix((Blk64 *) sp, (Blk64 *) sp, position);
    sceVu0InversMatrix(dst, (const u_long128 *)sp);
}

void sceVu0NormalLightMatrix(float *m, void *r0, void *r1, void *r2)
{
    u8 sp[0x10];

    sceVu0ScaleVector(sp, r0, -1.0f);
    sceVu0Normalize(&m[0], sp);
    sceVu0ScaleVector(sp, r1, -1.0f);
    sceVu0Normalize(&m[4], sp);
    sceVu0ScaleVector(sp, r2, -1.0f);
    sceVu0Normalize(&m[8], sp);
    m[12] = m[13] = m[14] = 0.0f;
    m[15] = 1.0f;
    sceVu0TransposeMatrix((u_long128 *)m, (const u_long128 *)m);
}

void sceVu0LightColorMatrix(Vec4 *m, void *r0, void *r1, void *r2, void *r3)
{
    sceVu0CopyVector(&m[0], r0);
    sceVu0CopyVector(&m[1], r1);
    sceVu0CopyVector(&m[2], r2);
    sceVu0CopyVector(&m[3], r3);
}

void sceVu0ViewScreenMatrix(void *a, float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8)
{
    Vec4 *m = a;
    Vec4 sp[4];
    float f20 = (-f6 * f7 + f5 * f8) / (-f7 + f8);
    float f21 = f8 * f7 * (-f5 + f6) / (-f7 + f8);

    sceVu0UnitMatrix(m);
    m[0].x = f0;
    m[1].y = f0;
    m[2].z = 0.0f;
    m[2].w = m[3].z = 1.0f;
    m[3].w = 0.0f;
    sceVu0UnitMatrix(sp);
    sp[0].x = f1;
    sp[1].y = f2;
    sp[2].z = f21;
    sp[3].x = f3;
    sp[3].y = f4;
    sp[3].z = f20;
    sceVu0MulMatrix(m, sp, m);
}

void sceVu0DropShadowMatrix(float *out, float *p, float x, float y, float z, int flag)
{
    if (flag != 0) {
        float px = p[0];
        float py = p[1];
        float pz = p[2];
        float d = 1.0f - (x * px + y * py + z * pz);

        out[0] = x * px + d;
        out[4] = y * px;
        out[8] = z * px;
        out[12] = -px;
        out[1] = x * py;
        out[5] = y * py + d;
        out[9] = z * py;
        out[13] = -py;
        out[2] = x * pz;
        out[6] = y * pz;
        out[10] = z * pz + d;
        out[14] = -pz;
        out[3] = x;
        out[7] = y;
        out[11] = z;
        out[15] = d - 1.0f;
    } else {
        float px = p[0];
        float py = p[1];
        float pz = p[2];
        float dot = x * px + y * py + z * pz;
        float inv = -1.0f / dot;

        out[0] = inv * (x * px - dot);
        out[4] = inv * (y * px);
        out[8] = inv * (z * px);
        out[12] = inv * -px;
        out[1] = inv * (x * py);
        out[5] = inv * (y * py - dot);
        out[9] = inv * (z * py);
        out[13] = inv * -py;
        out[2] = inv * (x * pz);
        out[6] = inv * (y * pz);
        out[10] = inv * (z * pz - dot);
        out[14] = inv * -pz;
        out[3] = 0.0f;
        out[7] = 0.0f;
        out[11] = 0.0f;
        out[15] = inv * -dot;
    }
}

void sceVu0RotTransPersN(void *dst, const void *matrix, const void *src, int count, int integerDepth)
{
    libvu0_project_points(dst, matrix, src, count, integerDepth);
}

void sceVu0RotTransPers(void *a, void *b, void *c, int flag)
{
    libvu0_project_point(a, b, c, flag);
}

void sceVu0CopyVectorXYZ(void *dst, float *src)
{
    float *d = dst;

    d[0] = src[0];
    d[1] = src[1];
    d[2] = src[2];
}

void sceVu0InterVectorXYZ(void *dst, const void *lhs, const void *rhs, float weight)
{
    libvu0_lerp_xyz(dst, lhs, rhs, weight);
}

void sceVu0ScaleVectorXYZ(void *dst, const void *src, float scale)
{
    libvu0_scale_xyz(dst, src, scale);
}

int sceVu0ClipScreen(void *a)
{
    return libvu0_clip_screen(a);
}

int sceVu0ClipScreen3(void *a, void *b, void *c)
{
    return libvu0_clip_screen3(a, b, c);
}

int sceVu0ClipAll(const void *lower, const void *upper, const void *matrix, const void *vertices, int count)
{
    int flags;

    LIBVU0_ALL_OUTSIDE(flags, lower, upper, matrix, vertices, count);
    return flags;
}

extern u_long128 _ffx_g_Vif0ResetPacket[2] __asm__("g_Vif0ResetPacket");

void sceVpu0Reset(void)
{
    *(volatile u32 *)0x10003830 = 0; /* volatile: VIF0_MARK (HW MMIO) */
    *(volatile u32 *)0x10003820 = 0; /* volatile: VIF0_ERR (HW MMIO) */
    *(volatile u32 *)0x10003810 = 1; /* volatile: VIF0_FBRST (HW MMIO) */
    VU0_RESET_SYNC();
    *(volatile u_long128 *)0x10004000 = _ffx_g_Vif0ResetPacket[0]; /* volatile: VIF0_FIFO (HW MMIO) */
    *(u_long128 *)0x10004000 = _ffx_g_Vif0ResetPacket[1];
}

#ifndef FFX_PARTIAL_EE
/* Coefficients in VU lane order for the x^9, x^7, x^5 and x^3 terms. */
float g_Vu0SinCoeffs[4] PAL_DATA("vu0_sin_coeffs") = {
    2.6018870e-6f, -1.98074136e-4f, 8.3330255e-3f, -1.66666567e-1f
};
/* The VIF0 reset path writes both quadwords directly to the FIFO. */
u_long128 _ffx_g_Vif0ResetPacket[2] PAL_DATA("vif0_reset") = {
    U128(0500000000000000, 2000000001000404),
    U128(0000000000000000, 0000000004000000)
};
#endif
