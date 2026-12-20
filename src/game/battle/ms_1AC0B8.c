/* tu_178 0x1ac0b8-0x1acfd8: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/battle_party_stats.h"
#include "ffx/yi_snd_req.h"
#include "vu0.h"

int func_001AC0B8(int id, int which) {
    int r = 0;
    int i;
    MsCameraState *u;
    MsCameraTrack *rec;

    which &= 1;
    u = &D_00314840[id & 0xFF];
    rec = &u->rec[which];
    for (i = 0; i < 3; i++) {
        if (rec->e5B0[i].mode != 0) {
            r = -1;
            break;
        }
    }
    return r;
}

int func_001AC128(u32 i) {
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

static inline void msLoadBasis(const Vec4 *matrix)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0x10(%0)\n"
                     "lqc2     $vf6, 0x20(%0)\n"
                     "lqc2     $vf7, 0x30(%0)"
                     :
                     : "r"(matrix)
                     : "memory");
}

#define MS_TRANSFORM_COLUMN(out, in) do { \
    VU0_OP("vmulax.xyzw ACC, $vf4, $vf" #in "x"); \
    VU0_OP("vmadday.xyzw ACC, $vf5, $vf" #in "y"); \
    VU0_OP("vmaddaz.xyzw ACC, $vf6, $vf" #in "z"); \
    VU0_OP("vmaddw.xyzw $vf" #out ", $vf7, $vf" #in "w"); \
} while (0)

static inline void msNormalizeVector(void)
{
    __asm__ volatile("vmul.xyz $vf5, $vf4, $vf4\n"
                     "vaddy.x  $vf5, $vf5, $vf5y\n"
                     "vaddz.x  $vf5, $vf5, $vf5z\n"
                     "vrsqrt   Q, $vf0w, $vf5x\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf4, $vf4, Q");
}

void func_001AC188(Vec4 *dst, const Vec4 *matrix, const Vec4 *rhs)
{
    msLoadBasis(matrix);
    __asm__ volatile("lqc2     $vf8, 0(%0)\n"
                     "lqc2     $vf9, 0x10(%0)"
                     :
                     : "r"(rhs)
                     : "memory");
    MS_TRANSFORM_COLUMN(12, 8);
    __asm__ volatile("lqc2 $vf10, 0x20(%0)" : : "r"(rhs) : "memory");
    MS_TRANSFORM_COLUMN(13, 9);
    __asm__ volatile("sqc2     $vf12, 0(%0)\n"
                     "lqc2     $vf11, 0x30(%1)"
                     :
                     : "r"(dst), "r"(rhs)
                     : "memory");
    MS_TRANSFORM_COLUMN(14, 10);
    __asm__ volatile("sqc2 $vf13, 0x10(%0)" : : "r"(dst) : "memory");
    MS_TRANSFORM_COLUMN(15, 11);
    __asm__ volatile("sqc2     $vf14, 0x20(%0)\n"
                     "sqc2     $vf15, 0x30(%0)"
                     :
                     : "r"(dst)
                     : "memory");
}

void func_001AC200(Vec4 *dst, const Vec4 *matrix, const Vec4 *src)
{
    msLoadBasis(matrix);
    __asm__ volatile("lqc2 $vf8, 0(%0)" : : "r"(src) : "memory");
    MS_TRANSFORM_COLUMN(12, 8);
    __asm__ volatile("sqc2 $vf12, 0(%0)" : : "r"(dst) : "memory");
}

void func_001AC230(float *dst, const float *src)
{
    __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(src) : "memory");
    msNormalizeVector();
    __asm__ volatile("sqc2 $vf4, 0(%0)" : : "r"(dst) : "memory");
}

void func_001AC258(float *dst, float *src, float *origin, float scale)
{
    u32 scaleBits;
    __asm__ volatile("mfc1     %0, %1\n"
                     "lqc2     $vf4, 0(%2)\n"
                     "lqc2     $vf6, 0(%3)\n"
                     "vsub.xyz $vf4, $vf4, $vf6\n"
                     "qmtc2.ni %0, $vf6"
                     : "=&r"(scaleBits)
                     : "f"(scale), "r"(src), "r"(origin)
                     : "memory");
    msNormalizeVector();
    __asm__ volatile("vmulx.xyz $vf4, $vf4, $vf6x\n"
                     "sqc2     $vf4, 0(%0)"
                     :
                     : "r"(dst)
                     : "memory");
}

void func_001AC290(float *dst, float *a, float *b, float weightA, float weightB)
{
    u32 firstWeightBits;
    u32 secondWeightBits;
    MIPS_MFC1(firstWeightBits, weightA);
    MIPS_MFC1(secondWeightBits, weightB);
    __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(a) : "memory");
    __asm__ volatile("lqc2 $vf5, 0(%0)" : : "r"(b) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf6" : : "r"(firstWeightBits));
    __asm__ volatile("qmtc2.ni %0, $vf7" : : "r"(secondWeightBits));
    __asm__ volatile("vaddx.x $vf8, $vf6, $vf7x");
    __asm__ volatile("vdiv Q, $vf0w, $vf8x");
    __asm__ volatile("vmulx.xyz $vf4, $vf4, $vf7x");
    __asm__ volatile("vmulx.xyz $vf5, $vf5, $vf6x");
    __asm__ volatile("vadd.xyz $vf4, $vf4, $vf5");
    __asm__ volatile("vwaitq");
    __asm__ volatile("vmulq.xyz $vf4, $vf4, Q");
    __asm__ volatile("sqc2 $vf4, 0(%0)" : : "r"(dst) : "memory");
}

/* vf4 holds the displacement. Planar distances omit the Y component. */
static __inline__ float vectorLength(int includeY)
{
    float result;
    volatile float saved; /* DEBT(FAKE): Both reads of the stacked VU result occur in the original. */

    if (includeY) {
        VU0_OP("vmul.xyz $vf5, $vf4, $vf4");
        VU0_OP("vaddy.x $vf5, $vf5, $vf5y");
    } else {
        VU0_OP("vmul.xz $vf5, $vf4, $vf4");
    }
    VU0_OP("vaddz.x $vf5, $vf5, $vf5z");
    VU0_OP("vsqrt Q, $vf5x");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.xyzw $vf5, $vf0, Q");
    VU0_QMFC2_NI(result, 5);
    saved = result;
    saved;
    return saved;
}

float func_001AC2D0(float *v)
{
    VU0_LQC2(4, 0, v);
    return vectorLength(1);
}

float func_001AC310(float *v)
{
    VU0_LQC2(4, 0, v);
    return vectorLength(0);
}

float func_001AC348(float *a, float *b)
{
    VU0_LQC2(4, 0, a);
    VU0_LQC2(6, 0, b);
    VU0_OP("vsub.xz $vf4, $vf4, $vf6");
    return vectorLength(0);
}

float func_001AC388(float *a, float *b)
{
    VU0_LQC2(4, 0, a);
    VU0_LQC2(6, 0, b);
    VU0_OP("vsub.xyz $vf4, $vf4, $vf6");
    return vectorLength(1);
}

void func_001AC3D0(float *dst, float *a, float *b)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "vadd.xyz $vf6, $vf4, $vf5\n"
                     "sqc2     $vf6, 0(%2)"
                     :
                     : "r"(a), "r"(b), "r"(dst)
                     : "memory");
}

void func_001AC3E8(float *dst, float *a, float *b)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "vsub.xyz $vf6, $vf4, $vf5\n"
                     "sqc2     $vf6, 0(%2)"
                     :
                     : "r"(a), "r"(b), "r"(dst)
                     : "memory");
}

void func_001AC400(Vec4 *dst, const Vec4 *matrix, const Vec4 *translation)
{
    msLoadBasis(matrix);
    __asm__ volatile("lqc2     $vf12, 0(%0)\n"
                     "vsub.xyzw $vf8, $vf8, $vf8\n"
                     "vaddw.x  $vf8, $vf0, $vf0w\n"
                     "vsub.xyzw $vf9, $vf9, $vf9\n"
                     "vaddw.y  $vf9, $vf0, $vf0w\n"
                     "vsub.xyzw $vf10, $vf10, $vf10\n"
                     "vaddw.z  $vf10, $vf0, $vf0w\n"
                     "vadd.xyzw $vf11, $vf0, $vf12"
                     :
                     : "r"(translation)
                     : "memory");
    MS_TRANSFORM_COLUMN(11, 11);
    __asm__ volatile("sqc2     $vf8, 0(%0)\n"
                     "sqc2     $vf9, 0x10(%0)\n"
                     "sqc2     $vf10, 0x20(%0)\n"
                     "sqc2     $vf11, 0x30(%0)"
                     :
                     : "r"(dst)
                     : "memory");
}

float func_002E8648(float);
float func_002E89C0(float);

float func_001AC458(s32 *dst, float *m, float *v, int unusedMode)
{
    float out[4];

    __asm__ volatile("lqc2     $vf4, 0x0(%0)\n"
                     "lqc2     $vf5, 0x10(%0)\n"
                     "lqc2     $vf6, 0x20(%0)\n"
                     "lqc2     $vf7, 0x30(%0)\n"
                     "lqc2     $vf8, 0x0(%1)\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
                     "vdiv     Q, $vf0w, $vf12w\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf12, $vf12, Q\n"
                     "sqc2     $vf12, 0x0(%2)"
                     :
                     : "r"(m), "r"(v), "r"(out)
                     : "memory");
    dst[0] = (s32)(out[0] * 16.0);
    dst[1] = (s32)(out[1] * 16.0);
    dst[3] = (s32)out[3];
    dst[2] = (s32)out[2];
    return 1.0f / out[3];
}

void func_001AC528(float *dst, float *src, float a)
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
    __asm__ volatile("lqc2     $vf4, 0x0(%0)\n"
                     "lqc2     $vf5, 0x10(%0)\n"
                     "lqc2     $vf6, 0x20(%0)\n"
                     "lqc2     $vf7, 0x30(%0)\n"
                     "lqc2     $vf8, 0x0(%1)\n"
                     "lqc2     $vf9, 0x0(%2)\n"
                     "vmulay.yz ACC, $vf8, $vf4y\n"
                     "vmaddz.yz $vf10, $vf9, $vf4z\n"
                     "vmove.xw $vf10, $vf4\n"
                     "sqc2     $vf10, 0x0(%3)\n"
                     "vmulay.yz ACC, $vf8, $vf5y\n"
                     "vmaddz.yz $vf11, $vf9, $vf5z\n"
                     "vmove.xw $vf11, $vf5\n"
                     "sqc2     $vf11, 0x10(%3)\n"
                     "vmulay.yz ACC, $vf8, $vf6y\n"
                     "vmaddz.yz $vf12, $vf9, $vf6z\n"
                     "vmove.xw $vf12, $vf6\n"
                     "sqc2     $vf12, 0x20(%3)\n"
                     "vmulay.yz ACC, $vf8, $vf7y\n"
                     "vmaddz.yz $vf13, $vf9, $vf7z\n"
                     "vmove.xw $vf13, $vf7\n"
                     "sqc2     $vf13, 0x30(%3)"
                     :
                     : "r"(src), "r"(v0), "r"(p1), "r"(dst)
                     : "memory");
}

void func_001AC5E0(float *dst, float *src, float a)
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
    __asm__ volatile("lqc2     $vf4, 0x0(%0)\n"
                     "lqc2     $vf5, 0x10(%0)\n"
                     "lqc2     $vf6, 0x20(%0)\n"
                     "lqc2     $vf7, 0x30(%0)\n"
                     "lqc2     $vf8, 0x0(%1)\n"
                     "lqc2     $vf9, 0x0(%2)\n"
                     "vmulax.xz ACC, $vf8, $vf4x\n"
                     "vmaddz.xz $vf10, $vf9, $vf4z\n"
                     "vmove.yw $vf10, $vf4\n"
                     "sqc2     $vf10, 0x0(%3)\n"
                     "vmulax.xz ACC, $vf8, $vf5x\n"
                     "vmaddz.xz $vf11, $vf9, $vf5z\n"
                     "vmove.yw $vf11, $vf5\n"
                     "sqc2     $vf11, 0x10(%3)\n"
                     "vmulax.xz ACC, $vf8, $vf6x\n"
                     "vmaddz.xz $vf12, $vf9, $vf6z\n"
                     "vmove.yw $vf12, $vf6\n"
                     "sqc2     $vf12, 0x20(%3)\n"
                     "vmulax.xz ACC, $vf8, $vf7x\n"
                     "vmaddz.xz $vf13, $vf9, $vf7z\n"
                     "vmove.yw $vf13, $vf7\n"
                     "sqc2     $vf13, 0x30(%3)"
                     :
                     : "r"(src), "r"(v0), "r"(p1), "r"(dst)
                     : "memory");
}

void func_001AC698(float *dst, float *src, float a)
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
    __asm__ volatile("lqc2     $vf4, 0x0(%0)\n"
                     "lqc2     $vf5, 0x10(%0)\n"
                     "lqc2     $vf6, 0x20(%0)\n"
                     "lqc2     $vf7, 0x30(%0)\n"
                     "lqc2     $vf8, 0x0(%1)\n"
                     "lqc2     $vf9, 0x0(%2)\n"
                     "vmulax.xy ACC, $vf8, $vf4x\n"
                     "vmaddy.xy $vf10, $vf9, $vf4y\n"
                     "vmove.zw $vf10, $vf4\n"
                     "sqc2     $vf10, 0x0(%3)\n"
                     "vmulax.xy ACC, $vf8, $vf5x\n"
                     "vmaddy.xy $vf11, $vf9, $vf5y\n"
                     "vmove.zw $vf11, $vf5\n"
                     "sqc2     $vf11, 0x10(%3)\n"
                     "vmulax.xy ACC, $vf8, $vf6x\n"
                     "vmaddy.xy $vf12, $vf9, $vf6y\n"
                     "vmove.zw $vf12, $vf6\n"
                     "sqc2     $vf12, 0x20(%3)\n"
                     "vmulax.xy ACC, $vf8, $vf7x\n"
                     "vmaddy.xy $vf13, $vf9, $vf7y\n"
                     "vmove.zw $vf13, $vf7\n"
                     "sqc2     $vf13, 0x30(%3)"
                     :
                     : "r"(src), "r"(v0), "r"(p1), "r"(dst)
                     : "memory");
}

void func_001AC750(float *dst, const float *org, float a, float b, float r)
{
    float v0[4];
    float v1[4];
    float *p1;
    int ri;

    v0[0] = func_002E8648(b);
    v0[1] = func_002E89C0(b);
    v1[0] = func_002E8648(a);
    v1[2] = func_002E89C0(a);
    p1 = v1;
    __asm__ volatile("mfc1     %0, %1\n"
                     "lqc2     $vf4, 0(%2)\n"
                     "vsub.zw  $vf4, $vf4, $vf4\n"
                     "lqc2     $vf5, 0(%3)\n"
                     "vmulx.xz $vf6, $vf5, $vf4x\n"
                     "vmove.yw $vf6, $vf4\n"
                     "qmtc2.ni %0, $vf8\n"
                     "vmulx.xyzw $vf7, $vf6, $vf8x"
                     : "=&r"(ri)
                     : "f"(r), "r"(v0), "r"(p1)
                     : "memory");
    if (org != 0) {
        __asm__ volatile("lqc2     $vf8, 0(%0)\n"
                         "vadd.xyz $vf7, $vf7, $vf8"
                         :
                         : "r"(org)
                         : "memory");
    }
    __asm__ volatile("sqc2 $vf7, 0(%0)" : : "r"(dst) : "memory");
}

extern char D_0056DF80[];
extern float _ms_atanf(float x) __asm__("func_002E8370");
extern int _ms_printf(const char *, ...) __asm__("func_002EF240");

void MsVectorRect2Polar(const void *src, const void *org, float *yaw, float *pitch, float *dist)
{
    register u32 bits __asm__("$3");
    float v[4];
    float len[4];
    float *plen = len;
    u32 exp;

    __asm__ volatile("lqc2 $vf6, 0(%0)" : : "r"(src) : "memory");
    if (org != 0) {
        __asm__ volatile("lqc2     $vf5, 0(%0)\n"
                         "vsub.xyzw $vf6, $vf6, $vf5"
                         :
                         : "r"(org)
                         : "memory");
    }
    __asm__ volatile("sqc2     $vf6, 0(%0)\n"
                     "vmul.xyz $vf7, $vf6, $vf6\n"
                     "vmove.xz $vf8, $vf7\n"
                     "vaddy.x  $vf7, $vf7, $vf7y\n"
                     "vaddz.x  $vf7, $vf7, $vf7z\n"
                     "vsqrt    Q, $vf7x\n"
                     "vaddz.x  $vf8, $vf8, $vf8z\n"
                     "vwaitq\n"
                     "vaddq.x  $vf9, $vf0, Q\n"
                     "vsqrt    Q, $vf8x\n"
                     "vwaitq\n"
                     "vaddq.y  $vf9, $vf0, Q\n"
                     "sqc2     $vf9, 0(%1)"
                     :
                     : "r"(v), "r"(plen)
                     : "memory");

    if (yaw != 0) {
        register float ratio __asm__("$f20") = v[2] / v[0];
        float ratio2;
        u32 mask = 0x7F800000;
        MIPS_MFC1(bits, ratio);
        exp = bits;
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
            _ms_printf(D_0056DF80, (double)*yaw, (double)v[2], (double)v[0], (double)ratio2, exp);
        }
    }

    if (pitch != 0) {
        float ratio = v[1] / len[1];
        u32 mask = 0x7F800000;
        MIPS_MFC1(bits, ratio);
        exp = bits;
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

void func_001ACAE8(float *a, float *b, float *c)
{
    __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                     "vmove.xyzw $vf0, $vf2\n"
                     "lqc2     $vf3, 0(%1)"
                     :
                     : "r"(a), "r"(c)
                     : "memory");
    if (b != 0) {
        __asm__ volatile("lqc2     $vf2, 0(%0)\n"
                         "vsub.xyzw $vf1, $vf1, $vf2"
                         :
                         : "r"(b)
                         : "memory");
    }
    __asm__ volatile("vmul.xyzw $vf1, $vf1, $vf3\n"
                     "vadd.xyzw $vf1, $vf1, $vf2\n"
                     "sqc2     $vf1, 0(%0)"
                     :
                     : "r"(a)
                     : "memory");
}

void func_001ACB10(float *v, float scale)
{
    u32 scaleBits;
    __asm__ volatile("mfc1     %0, %1\n"
                     "lqc2     $vf1, 0(%2)\n"
                     "qmtc2.ni %0, $vf2\n"
                     "vmulx.xyzw $vf1, $vf1, $vf2x\n"
                     "sqc2     $vf1, 0(%2)"
                     : "=&r"(scaleBits)
                     : "f"(scale), "r"(v)
                     : "memory");
}

void func_001ACB28(float *v, float scale)
{
    u32 scaleBits;
    __asm__ volatile("mfc1     %0, %1\n"
                     "lqc2     $vf1, 0(%2)\n"
                     "qmtc2.ni %0, $vf2\n"
                     "vdiv     Q, $vf0w, $vf2x\n"
                     "vwaitq\n"
                     "vmulq.xyzw $vf1, $vf1, Q\n"
                     "sqc2     $vf1, 0(%2)"
                     : "=&r"(scaleBits)
                     : "f"(scale), "r"(v)
                     : "memory");
}

void func_001ACB48(float *dst, float *eye, float *at, float *up, float roll)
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
    __asm__ volatile("lqc2     $vf4, 0x0(%0)\n"
                     "lqc2     $vf5, 0x0(%1)\n"
                     "lqc2     $vf8, 0x0(%2)\n"
                     "vsub.xyz $vf6, $vf5, $vf4\n"
                     "vmul.xyz $vf7, $vf6, $vf6\n"
                     "vaddy.x  $vf7, $vf7, $vf7y\n"
                     "vaddz.x  $vf7, $vf7, $vf7z\n"
                     "vrsqrt   Q, $vf0w, $vf7x\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf6, $vf6, Q\n"
                     "vopmula.xyz ACC, $vf6, $vf8\n"
                     "vopmsub.xyz $vf9, $vf8, $vf6\n"
                     "vmul.xyz $vf7, $vf9, $vf9\n"
                     "vaddy.x  $vf7, $vf7, $vf7y\n"
                     "vaddz.x  $vf7, $vf7, $vf7z\n"
                     "vrsqrt   Q, $vf0w, $vf7x\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf9, $vf9, Q\n"
                     "vopmula.xyz ACC, $vf6, $vf9\n"
                     "vopmsub.xyz $vf10, $vf9, $vf6\n"
                     "vmul.xyz $vf7, $vf10, $vf10\n"
                     "vaddy.x  $vf7, $vf7, $vf7y\n"
                     "vaddz.x  $vf7, $vf7, $vf7z\n"
                     "vrsqrt   Q, $vf0w, $vf7x\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf10, $vf10, Q\n"
                     "vsub.w   $vf6, $vf6, $vf6\n"
                     "vsub.w   $vf9, $vf9, $vf9\n"
                     "vsub.w   $vf10, $vf10, $vf10\n"
                     "vmove.xyzw $vf7, $vf9\n"
                     "vmove.xyzw $vf8, $vf10\n"
                     "vaddx.y  $vf9, $vf0, $vf10x\n"
                     "vaddx.z  $vf9, $vf0, $vf6x\n"
                     "vaddy.x  $vf10, $vf0, $vf7y\n"
                     "vaddy.z  $vf10, $vf0, $vf6y\n"
                     "vaddz.x  $vf6, $vf0, $vf7z\n"
                     "vaddz.y  $vf6, $vf0, $vf8z\n"
                     "vmulax.xyzw ACC, $vf9, $vf4x\n"
                     "vmadday.xyzw ACC, $vf10, $vf4y\n"
                     "vmaddz.xyzw $vf11, $vf6, $vf4z\n"
                     "vsub.xyz $vf12, $vf0, $vf11\n"
                     "vmove.w  $vf12, $vf0\n"
                     "lqc2     $vf4, 0x0(%3)\n"
                     "lqc2     $vf5, 0x0(%4)\n"
                     "vmulax.xy ACC, $vf4, $vf9x\n"
                     "vmaddy.xy $vf8, $vf5, $vf9y\n"
                     "vmove.zw $vf8, $vf9\n"
                     "sqc2     $vf8, 0x0(%5)\n"
                     "vmulax.xy ACC, $vf4, $vf10x\n"
                     "vmaddy.xy $vf9, $vf5, $vf10y\n"
                     "vmove.zw $vf9, $vf10\n"
                     "sqc2     $vf9, 0x10(%5)\n"
                     "vmulax.xy ACC, $vf4, $vf6x\n"
                     "vmaddy.xy $vf10, $vf5, $vf6y\n"
                     "vmove.zw $vf10, $vf6\n"
                     "sqc2     $vf10, 0x20(%5)\n"
                     "vmulax.xy ACC, $vf4, $vf12x\n"
                     "vmaddy.xy $vf11, $vf5, $vf12y\n"
                     "vmove.zw $vf11, $vf12\n"
                     "sqc2     $vf11, 0x30(%5)"
                     :
                     : "r"(p_eye), "r"(p_at), "r"(p_up), "r"(v0), "r"(p1), "r"(p_dst)
                     : "memory");
}

void func_001ACCB0(Vec4 *dst, const Vec4 *screen)
{
    const Vec4 *offset = screen + 7;
    const Vec4 *scale = screen + 1;
    const Vec4 *origin = screen + 2;
    const Vec4 *center = screen + 3;
    const Vec4 *viewport = screen + 5;

    screen += 4;
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "lqc2     $vf6, 0(%2)\n"
                     "lqc2     $vf7, 0(%3)\n"
                     "lqc2     $vf8, 0(%4)\n"
                     "lqc2     $vf9, 0(%5)\n"
                     "vadd.xy  $vf5, $vf5, $vf6\n"
                     "vadd.xy  $vf5, $vf5, $vf9\n"
                     "vsub.xy  $vf5, $vf5, $vf7\n"
                     "vmulw.xy $vf4, $vf4, $vf4w\n"
                     "vmulz.x  $vf4, $vf4, $vf8z\n"
                     "vmulw.y  $vf4, $vf4, $vf8w\n"
                     "vdiv     Q, $vf4x, $vf7z\n"
                     "vwaitq\n"
                     "vaddq.x  $vf4, $vf0, Q\n"
                     "vdiv     Q, $vf4y, $vf7w\n"
                     "vwaitq\n"
                     "vaddq.y  $vf4, $vf0, Q\n"
                     "vmove.xyz $vf1, $vf0\n"
                     "vsub.w   $vf1, $vf1, $vf1\n"
                     "vmove.yzw $vf2, $vf1\n"
                     "vmove.x  $vf2, $vf4\n"
                     "sqc2     $vf2, 0(%6)\n"
                     "vmove.xzw $vf3, $vf1\n"
                     "vmove.y  $vf3, $vf4\n"
                     "sqc2     $vf3, 0x10(%6)\n"
                     "vmove.w  $vf5, $vf0\n"
                     "sqc2     $vf5, 0x20(%6)\n"
                     "vmove.xyw $vf4, $vf1\n"
                     "sqc2     $vf4, 0x30(%6)"
                     :
                     : "r"(scale), "r"(origin), "r"(center), "r"(viewport), "r"(screen), "r"(offset), "r"(dst)
                     : "memory");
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
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%2)\n"
                     "vopmula.xyz ACC, $vf4, $vf5\n"
                     "vopmsub.xyz $vf6, $vf5, $vf4\n"
                     "sqc2     $vf6, 0(%1)"
                     :
                     : "r"(v.a), "r"(v.c), "r"(v.b)
                     : "memory");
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
