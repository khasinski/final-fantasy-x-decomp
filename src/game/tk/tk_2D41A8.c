/* tu_338 0x2d41a8-0x2d5b90: low; ~Tk (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: pad/vector helpers (see w10.h). */
#include "common.h"

float fabsf(float);
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/sif_rpc.h"

void func_002D41A8(s32 unused, u16 b, s32 c) {
    g_TkSyncHTable[c] = b;
    D_0078B138[c] = -1;
}

void func_002D41D8(void) {
}

void func_002D41E0(void) {
}

void TkRestartSyncH(int v) {
}

void TkFlushSyncH(int v) {
}

s32 TkGetSyncH(s32 i) {
    return g_TkSyncHTable[i];
}

void func_002D4210(void) {
}

float CIsin(float x) {
    return func_002E89C0(x);
}

float CIcos(float x) {
    return func_002E8648(x);
}

float CItan(float x) {
    return func_002E8AB0(x);
}

float TkMtSquareAdd(float x, float y, float z) {
    return x * x + y * y + z * z;
}

float sqrtf(float);

float TkMtSquareRoot(float v)
{
    return sqrtf(v);
}

void TkNormalFVector(void *a) {
    sceVu0Normalize(a, a);
}

float Math_WrapAngleFloor(float x)
{
    float t = x + 3.1415927f;

    t -= floorf(t / 6.2831855f) * 6.2831855f;
    return t - 3.1415927f;
}

float Math_WrapAngle(float a) {
    float var_f0;

    var_f0 = a;
    if (var_f0 < -3.1415927f) {
        do {
            var_f0 += 6.2831855f;
        } while (var_f0 < -3.1415927f);
    }
    if (var_f0 > 3.1415927f) {
        do {
            var_f0 -= 6.2831855f;
        } while (var_f0 > 3.1415927f);
    }
    return var_f0;
}

float Math_ClampPi(float x)
{
    if (x < -3.1415927f) {
        x = -3.1415927f;
    }
    if (x > 3.1415927f) {
        x = 3.1415927f;
    }
    return x;
}

float CIatan2(float y, float x) {
    return func_002E94A0(y, x);
}

float func_002D4430(float value)
{
    return CIatan2(value, 1.0f);
}

s32 Math_SinTable(s32 a)
{
    a &= 0x7FFF;
    if (a < 0x2000) {
        return g_MathSinQuarterTable[a];
    }
    if (a < 0x4000) {
        return g_MathSinQuarterTable[0x3FFF - a];
    }
    a -= 0x4000;
    if (a < 0x2000) {
        return -g_MathSinQuarterTable[a];
    }
    return -g_MathSinQuarterTable[0x3FFF - a];
}

s32 Math_SinTable2(s32 a) {
    return Math_SinTable(a);
}

s32 Math_CosTable(s32 a) {
    return Math_SinTable(a + 0x2000);
}

extern float D_00576040;

float Math_Atan2XZ(float a, float b, float c, float d)
{
    float dx = c - a;
    float dy = d - b;

    if (__builtin_fabsf(dx) == 0.0f) {
        if (dy >= 0.0f) {
            return 1.5707964f;
        }
        return -1.5707964f;
    }
    if (__builtin_fabsf(dy) == 0.0f) {
        if (dx >= 0.0f) {
            return D_00576040;
        }
        return 3.1415927f;
    }
    return func_002E94A0(dy, dx);
}

void Math_YawPitchTo(float *out0, float *out1, float x1, float y1, float z1, float x2, float y2, float z2)
{
    float ox2 = x2;
    float oz2 = z2;
    float r0;
    float r1;

    x2 -= x1;
    z2 -= z1;
    r0 = Math_Atan2XZ(x1, z1, ox2, oz2);
    r1 = Math_Atan2XZ(0.0f, y1, sqrtf(x2 * x2 + z2 * z2), y2);
    *out0 = r0;
    *out1 = r1;
}

float Math_MinAbs(float a, float b)
{
    float r;

    a = __builtin_fabsf(a);
    r = b;
    if (a < r) {
        r = a;
    }
    return r;
}

float Math_AngleStep(float a, float b, float c)
{
    register float b_tmp __asm__("$f22") = b;
    float b_save;
    float diff;
    float step;

    __asm__("" : "+f"(b_tmp));
    b_save = b_tmp;
    __asm__("" : "+f"(b_save));
    diff = Math_WrapAngle(b_save - a);
    step = Math_MinAbs(diff, c);
    if (step == c) {
        if (diff < 0.0f) {
            a -= step;
        } else {
            a += step;
        }
    } else {
        a = b_save;
    }
    return Math_WrapAngle(a);
}

float Math_AngleStepTo(float a, float b, float c)
{
    float t = a + c;
    float p = (a - b) * (t - b);

    float r;

    if (p == 0.0f) {
        r = b;
    } else if (p > 0.0f) {
        r = t;
    } else {
        r = b;
    }
    return Math_WrapAngle(r);
}

float Math_AngleStepMode(int mode, float a, float b, float c)
{
    float r;

    switch (mode) {
    case 1:
        r = Math_AngleStepTo(a, b, c);
        break;
    case 2:
        r = Math_AngleStepTo(a, b, -c);
        break;
    default:
        r = Math_AngleStep(a, b, c);
        break;
    }
    return r;
}

int Math_FacingWithin(float a, float b, float c, float d, float e, float f)
{
    float r = Math_Atan2XZ(c, d, e, f);

    r = Math_WrapAngle(r - a);
    if (Math_MinAbs(r, b) < b) {
        return 1;
    }
    return 0;
}

int Math_InRadius(float w, float x, float y, float z)
{
    if (x * x + y * y + z * z <= w * w) {
        return 1;
    }
    return 0;
}

int Math_AngleTo15Bits(float x)
{
    float a = Math_WrapAngle(x);

    if (a < 0.0f) {
        a += 6.2831855f;
    }
    return (int)(a * 32768.0f / 6.2831855f) & 0x7FFF;
}

int Math_AngleTo12Bits(float x)
{
    float a = Math_WrapAngle(x);

    if (a < 0.0f) {
        a += 6.2831855f;
    }
    return (int)(a * 4096.0f / 6.2831855f) & 0xFFF;
}

float Math_AngleFrom15Bits(int a)
{
    return Math_WrapAngle((float)(a & 0x7FFF) * 6.2831855f * 0.000030517578125f);
}

float Math_AngleFrom12Bits(int a)
{
    return Math_WrapAngle((float)(a & 0xFFF) * 6.2831855f * 0.000244140625f);
}

void Math_UnitMatrix(float (*m)[4])
{
    int i;
    int j;
    float one = 1.0f;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m[i][j] = 0.0f;
        }
    }
    for (i = 0; i < 4; i++) {
        m[i][i] = one;
    }
}

void Math_TransposeMatrix(float (*m)[4])
{
    float t[4][4];
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            t[i][j] = m[i][j];
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m[j][i] = t[i][j];
        }
    }
}

void Math_RotZMatrix(float (*m)[4], int angle)
{
    float a = angle;
    float s = func_002E89C0(a);
    float c = func_002E8648(a);

    Math_UnitMatrix(m);
    m[0][0] = c;
    m[0][1] = -s;
    m[1][0] = s;
    m[1][1] = c;
    Math_TransposeMatrix(m);
}

void Math_RotYMatrix(float (*m)[4], int angle)
{
    float a = angle;
    float s = func_002E89C0(a);
    float c = func_002E8648(a);

    Math_UnitMatrix(m);
    m[0][0] = c;
    m[2][0] = -s;
    m[0][2] = s;
    m[2][2] = c;
    Math_TransposeMatrix(m);
}

void Math_RotXMatrix(float (*m)[4], int angle)
{
    float a = angle;
    float s = func_002E89C0(a);
    float c = func_002E8648(a);

    Math_UnitMatrix(m);
    m[1][1] = c;
    m[1][2] = -s;
    m[2][1] = s;
    m[2][2] = c;
    Math_TransposeMatrix(m);
}

void Math_ApplyMatrixDiscard(void *unused, float *m, Vec4 *v)
{
    float t[4];
    int i;

    for (i = 0; i < 4; i++) {
        t[i] = m[i] * v->x + m[i + 4] * v->y + m[i + 8] * v->z + m[i + 12] * v->w;
    }
}

void Math_MulMatrixDiscard(void *unused, float (*a)[4], float (*b)[4])
{
    float t[4][4];
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            t[j][i] = a[0][j] * b[i][0] + a[1][j] * b[i][1] + a[2][j] * b[i][2] + a[3][j] * b[i][3];
        }
    }
}

void Math_PolarToVector(float *out, float a, float b, float c)
{
    float componentY;
    float angleC;
    float angleB;

    angleB = b;
    angleC = Math_WrapAngle(c);
    /* DEBT(ORDER): independent angle updates retain original float scheduling. */
    if (angleC > 1.5707964f)
    {
        angleB += 3.1415927f;
        angleC = 3.1415927f - angleC;
    }
    if (angleC < -1.5707964f)
    {
        angleB += 3.1415927f;
        angleC += 3.1415927f;
    }
    angleB = Math_WrapAngle(angleB);
    componentY = CIsin(angleC) * a;
    out[3] = 1.0f;
    out[1] = componentY;
    a = a * CIcos(angleC);
    out[0] = CIcos(angleB) * a;
    out[2] = (float) (CIsin(angleB) * a);
}

void TkMtCalcSplineAt(float *out, Vec4 *pts, s32 n, s32 mode, float t)
{
    float w[4] __attribute__((aligned(16)));
    float tt;
    float step;
    float u;
    s32 idx;
    Vec4 *p;

    if (t < 0.0f) {
        tt = 0.0f;
    } else if (t > 1.0f) {
        tt = 1.0f;
    } else {
        tt = t;
    }

    if (mode != 0) {
        switch (n) {
        case 0:
        case 1:
            return;
        case 2:
            if (tt == 0.0f) {
                return;
            }
            if (tt == 1.0f) {
                return;
            }
            {
                float s = 1.0f - tt;
                out[0] = s * pts[0].x + tt + pts[1].x;
                out[1] = s * pts[0].y + tt + pts[1].y;
                out[2] = s * pts[0].z + tt + pts[1].z;
                out[3] = s * pts[0].w + tt + pts[1].w;
            }
            return;
        }
    } else {
        switch (n) {
        case 0:
        case 1:
            out[1] = 0.0f;
            out[0] = 1.0f;
            out[2] = 0.0f;
            out[3] = 1.0f;
            return;
        case 2:
            out[0] = pts[1].x - pts[0].x;
            out[1] = pts[1].y - pts[0].y;
            out[2] = pts[1].z - pts[0].z;
            out[3] = 0.0f;
            TkNormalFVector((Vec4 *)out);
            out[3] = 1.0f;
            return;
        }
    }

    n -= 2;
    step = 1.0f / (float)n;
    idx = (s32)(tt / step);
    u = (tt - (float)idx * step) * (float)n;
    while (u < 0.0f) {
        u += 1.0f;
        idx--;
    }
    while (u > 1.0f) {
        u -= 1.0f;
        idx++;
    }
    if (idx < 0) {
        u = 0.0f;
        idx = 0;
    }
    if (idx >= n) {
        u = 1.0f;
        idx = n - 1;
    }

    p = pts;
    if (mode != 0) {
        float om = 1.0f - u;
        w[2] = u * u * 0.5f;
        w[1] = u * om + 0.5f;
        w[0] = om * om * 0.5f;
        p += idx;
        __asm__ volatile("lqc2     $vf4, 0x0(%0)\n"
                         "lqc2     $vf1, 0x0(%1)\n"
                         "lqc2     $vf2, 0x10(%1)\n"
                         "lqc2     $vf3, 0x20(%1)\n"
                         "vmulax.xyzw ACC, $vf1, $vf4x\n"
                         "vmadday.xyzw ACC, $vf2, $vf4y\n"
                         "vmaddz.xyzw $vf5, $vf3, $vf4z\n"
                         "sqc2     $vf5, 0x0(%2)"
                         :
                         : "r"(w), "r"(p), "r"(out)
                         : "memory");
    } else {
        w[2] = u;
        w[0] = u - 1.0f;
        w[1] = 1.0f - (u + u);
        p += idx;
        __asm__ volatile("lqc2     $vf4, 0x0(%0)\n"
                         "lqc2     $vf1, 0x0(%1)\n"
                         "lqc2     $vf2, 0x10(%1)\n"
                         "lqc2     $vf3, 0x20(%1)\n"
                         "vmulax.xyzw ACC, $vf1, $vf4x\n"
                         "vmadday.xyzw ACC, $vf2, $vf4y\n"
                         "vmaddz.xyzw $vf5, $vf3, $vf4z\n"
                         "vmul.xyzw $vf6, $vf5, $vf5\n"
                         "vaddy.x  $vf6, $vf6, $vf6y\n"
                         "vaddz.x  $vf6, $vf6, $vf6z\n"
                         "vrsqrt   Q, $vf0w, $vf6x\n"
                         "vwaitq\n"
                         "vmulq.xyz $vf6, $vf5, Q\n"
                         "vaddx.w  $vf6, $vf0, $vf0x\n"
                         "sqc2     $vf6, 0x0(%2)"
                         :
                         : "r"(w), "r"(p), "r"(out)
                         : "memory");
    }
}

void TkMtCalcSpline(float *out, Vec4 *pts, s32 c, float f) {
    TkMtCalcSplineAt(out, pts, c, 1, f);
}

void TkMtCalcSplineTangent(float *out, Vec4 *pts, s32 c, float f) {
    TkMtCalcSplineAt(out, pts, c, 0, f);
}

void TkMtCalcSpline3At(float *out, Vec4 *pts, s32 n, s32 mode, float t)
{
    float w[4] __attribute__((aligned(16)));
    float tt;
    float step;
    float u;
    s32 idx;
    Vec4 *p;

    if (t < 0.0f) {
        tt = 0.0f;
    } else if (t > 1.0f) {
        tt = 1.0f;
    } else {
        tt = t;
    }

    switch (n) {
    case 0:
    case 1:
    case 2:
    case 3:
        TkMtCalcSplineAt(out, pts, n, mode, tt);
        return;
    }

    n -= 3;
    step = 1.0f / (float)n;
    idx = (s32)(tt / step);
    u = (tt - (float)idx * step) * (float)n;
    while (u < 0.0f) {
        u += 1.0f;
        idx--;
    }
    while (u > 1.0f) {
        u -= 1.0f;
        idx++;
    }
    if (idx < 0) {
        u = 0.0f;
        idx = 0;
    }
    if (idx >= n) {
        u = 1.0f;
        idx = n - 1;
    }

    p = pts;
    if (mode != 0) {
        float u2 = u * u;
        float uh = u * 0.5f;
        float u3h = u2 * uh;
        w[1] = u3h - u2 + (2.0f / 3.0f);
        w[2] = -u3h + u2 * 0.5f + uh + (1.0f / 6.0f);
        u = 1.0f - u;
        u = (u * u * u) / 6.0f;
        w[0] = u;
        w[3] = u3h / 3.0f;
        p += idx;
        __asm__ volatile("lqc2     $vf5, 0x0(%0)\n"
                         "lqc2     $vf1, 0x0(%1)\n"
                         "lqc2     $vf2, 0x10(%1)\n"
                         "lqc2     $vf3, 0x20(%1)\n"
                         "lqc2     $vf4, 0x30(%1)\n"
                         "vmulax.xyzw ACC, $vf1, $vf5x\n"
                         "vmadday.xyzw ACC, $vf2, $vf5y\n"
                         "vmaddaz.xyzw ACC, $vf3, $vf5z\n"
                         "vmaddw.xyzw $vf6, $vf4, $vf5w\n"
                         "sqc2     $vf6, 0x0(%2)"
                         :
                         : "r"(w), "r"(p), "r"(out)
                         : "memory");
    } else {
        w[0] = u * -0.5f * u + u - 0.5f;
        w[1] = u * 1.5f * u - (u + u);
        w[2] = u * -1.5f * u + u + 0.5f;
        w[3] = u * 0.5f * u;
        p += idx;
        __asm__ volatile("lqc2     $vf5, 0x0(%0)\n"
                         "lqc2     $vf1, 0x0(%1)\n"
                         "lqc2     $vf2, 0x10(%1)\n"
                         "lqc2     $vf3, 0x20(%1)\n"
                         "lqc2     $vf4, 0x30(%1)\n"
                         "vmulax.xyzw ACC, $vf1, $vf5x\n"
                         "vmadday.xyzw ACC, $vf2, $vf5y\n"
                         "vmaddaz.xyzw ACC, $vf3, $vf5z\n"
                         "vmaddw.xyzw $vf6, $vf4, $vf5w\n"
                         "vmul.xyzw $vf7, $vf6, $vf6\n"
                         "vaddy.x  $vf7, $vf7, $vf7y\n"
                         "vaddz.x  $vf7, $vf7, $vf7z\n"
                         "vrsqrt   Q, $vf0w, $vf7x\n"
                         "vwaitq\n"
                         "vmulq.xyz $vf7, $vf6, Q\n"
                         "vaddx.w  $vf7, $vf0, $vf0x\n"
                         "sqc2     $vf7, 0x0(%2)"
                         :
                         : "r"(w), "r"(p), "r"(out)
                         : "memory");
    }
}

void TkMtCalcSpline3(float *out, Vec4 *pts, s32 c, float f) {
    TkMtCalcSpline3At(out, pts, c, 1, f);
}

void TkMtCalcSpline3Tangent(float *out, Vec4 *pts, s32 c, float f) {
    TkMtCalcSpline3At(out, pts, c, 0, f);
}

int Math_SegmentsCross(Vec4 *p0, Vec4 *p1, Vec4 *p2, Vec4 *p3)
{
    float x0 = p0->x;
    float z0 = p0->z;
    float x1 = p1->x;
    float z1 = p1->z;
    float x2 = p2->x;
    float z2 = p2->z;
    float x3 = p3->x;
    float z3 = p3->z;
    float s1 = x0 * z1 + x1 * z2 + x2 * z0 - x0 * z2 - x1 * z0 - x2 * z1;
    float s2 = x0 * z1 + x1 * z3 + x3 * z0 - x0 * z3 - x1 * z0 - x3 * z1;
    float s3;
    float s4;

    if (s1 * s2 <= 0.0f) {
        s3 = x2 * z3 + x3 * z0 + x0 * z2 - x2 * z0 - x3 * z2 - x0 * z3;
        s4 = x2 * z3 + x3 * z1 + x1 * z2 - x2 * z1 - x3 * z2 - x1 * z3;
        if (s3 * s4 <= 0.0f) {
            if (s2 > 0.0f) {
                return 1;
            }
            return -1;
        }
    }
    return 0;
}

float Math_CrossHeightGap(Vec4 *p0, Vec4 *p1, Vec4 *p2, Vec4 *p3)
{
    float x0 = p0->x;
    float z0 = p0->z;
    float x2 = p2->x;
    float z2 = p2->z;
    float dx1 = p1->x;
    float dz1 = p1->z;
    float dx2 = p3->x;
    float dz2 = p3->z;
    float t;
    float s;
    float ret;

    dx1 -= x0;
    dz1 -= z0;
    dx2 -= x2;
    dz2 -= z2;
    t = dx1 * dz2 - dx2 * dz1;
    x2 -= x0;
    z2 -= z0;
    if (t != 0.0f) {
        t = (x2 * dz1 - (ret = dx1 * z2)) / t; /* DEBT(FAKE): ret doubles as the product temporary */
        if (dx1 != 0.0f) {
            s = (dx2 * t + x2) / dx1;
        } else {
            s = (dz2 * t + z2) / dz1;
        }
        ret = (p3->y - p2->y) * t + p2->y; /* DEBT(ORDER): the first height is staged in ret */
        ret = fabsf(ret - ((p1->y - p0->y) * s + p0->y));
    } else {
        ret = -1.0f;
    }
    return ret;
}

void Math_AngleToDegrees(float fparg0) {
    float var_f0;

    var_f0 = Math_WrapAngle(fparg0) * 57.295776f;
    if (var_f0 > 360.0f) {
        do {
            var_f0 -= 360.0f;
        } while (var_f0 > 360.0f);
    }
    if (var_f0 < 0.0f) {
        do {
            var_f0 += 360.0f;
        } while (var_f0 < 0.0f);
    }
}

float TkDegtoRad(float angle)
{
    return Math_WrapAngle(angle * 0.01745329238474369f);
}

/* DEBT(NAME): quaternion-to-matrix shape; the fourth component reads q[2] again in the target */
void Math_QuaternionToMatrix(float m[4][4], float *q)
{
    float w = q[0];
    float x = q[1];
    float y = q[2];
    float z = q[2];
    float ww = w * w;
    float xx = x * x;
    float yy = y * y;
    float zz = z * z;
    float xy = x * y;
    float xw = x * w;
    float zw = z * w;

    m[0][0] = ww + xx - yy - zz;
    m[0][1] = xy * 2.0f - zw * 2.0f;
    m[0][2] = xy * 2.0f + zw * 2.0f;
    m[0][3] = 0.0f;
    m[1][0] = xy * 2.0f + zw * 2.0f;
    m[1][1] = ww - xx + yy - zz;
    m[1][2] = y * z * 2.0f - xw * 2.0f;
    m[1][3] = 0.0f;
    m[2][0] = xy * 2.0f - zw * 2.0f;
    m[2][1] = y * z * 2.0f + xw * 2.0f;
    m[2][2] = ww - xx - yy + zz;
    m[2][3] = 0.0f;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = ww + xx + yy + zz;
}

float acosf(float);
float func_002E89C0(float);

void Math_QuaternionSlerp(float *out, float *q0, float *q1, float t)
{
    float n0[4];
    float n1[4];
    float len0;
    float len1;
    float omega;
    float sin_o;
    float u;
    int i;
    int same = 1;

    for (i = 0; i < 4; i++) {
        if (q0[i] != q1[i]) {
            same = 0;
        }
    }
    u = 0.0f;
    if (t < 0.0f) {
        if (same == 1) {
            return;
        }
    } else {
        if (same == 1) {
            return;
        }
    }

    len0 = sqrtf(q0[0] * q0[0] + q0[1] * q0[1] + q0[2] * q0[2] + q0[3] * q0[3]);
    for (i = 0; i < 4; i++) {
        n0[i] = q0[i] / len0;
    }

    len1 = sqrtf(q1[0] * q1[0] + q1[1] * q1[1] + q1[2] * q1[2] + q1[3] * q1[3]);
    for (i = 0; i < 4; i++) {
        n1[i] = q1[i] / len1;
    }

    omega = acosf(n0[0] * n1[0] + n0[1] * n1[1] + n0[2] * n1[2] + n0[3] * n1[3]);
    sin_o = func_002E89C0(omega);
    if (sin_o == 0.0f) {
        return;
    }

    for (i = 0; i < 4; i++) {
        float a = q0[i] * func_002E89C0(omega * (1.0f - u)) / sin_o;
        out[i] = a + q1[i] * func_002E89C0(omega * u) / sin_o;
    }
}

float Math_SegmentNearestTFromCoords(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2)
{
    float v0[4];
    float v1[4];
    float v2[4];
    float res[4];
    float *pr = res;
    float *p1 = v1;
    float *p2 = v2;

    v0[0] = x0;
    v0[1] = y0;
    v0[2] = z0;
    v1[0] = x1;
    v1[1] = y1;
    v1[2] = z1;
    v2[0] = x2;
    v2[1] = y2;
    v2[2] = z2;
    __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(v0) : "memory");
    __asm__ volatile("lqc2 $vf5, 0(%0)" : : "r"(p1) : "memory");
    __asm__ volatile("lqc2 $vf6, 0(%0)" : : "r"(p2) : "memory");
    __asm__ volatile("vsub.xyz $vf7, $vf6, $vf5");
    __asm__ volatile("vsub.xyz $vf8, $vf5, $vf4");
    __asm__ volatile("vmul.xyz $vf9, $vf7, $vf7");
    __asm__ volatile("vaddy.x $vf9, $vf9, $vf9y");
    __asm__ volatile("vaddz.x $vf9, $vf9, $vf9z");
    __asm__ volatile("sqc2 $vf9, 0(%0)" : : "r"(pr) : "memory");
    if (res[0] >= 0.0f) {
        __asm__ volatile("vdiv     Q, $vf0w, $vf9x\n"
                         "vmul.xyz $vf9, $vf7, $vf8\n"
                         "vaddy.x  $vf9, $vf9, $vf9y\n"
                         "vaddz.x  $vf9, $vf9, $vf9z\n"
                         "vwaitq\n"
                         "vmulq.x  $vf9, $vf9, Q\n"
                         "vsub.x   $vf9, $vf0, $vf9\n"
                         "vminiw.x $vf9, $vf9, $vf0w\n"
                         "vmaxx.x  $vf9, $vf9, $vf0x\n"
                         "sqc2     $vf9, 0(%0)"
                         :
                         : "r"(pr)
                         : "memory");
        return res[0];
    }
    return 0.0f;
}

float Math_SegmentNearestT(float *v0, float *v1, float *v2)
{
    float res[4];

    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "lqc2     $vf6, 0(%2)\n"
                     "vsub.xyz $vf7, $vf6, $vf5\n"
                     "vsub.xyz $vf8, $vf5, $vf4\n"
                     "vmul.xyz $vf9, $vf7, $vf7\n"
                     "vaddy.x  $vf9, $vf9, $vf9y\n"
                     "vaddz.x  $vf9, $vf9, $vf9z\n"
                     "sqc2     $vf9, 0(%3)"
                     :
                     : "r"(v0), "r"(v1), "r"(v2), "r"(res)
                     : "memory");
    if (res[0] >= 0.0f) {
        __asm__ volatile("vdiv     Q, $vf0w, $vf9x\n"
                         "vmul.xyz $vf9, $vf7, $vf8\n"
                         "vaddy.x  $vf9, $vf9, $vf9y\n"
                         "vaddz.x  $vf9, $vf9, $vf9z\n"
                         "vwaitq\n"
                         "vmulq.x  $vf9, $vf9, Q\n"
                         "vsub.x   $vf9, $vf0, $vf9\n"
                         "vminiw.x $vf9, $vf9, $vf0w\n"
                         "vmaxx.x  $vf9, $vf9, $vf0x\n"
                         "sqc2     $vf9, 0(%0)"
                         :
                         : "r"(res)
                         : "memory");
        return res[0];
    }
    return 0.0f;
}

float Math_Det3Points(float x1, float y1, float x2, float y2, float x3, float y3)
{
    return x1 * y2 + x2 * y3 + x3 * y1 - x1 * y3 - x2 * y1 - x3 * y2;
}
