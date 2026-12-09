/* tu_178 0x1ac0b8-0x1acfd8: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q4.h"
#include "ffx/s2.h"
#include "ffx/u2.h"
#include "ffx/v2.h"
#include "vu0.h"

int func_001AC0B8(int id, int which) {
    int r = 0;
    int i;
    Unk314840 *u;
    Unk317120Rec *rec;

    which &= 1;
    u = &D_00314840[id & 0xFF];
    rec = &u->rec[which];
    for (i = 0; i < 3; i++) {
        if (rec->e5B0[i].on != 0) {
            r = -1;
            break;
        }
    }
    return r;
}

int func_001AC128(u32 i) {
    int r = 0;
    int j;
    Rec142F0 *p;
    if (i < 3) {
        p = &ms_screen[i];
        for (j = 0; j < 2; j++) {
            if (p->e16C[j].b != 0) {
                r = -1;
                break;
            }
        }
    }
    return r;
}

static inline void msLoadBasis(const Vec4 *matrix)
{
    VU0_LQC2(4, 0, matrix);
    VU0_LQC2(5, 0x10, matrix);
    VU0_LQC2(6, 0x20, matrix);
    VU0_LQC2(7, 0x30, matrix);
}

#define MS_TRANSFORM_COLUMN(out, in) do { \
    VU0_OP("vmulax.xyzw ACC, $vf4, $vf" #in "x"); \
    VU0_OP("vmadday.xyzw ACC, $vf5, $vf" #in "y"); \
    VU0_OP("vmaddaz.xyzw ACC, $vf6, $vf" #in "z"); \
    VU0_OP("vmaddw.xyzw $vf" #out ", $vf7, $vf" #in "w"); \
} while (0)

static inline void msNormalizeVector(void)
{
    VU0_OP("vmul.xyz $vf5, $vf4, $vf4");
    VU0_OP("vaddy.x $vf5, $vf5, $vf5y");
    VU0_OP("vaddz.x $vf5, $vf5, $vf5z");
    VU0_OP("vrsqrt Q, $vf0w, $vf5x");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf4, $vf4, Q");
}

void func_001AC188(Vec4 *dst, const Vec4 *matrix, const Vec4 *rhs)
{
    msLoadBasis(matrix);
    VU0_LQC2(8, 0, rhs);
    VU0_LQC2(9, 0x10, rhs);
    MS_TRANSFORM_COLUMN(12, 8);
    VU0_LQC2(10, 0x20, rhs);
    MS_TRANSFORM_COLUMN(13, 9);
    VU0_SQC2(12, 0, dst);
    VU0_LQC2(11, 0x30, rhs);
    MS_TRANSFORM_COLUMN(14, 10);
    VU0_SQC2(13, 0x10, dst);
    MS_TRANSFORM_COLUMN(15, 11);
    VU0_SQC2(14, 0x20, dst);
    VU0_SQC2(15, 0x30, dst);
}

void func_001AC200(Vec4 *dst, const Vec4 *matrix, const Vec4 *src)
{
    msLoadBasis(matrix);
    VU0_LQC2(8, 0, src);
    MS_TRANSFORM_COLUMN(12, 8);
    VU0_SQC2(12, 0, dst);
}

void func_001AC230(u8 *dst, u8 *src)
{
    VU0_LQC2(4, 0, src);
    msNormalizeVector();
    VU0_SQC2(4, 0, dst);
}

void func_001AC258(float *dst, float *src, float *origin, float scale)
{
    register u32 scaleBits __asm__("$2"); /* DEBT(REG): scaleBits in $2 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */
    MIPS_MFC1(scaleBits, scale);
    VU0_LQC2(4, 0, src);
    VU0_LQC2(6, 0, origin);
    VU0_OP("vsub.xyz $vf4, $vf4, $vf6");
    VU0_QMTC2_NI(6, scaleBits);
    msNormalizeVector();
    VU0_OP("vmulx.xyz $vf4, $vf4, $vf6x");
    VU0_SQC2(4, 0, dst);
}

void func_001AC290(float *dst, float *a, float *b, float weightA, float weightB)
{
    register u32 firstWeightBits __asm__("$2"); /* DEBT(REG): firstWeightBits in $2 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */
    register u32 secondWeightBits __asm__("$3"); /* DEBT(REG): secondWeightBits in $3 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */
    MIPS_MFC1(firstWeightBits, weightA);
    MIPS_MFC1(secondWeightBits, weightB);
    VU0_LQC2(4, 0, a);
    VU0_LQC2(5, 0, b);
    VU0_QMTC2_NI(6, firstWeightBits);
    VU0_QMTC2_NI(7, secondWeightBits);
    VU0_OP("vaddx.x $vf8, $vf6, $vf7x");
    VU0_OP("vdiv Q, $vf0w, $vf8x");
    VU0_OP("vmulx.xyz $vf4, $vf4, $vf7x");
    VU0_OP("vmulx.xyz $vf5, $vf5, $vf6x");
    VU0_OP("vadd.xyz $vf4, $vf4, $vf5");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf4, $vf4, Q");
    VU0_SQC2(4, 0, dst);
}

float func_001AC2D0(float *v)
{
    float r;
    volatile float t; /* DEBT(FAKE): original reads the stack copy twice */

    VU0_LQC2(4, 0, v);
    VU0_OP("vmul.xyz $vf5, $vf4, $vf4");
    VU0_OP("vaddy.x $vf5, $vf5, $vf5y");
    VU0_OP("vaddz.x $vf5, $vf5, $vf5z");
    VU0_OP("vsqrt Q, $vf5x");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.xyzw $vf5, $vf0, Q");
    VU0_QMFC2_NI(r, 5);
    t = r;
    t;
    return t;
}

float func_001AC310(float *v)
{
    float r;
    volatile float t; /* DEBT(FAKE): original reads the stack copy twice */

    VU0_LQC2(4, 0, v);
    VU0_OP("vmul.xz $vf5, $vf4, $vf4");
    VU0_OP("vaddz.x $vf5, $vf5, $vf5z");
    VU0_OP("vsqrt Q, $vf5x");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.xyzw $vf5, $vf0, Q");
    VU0_QMFC2_NI(r, 5);
    t = r;
    t;
    return t;
}

float func_001AC348(float *a, float *b)
{
    float r;
    volatile float t; /* DEBT(FAKE): original reads the stack copy twice */

    VU0_LQC2(4, 0, a);
    VU0_LQC2(6, 0, b);
    VU0_OP("vsub.xz $vf4, $vf4, $vf6");
    VU0_OP("vmul.xz $vf5, $vf4, $vf4");
    VU0_OP("vaddz.x $vf5, $vf5, $vf5z");
    VU0_OP("vsqrt Q, $vf5x");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.xyzw $vf5, $vf0, Q");
    VU0_QMFC2_NI(r, 5);
    t = r;
    t;
    return t;
}

float func_001AC388(float *a, float *b)
{
    float r;
    volatile float t; /* DEBT(FAKE): original reads the stack copy twice */

    VU0_LQC2(4, 0, a);
    VU0_LQC2(6, 0, b);
    VU0_OP("vsub.xyz $vf4, $vf4, $vf6");
    VU0_OP("vmul.xyz $vf5, $vf4, $vf4");
    VU0_OP("vaddy.x $vf5, $vf5, $vf5y");
    VU0_OP("vaddz.x $vf5, $vf5, $vf5z");
    VU0_OP("vsqrt Q, $vf5x");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.xyzw $vf5, $vf0, Q");
    VU0_QMFC2_NI(r, 5);
    t = r;
    t;
    return t;
}

void func_001AC3D0(float *dst, float *a, float *b)
{
    VU0_LQC2(4, 0, a);
    VU0_LQC2(5, 0, b);
    VU0_OP("vadd.xyz $vf6, $vf4, $vf5");
    VU0_SQC2(6, 0, dst);
}

void func_001AC3E8(float *dst, float *a, float *b)
{
    VU0_LQC2(4, 0, a);
    VU0_LQC2(5, 0, b);
    VU0_OP("vsub.xyz $vf6, $vf4, $vf5");
    VU0_SQC2(6, 0, dst);
}

void func_001AC400(Vec4 *dst, const Vec4 *matrix, const Vec4 *translation)
{
    msLoadBasis(matrix);
    VU0_LQC2(12, 0, translation);
    VU0_OP("vsub.xyzw $vf8, $vf8, $vf8");
    VU0_OP("vaddw.x $vf8, $vf0, $vf0w");
    VU0_OP("vsub.xyzw $vf9, $vf9, $vf9");
    VU0_OP("vaddw.y $vf9, $vf0, $vf0w");
    VU0_OP("vsub.xyzw $vf10, $vf10, $vf10");
    VU0_OP("vaddw.z $vf10, $vf0, $vf0w");
    VU0_OP("vadd.xyzw $vf11, $vf0, $vf12");
    MS_TRANSFORM_COLUMN(11, 11);
    VU0_SQC2(8, 0, dst);
    VU0_SQC2(9, 0x10, dst);
    VU0_SQC2(10, 0x20, dst);
    VU0_SQC2(11, 0x30, dst);
}

float func_002E8648(float);
float func_002E89C0(float);

float func_001AC458(s32 *dst, float *m, float *v)
{
    float out[4];
    register double k __asm__("$17");

    VU0_LQC2(4, 0x0, m);
    VU0_LQC2(5, 0x10, m);
    VU0_LQC2(6, 0x20, m);
    VU0_LQC2(7, 0x30, m);
    VU0_LQC2(8, 0x0, v);
    VU0_OP("vmulax.xyzw ACC, $vf4, $vf8x");
    VU0_OP("vmadday.xyzw ACC, $vf5, $vf8y");
    VU0_OP("vmaddaz.xyzw ACC, $vf6, $vf8z");
    VU0_OP("vmaddw.xyzw $vf12, $vf7, $vf8w");
    VU0_OP("vdiv Q, $vf0w, $vf12w");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf12, $vf12, Q");
    VU0_SQC2(12, 0x0, out);
    k = 16.0;
    __asm__ volatile("" : "+r"(k));
    dst[0] = (s32)(out[0] * k);
    dst[1] = (s32)(out[1] * k);
    dst[3] = (s32)out[3];
    dst[2] = (s32)out[2];
    return 1.0f / out[3];
}

void func_001AC528(float *dst, float *src, float a)
{
    float v0[4];
    float v1[4];
    register float *p1 __asm__("$2");
    float s, ns, c;

    v0[1] = func_002E8648(a);
    s = func_002E89C0(a);
    ns = -s;
    c = v0[1];
    v0[2] = s;
    p1 = v1;
    __asm__ volatile("" : "+r"(p1));
    v1[2] = c;
    v1[1] = ns;
    VU0_LQC2(4, 0x0, src);
    VU0_LQC2(5, 0x10, src);
    VU0_LQC2(6, 0x20, src);
    VU0_LQC2(7, 0x30, src);
    VU0_LQC2(8, 0x0, v0);
    VU0_LQC2(9, 0x0, p1);
    VU0_OP("vmulay.yz ACC, $vf8, $vf4y");
    VU0_OP("vmaddz.yz $vf10, $vf9, $vf4z");
    VU0_OP("vmove.xw $vf10, $vf4");
    VU0_SQC2(10, 0x0, dst);
    VU0_OP("vmulay.yz ACC, $vf8, $vf5y");
    VU0_OP("vmaddz.yz $vf11, $vf9, $vf5z");
    VU0_OP("vmove.xw $vf11, $vf5");
    VU0_SQC2(11, 0x10, dst);
    VU0_OP("vmulay.yz ACC, $vf8, $vf6y");
    VU0_OP("vmaddz.yz $vf12, $vf9, $vf6z");
    VU0_OP("vmove.xw $vf12, $vf6");
    VU0_SQC2(12, 0x20, dst);
    VU0_OP("vmulay.yz ACC, $vf8, $vf7y");
    VU0_OP("vmaddz.yz $vf13, $vf9, $vf7z");
    VU0_OP("vmove.xw $vf13, $vf7");
    VU0_SQC2(13, 0x30, dst);
}

void func_001AC5E0(float *dst, float *src, float a)
{
    float v0[4];
    float v1[4];
    register float *p1 __asm__("$2");
    float s, ns, c;

    v0[0] = func_002E8648(a);
    s = func_002E89C0(a);
    ns = -s;
    c = v0[0];
    v0[2] = s;
    p1 = v1;
    __asm__ volatile("" : "+r"(p1));
    v1[2] = c;
    v1[0] = ns;
    VU0_LQC2(4, 0x0, src);
    VU0_LQC2(5, 0x10, src);
    VU0_LQC2(6, 0x20, src);
    VU0_LQC2(7, 0x30, src);
    VU0_LQC2(8, 0x0, v0);
    VU0_LQC2(9, 0x0, p1);
    VU0_OP("vmulax.xz ACC, $vf8, $vf4x");
    VU0_OP("vmaddz.xz $vf10, $vf9, $vf4z");
    VU0_OP("vmove.yw $vf10, $vf4");
    VU0_SQC2(10, 0x0, dst);
    VU0_OP("vmulax.xz ACC, $vf8, $vf5x");
    VU0_OP("vmaddz.xz $vf11, $vf9, $vf5z");
    VU0_OP("vmove.yw $vf11, $vf5");
    VU0_SQC2(11, 0x10, dst);
    VU0_OP("vmulax.xz ACC, $vf8, $vf6x");
    VU0_OP("vmaddz.xz $vf12, $vf9, $vf6z");
    VU0_OP("vmove.yw $vf12, $vf6");
    VU0_SQC2(12, 0x20, dst);
    VU0_OP("vmulax.xz ACC, $vf8, $vf7x");
    VU0_OP("vmaddz.xz $vf13, $vf9, $vf7z");
    VU0_OP("vmove.yw $vf13, $vf7");
    VU0_SQC2(13, 0x30, dst);
}

void func_001AC698(float *dst, float *src, float a)
{
    float v0[4];
    float v1[4];
    register float *p1 __asm__("$2");
    float s, ns, c;

    v0[0] = func_002E8648(a);
    s = func_002E89C0(a);
    ns = -s;
    c = v0[0];
    v0[1] = s;
    p1 = v1;
    __asm__ volatile("" : "+r"(p1));
    v1[1] = c;
    v1[0] = ns;
    VU0_LQC2(4, 0x0, src);
    VU0_LQC2(5, 0x10, src);
    VU0_LQC2(6, 0x20, src);
    VU0_LQC2(7, 0x30, src);
    VU0_LQC2(8, 0x0, v0);
    VU0_LQC2(9, 0x0, p1);
    VU0_OP("vmulax.xy ACC, $vf8, $vf4x");
    VU0_OP("vmaddy.xy $vf10, $vf9, $vf4y");
    VU0_OP("vmove.zw $vf10, $vf4");
    VU0_SQC2(10, 0x0, dst);
    VU0_OP("vmulax.xy ACC, $vf8, $vf5x");
    VU0_OP("vmaddy.xy $vf11, $vf9, $vf5y");
    VU0_OP("vmove.zw $vf11, $vf5");
    VU0_SQC2(11, 0x10, dst);
    VU0_OP("vmulax.xy ACC, $vf8, $vf6x");
    VU0_OP("vmaddy.xy $vf12, $vf9, $vf6y");
    VU0_OP("vmove.zw $vf12, $vf6");
    VU0_SQC2(12, 0x20, dst);
    VU0_OP("vmulax.xy ACC, $vf8, $vf7x");
    VU0_OP("vmaddy.xy $vf13, $vf9, $vf7y");
    VU0_OP("vmove.zw $vf13, $vf7");
    VU0_SQC2(13, 0x30, dst);
}

void func_001AC750(float *dst, float *org, float a, float b, float r)
{
    float v0[4];
    float v1[4];
    register float *p1 __asm__("$2");
    int ri;

    v0[0] = func_002E8648(b);
    v0[1] = func_002E89C0(b);
    v1[0] = func_002E8648(a);
    v1[2] = func_002E89C0(a);
    p1 = v1;
    __asm__ volatile("" : "+r"(p1));
    MIPS_MFC1(ri, r);
    VU0_LQC2(4, 0, v0);
    VU0_OP("vsub.zw $vf4, $vf4, $vf4");
    VU0_LQC2(5, 0, p1);
    VU0_OP("vmulx.xz $vf6, $vf5, $vf4x");
    VU0_OP("vmove.yw $vf6, $vf4");
    VU0_QMTC2_NI(8, ri);
    VU0_OP("vmulx.xyzw $vf7, $vf6, $vf8x");
    if (org != 0) {
        VU0_LQC2(8, 0, org);
        VU0_OP("vadd.xyz $vf7, $vf7, $vf8");
    }
    VU0_SQC2(7, 0, dst);
}

extern char D_0056DF80[];
extern float _ms_atanf(float x) __asm__("func_002E8370");
extern int _ms_printf(const char *, ...) __asm__("func_002EF240");

void MsVectorRect2Polar(void *src, void *org, int yaw_i, int pitch_i, int dist_i)
{
    float v[4];
    float len[4];
    float *yaw = (float *)yaw_i;
    float *pitch = (float *)pitch_i;
    float *dist = (float *)dist_i;
    register float *plen __asm__("$2") = len;

    __asm__("" : "+r"(plen));
    VU0_LQC2(6, 0, src);
    if (org != 0) {
        VU0_LQC2(5, 0, org);
        VU0_OP("vsub.xyzw $vf6, $vf6, $vf5");
    }
    VU0_SQC2(6, 0, v);
    VU0_OP("vmul.xyz $vf7, $vf6, $vf6");
    VU0_OP("vmove.xz $vf8, $vf7");
    VU0_OP("vaddy.x $vf7, $vf7, $vf7y");
    VU0_OP("vaddz.x $vf7, $vf7, $vf7z");
    VU0_OP("vsqrt Q, $vf7x");
    VU0_OP("vaddz.x $vf8, $vf8, $vf8z");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.x $vf9, $vf0, Q");
    VU0_OP("vsqrt Q, $vf8x");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.y $vf9, $vf0, Q");
    VU0_SQC2(9, 0, plen);

    if (yaw != 0) {
        register float ratio __asm__("$f20") = v[2] / v[0];
        register float ratio2 __asm__("$f21");
        register u32 bits __asm__("$3");
        register u32 mask __asm__("$2") = 0x7F800000;
        register u32 exp __asm__("$20");
        __asm__("" : "+r"(mask));
        MIPS_MFC1(bits, ratio);
        __asm__("" : "+r"(bits));
        exp = bits;
        __asm__("" : "+r"(exp));
        exp &= mask;
        __asm__("" : "+f"(ratio) : "r"(exp));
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
            __asm__("" : "+f"(ratio2));
            _ms_printf(D_0056DF80, (double)*yaw, (double)v[2], (double)v[0], (double)ratio2, exp);
        }
    }

    if (pitch != 0) {
        register float ratio __asm__("$f20") = v[1] / len[1];
        register u32 bits __asm__("$3");
        register u32 mask __asm__("$2") = 0x7F800000;
        register u32 exp __asm__("$20");
        __asm__("" : "+r"(mask));
        MIPS_MFC1(bits, ratio);
        __asm__("" : "+r"(bits));
        exp = bits;
        __asm__("" : "+r"(exp));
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

void func_001ACAE8(float *a, float *b, float *c)
{
    VU0_LQC2(1, 0, a);
    VU0_OP("vmove.xyzw $vf0, $vf2");
    VU0_LQC2(3, 0, c);
    if (b != 0) {
        VU0_LQC2(2, 0, b);
        VU0_OP("vsub.xyzw $vf1, $vf1, $vf2");
    }
    VU0_OP("vmul.xyzw $vf1, $vf1, $vf3");
    VU0_OP("vadd.xyzw $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, a);
}

void func_001ACB10(float *v, float scale)
{
    register u32 scaleBits __asm__("$2"); /* DEBT(REG): scaleBits in $2 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */
    MIPS_MFC1(scaleBits, scale);
    VU0_LQC2(1, 0, v);
    VU0_QMTC2_NI(2, scaleBits);
    VU0_OP("vmulx.xyzw $vf1, $vf1, $vf2x");
    VU0_SQC2(1, 0, v);
}

void func_001ACB28(float *v, float scale)
{
    register u32 scaleBits __asm__("$2"); /* DEBT(REG): scaleBits in $2 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */
    MIPS_MFC1(scaleBits, scale);
    VU0_LQC2(1, 0, v);
    VU0_QMTC2_NI(2, scaleBits);
    VU0_OP("vdiv Q, $vf0w, $vf2x");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyzw $vf1, $vf1, Q");
    VU0_SQC2(1, 0, v);
}

void func_001ACB48(float *dst, float *eye, float *at, float *up, float roll)
{
    register float *p_dst __asm__("$19") = dst;
    register float *p_eye __asm__("$18") = eye;
    register float *p_at __asm__("$17") = at;
    register float *p_up __asm__("$16") = up;
    float v0[4];
    float v1[4];
    register float *p1 __asm__("$2");
    float s, ns, c;

    v0[0] = func_002E8648(roll);
    s = func_002E89C0(roll);
    ns = -s;
    c = v0[0];
    v0[1] = s;
    p1 = v1;
    __asm__ volatile("" : "+r"(p1));
    v1[1] = c;
    v1[0] = ns;
    VU0_LQC2(4, 0x0, p_eye);
    VU0_LQC2(5, 0x0, p_at);
    VU0_LQC2(8, 0x0, p_up);
    VU0_OP("vsub.xyz $vf6, $vf5, $vf4");
    VU0_OP("vmul.xyz $vf7, $vf6, $vf6");
    VU0_OP("vaddy.x $vf7, $vf7, $vf7y");
    VU0_OP("vaddz.x $vf7, $vf7, $vf7z");
    VU0_OP("vrsqrt Q, $vf0w, $vf7x");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf6, $vf6, Q");
    VU0_OP("vopmula.xyz ACC, $vf6, $vf8");
    VU0_OP("vopmsub.xyz $vf9, $vf8, $vf6");
    VU0_OP("vmul.xyz $vf7, $vf9, $vf9");
    VU0_OP("vaddy.x $vf7, $vf7, $vf7y");
    VU0_OP("vaddz.x $vf7, $vf7, $vf7z");
    VU0_OP("vrsqrt Q, $vf0w, $vf7x");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf9, $vf9, Q");
    VU0_OP("vopmula.xyz ACC, $vf6, $vf9");
    VU0_OP("vopmsub.xyz $vf10, $vf9, $vf6");
    VU0_OP("vmul.xyz $vf7, $vf10, $vf10");
    VU0_OP("vaddy.x $vf7, $vf7, $vf7y");
    VU0_OP("vaddz.x $vf7, $vf7, $vf7z");
    VU0_OP("vrsqrt Q, $vf0w, $vf7x");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf10, $vf10, Q");
    VU0_OP("vsub.w $vf6, $vf6, $vf6");
    VU0_OP("vsub.w $vf9, $vf9, $vf9");
    VU0_OP("vsub.w $vf10, $vf10, $vf10");
    VU0_OP("vmove.xyzw $vf7, $vf9");
    VU0_OP("vmove.xyzw $vf8, $vf10");
    VU0_OP("vaddx.y $vf9, $vf0, $vf10x");
    VU0_OP("vaddx.z $vf9, $vf0, $vf6x");
    VU0_OP("vaddy.x $vf10, $vf0, $vf7y");
    VU0_OP("vaddy.z $vf10, $vf0, $vf6y");
    VU0_OP("vaddz.x $vf6, $vf0, $vf7z");
    VU0_OP("vaddz.y $vf6, $vf0, $vf8z");
    VU0_OP("vmulax.xyzw ACC, $vf9, $vf4x");
    VU0_OP("vmadday.xyzw ACC, $vf10, $vf4y");
    VU0_OP("vmaddz.xyzw $vf11, $vf6, $vf4z");
    VU0_OP("vsub.xyz $vf12, $vf0, $vf11");
    VU0_OP("vmove.w $vf12, $vf0");
    VU0_LQC2(4, 0x0, v0);
    VU0_LQC2(5, 0x0, p1);
    VU0_OP("vmulax.xy ACC, $vf4, $vf9x");
    VU0_OP("vmaddy.xy $vf8, $vf5, $vf9y");
    VU0_OP("vmove.zw $vf8, $vf9");
    VU0_SQC2(8, 0x0, p_dst);
    VU0_OP("vmulax.xy ACC, $vf4, $vf10x");
    VU0_OP("vmaddy.xy $vf9, $vf5, $vf10y");
    VU0_OP("vmove.zw $vf9, $vf10");
    VU0_SQC2(9, 0x10, p_dst);
    VU0_OP("vmulax.xy ACC, $vf4, $vf6x");
    VU0_OP("vmaddy.xy $vf10, $vf5, $vf6y");
    VU0_OP("vmove.zw $vf10, $vf6");
    VU0_SQC2(10, 0x20, p_dst);
    VU0_OP("vmulax.xy ACC, $vf4, $vf12x");
    VU0_OP("vmaddy.xy $vf11, $vf5, $vf12y");
    VU0_OP("vmove.zw $vf11, $vf12");
    VU0_SQC2(11, 0x30, p_dst);
}

void func_001ACCB0(Vec4 *dst, const Vec4 *screen)
{
    register const Vec4 *base __asm__("$5") = screen; /* DEBT(REG): base in $5 holds the screen parameter block from which the vector addresses are derived. */
    register const Vec4 *offset __asm__("$8"); /* DEBT(REG): offset in $8 holds the corresponding screen vector address for its VU load. */
    register const Vec4 *scale __asm__("$7"); /* DEBT(REG): scale in $7 holds the corresponding screen vector address for its VU load. */
    register const Vec4 *origin __asm__("$6"); /* DEBT(REG): origin in $6 holds the corresponding screen vector address for its VU load. */
    register const Vec4 *center __asm__("$3"); /* DEBT(REG): center in $3 holds the corresponding screen vector address for its VU load. */
    register const Vec4 *viewport __asm__("$2"); /* DEBT(REG): viewport in $2 holds the corresponding screen vector address for its VU load. */
    register const Vec4 *aspect __asm__("$5"); /* DEBT(REG): aspect in $5 holds the corresponding screen vector address for its VU load. */

    offset = base + 7;
    __asm__ volatile("" : "+r"(offset), "+r"(base)); /* DEBT(ORDER): Keep offset, base live here before the update of scale. */
    scale = base + 1;
    __asm__ volatile("" : "+r"(scale), "+r"(base)); /* DEBT(ORDER): Keep scale, base live here before the update of origin. */
    origin = base + 2;
    __asm__ volatile("" : "+r"(origin), "+r"(base)); /* DEBT(ORDER): Keep origin, base live here before the update of center. */
    center = base + 3;
    __asm__ volatile("" : "+r"(center), "+r"(base)); /* DEBT(ORDER): Keep center, base live here before the update of viewport. */
    viewport = base + 5;
    __asm__ volatile("" : "+r"(viewport), "+r"(base)); /* DEBT(ORDER): Keep viewport, base live here before the update of aspect. */
    aspect = base + 4;
    __asm__ volatile("" : "+r"(aspect)); /* DEBT(ORDER): Keep aspect live here before VU0_LQC2. */
    VU0_LQC2(4, 0, scale);
    VU0_LQC2(5, 0, origin);
    VU0_LQC2(6, 0, center);
    VU0_LQC2(7, 0, viewport);
    VU0_LQC2(8, 0, aspect);
    VU0_LQC2(9, 0, offset);
    VU0_OP("vadd.xy $vf5, $vf5, $vf6");
    VU0_OP("vadd.xy $vf5, $vf5, $vf9");
    VU0_OP("vsub.xy $vf5, $vf5, $vf7");
    VU0_OP("vmulw.xy $vf4, $vf4, $vf4w");
    VU0_OP("vmulz.x $vf4, $vf4, $vf8z");
    VU0_OP("vmulw.y $vf4, $vf4, $vf8w");
    VU0_OP("vdiv Q, $vf4x, $vf7z");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.x $vf4, $vf0, Q");
    VU0_OP("vdiv Q, $vf4y, $vf7w");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.y $vf4, $vf0, Q");
    VU0_OP("vmove.xyz $vf1, $vf0");
    VU0_OP("vsub.w $vf1, $vf1, $vf1");
    VU0_OP("vmove.yzw $vf2, $vf1");
    VU0_OP("vmove.x $vf2, $vf4");
    VU0_SQC2(2, 0, dst);
    VU0_OP("vmove.xzw $vf3, $vf1");
    VU0_OP("vmove.y $vf3, $vf4");
    VU0_SQC2(3, 0x10, dst);
    VU0_OP("vmove.w $vf5, $vf0");
    VU0_SQC2(5, 0x20, dst);
    VU0_OP("vmove.xyw $vf4, $vf1");
    VU0_SQC2(4, 0x30, dst);
}

int func_001ACD48(float x, float z, float x2, float z2)
{
    struct { float a[4], b[4], c[4]; } v;

    v.a[0] = x;
    v.a[2] = z;
    v.b[0] = x2;
    v.b[2] = z2;
    v.a[1] = 0;
    v.b[1] = 0;
    VU0_LQC2_INPUTS(4, v.a, v.c, v.b);
    VU0_LQC2(5, 0, v.b);
    VU0_OP("vopmula.xyz ACC, $vf4, $vf5");
    VU0_OP("vopmsub.xyz $vf6, $vf5, $vf4");
    VU0_SQC2(6, 0, v.c);
    if (v.c[1] < 0.0) {
        return -1;
    }
    return 0;
}


int func_001ACDB8(void) {
    u8 b[8];
    func_002E2128(b);
    return (b[0] ^ b[1] ^ b[2] ^ b[3] ^ b[4] ^ b[5] ^ b[6] ^ b[7]) + 1;
}

void func_001ACE18(s32 arg0)
{
    s32 *output;
    s32 seed;
    s32 remaining;

    remaining = 0x43;
    seed = func_001ACDB8();
    seed *= arg0 + 1;
    /* DEBT(ORDER): independent seed updates retain original scheduling. */
    D_00317130 = (seed * 0x420C56D7) + 0x2E0A;
    D_00317134 = (seed * 0x599E67E6) + 0x301D;
    func_001ACEA0();
    output = D_0065FE30;
    do
    {
        remaining -= 1;
        *output = func_001ACEA0();
        output += 1;
    } while (remaining >= 0);
}

/* random number generator: LCG with multiplier 0x5D588B65 on the seed D_00317130 */
int func_001ACEA0(void) {
    s32 seed = D_00317130 * 0x5D588B65 + 0x3C35;
    D_00317130 = (seed >> 16) + (seed << 16);
    return D_00317130 & 0x7FFFFFFF;
}

float func_001ACED8(void) {
    union { u32 u; float f; } v;

    v.u = (func_001ACEA0() & 0x7FFFFF) | 0x3F800000;
    return v.f;
}

int func_001ACF10(void) {
    int v;

    /* DEBT(TYPE): func_002D4138 returns s64; this caller was compiled against an int prototype */
    v = D_00317134 * 0x6C078965 + ((int (*)(void))func_002D4138)() + 0x4F07;
    D_00317134 = (v >> 16) + (v << 16);
    return D_00317134 & 0x7FFFFFFF;
}

int brnd(int i) {
    int v;
    D_0065FE30[i] = D_0065FE30[i] * D_00317138[i];
    D_0065FE30[i] ^= D_00317248[i];
    v = D_0065FE30[i];
    D_0065FE30[i] = (v >> 16) + (v << 16);
    return D_0065FE30[i] & 0x7FFFFFFF;
}

u8 *func_001ACFC8(void) {
    return D_0056DFB0;
}
