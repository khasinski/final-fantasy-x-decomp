/* tu_351 0x2dce38-0x2ddb48: low; ~FFXVu0InnerProduct (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_libc_ext.h"

void func_002DCE38(void *dst, const void *left, const void *right)
{
    __asm__ volatile("lqc2     $vf4, 0(%1)\n"
                     "lqc2     $vf5, 0x10(%1)\n"
                     "lqc2     $vf6, 0x20(%1)\n"
                     "lqc2     $vf7, 0x30(%1)\n"
                     "addiu    $7, $0, 4\n"
                     "1:\n"
                     "lqc2     $vf8, 0(%2)\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
                     "sqc2     $vf9, 0(%0)\n"
                     "addi     $7, $7, -1\n"
                     "addi     %2, %2, 16\n"
                     "addi     %0, %0, 16\n"
                     "bne      $0, $7, 1b"
                     : "+r"(dst), "+r"(left), "+r"(right)
                     :
                     : "$7", "memory");
}

void func_002DCE80(void *dst, const void *lhs, const void *rhs)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "vopmula.xyz ACC, $vf4, $vf5\n"
                     "vopmsub.xyz $vf6, $vf5, $vf4\n"
                     "vsub.w   $vf6, $vf6, $vf6\n"
                     "sqc2     $vf6, 0(%2)"
                     :
                     : "r"(lhs), "r"(rhs), "r"(dst)
                     : "memory");
}

/* dot product of the xyz of two vectors */
float func_002DCEA0(const void *lhs, const void *rhs)
{
    float r;

    __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(lhs) : "memory");
    __asm__ volatile("lqc2 $vf5, 0(%0)" : : "r"(rhs) : "memory");
    __asm__ volatile("vmul.xyz $vf5, $vf4, $vf5");
    __asm__ volatile("vaddy.x $vf5, $vf5, $vf5y");
    __asm__ volatile("vaddz.x $vf5, $vf5, $vf5z");
    __asm__ volatile("qmfc2.ni %0, $vf5" : "=r"(r));
    __asm__ volatile("nop");
    return r;
}

void func_002DCEC8(void *dst, void *src)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "vmul.xyz $vf5, $vf4, $vf4\n"
                     "vaddy.x  $vf5, $vf5, $vf5y\n"
                     "vaddz.x  $vf5, $vf5, $vf5z\n"
                     "vsqrt    Q, $vf5x\n"
                     "vwaitq\n"
                     "vaddq.x  $vf5, $vf0, Q\n"
                     "vdiv     Q, $vf0w, $vf5x\n"
                     "vsub.xyzw $vf6, $vf0, $vf0\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf6, $vf4, Q\n"
                     "sqc2     $vf6, 0(%1)"
                     :
                     : "r"(src), "r"(dst)
                     : "memory");
}

void func_002DCF00(void *dst, const void *src)
{
    __asm__ volatile("lq       $8, 0(%1)\n"
                     "lq       $9, 0x10(%1)\n"
                     "lq       $10, 0x20(%1)\n"
                     "lq       $11, 0x30(%1)\n"
                     "pextlw   $12, $9, $8\n"
                     "pextuw   $13, $9, $8\n"
                     "pextlw   $14, $11, $10\n"
                     "pextuw   $15, $11, $10\n"
                     "pcpyld   $8, $14, $12\n"
                     "pcpyud   $9, $12, $14\n"
                     "pcpyld   $10, $15, $13\n"
                     "pcpyud   $11, $13, $15\n"
                     "sq       $8, 0(%0)\n"
                     "sq       $9, 0x10(%0)\n"
                     "sq       $10, 0x20(%0)\n"
                     "sq       $11, 0x30(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

void func_002DCF48(void *dst, const void *src)
{
    __asm__ volatile("lq       $8, 0(%1)\n"
                     "lq       $9, 0x10(%1)\n"
                     "lq       $10, 0x20(%1)\n"
                     "lqc2     $vf4, 0x30(%1)\n"
                     "vmove.xyzw $vf5, $vf4\n"
                     "vsub.xyz $vf4, $vf4, $vf4\n"
                     "vmove.xyzw $vf9, $vf4\n"
                     "qmfc2.ni $11, $vf4\n"
                     "pextlw   $12, $9, $8\n"
                     "pextuw   $13, $9, $8\n"
                     "pextlw   $14, $11, $10\n"
                     "pextuw   $15, $11, $10\n"
                     "pcpyld   $8, $14, $12\n"
                     "pcpyud   $9, $12, $14\n"
                     "pcpyld   $10, $15, $13\n"
                     "qmtc2.ni $8, $vf6\n"
                     "qmtc2.ni $9, $vf7\n"
                     "qmtc2.ni $10, $vf8\n"
                     "vmulax.xyz ACC, $vf6, $vf5x\n"
                     "vmadday.xyz ACC, $vf7, $vf5y\n"
                     "vmaddz.xyz $vf4, $vf8, $vf5z\n"
                     "vsub.xyz $vf4, $vf9, $vf4\n"
                     "sq       $8, 0(%0)\n"
                     "sq       $9, 0x10(%0)\n"
                     "sq       $10, 0x20(%0)\n"
                     "sqc2     $vf4, 0x30(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

void func_002DCFB8(void *dst, const void *src, float divisor)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "mfc1     $8, %1\n"
                     "qmtc2.ni $8, $vf5\n"
                     "vdiv     Q, $vf0w, $vf5x\n"
                     "vwaitq\n"
                     "vmulq.xyzw $vf4, $vf4, Q\n"
                     "sqc2     $vf4, 0(%2)"
                     :
                     : "r"(src), "f"(divisor), "r"(dst)
                     : "$8", "memory");
}

void func_002DCFD8(void *dst, const void *src, float divisor)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "mfc1     $8, %1\n"
                     "qmtc2.ni $8, $vf5\n"
                     "vdiv     Q, $vf0w, $vf5x\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf4, $vf4, Q\n"
                     "sqc2     $vf4, 0(%2)"
                     :
                     : "r"(src), "f"(divisor), "r"(dst)
                     : "$8", "memory");
}

void func_002DCFF8(void *dst, const void *lhs, const void *rhs, float weight)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "mfc1     $8, %2\n"
                     "qmtc2.ni $8, $vf6\n"
                     "vaddw.x  $vf7, $vf0, $vf0w\n"
                     "vsub.x   $vf8, $vf7, $vf6\n"
                     "vmulax.xyzw ACC, $vf4, $vf6x\n"
                     "vmaddx.xyzw $vf9, $vf5, $vf8x\n"
                     "sqc2     $vf9, 0(%3)"
                     :
                     : "r"(lhs), "r"(rhs), "f"(weight), "r"(dst)
                     : "$8", "memory");
}

void func_002DD020(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "vadd.xyzw $vf6, $vf4, $vf5\n"
                     "sqc2     $vf6, 0(%2)"
                     :
                     : "r"(lhs), "r"(rhs), "r"(dst)
                     : "memory");
}

void func_002DD038(Vec4 *dst, Vec4 *lhs, Vec4 *rhs)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "vsub.xyzw $vf6, $vf4, $vf5\n"
                     "sqc2     $vf6, 0(%2)"
                     :
                     : "r"(lhs), "r"(rhs), "r"(dst)
                     : "memory");
}

void func_002DD050(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "vmul.xyzw $vf6, $vf4, $vf5\n"
                     "sqc2     $vf6, 0(%2)"
                     :
                     : "r"(lhs), "r"(rhs), "r"(dst)
                     : "memory");
}

void func_002DD068(void *dst, void *src, float scale)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "mfc1     $8, %1\n"
                     "qmtc2.ni $8, $vf5\n"
                     "vmulx.xyzw $vf6, $vf4, $vf5x\n"
                     "sqc2     $vf6, 0(%2)"
                     :
                     : "r"(src), "f"(scale), "r"(dst)
                     : "$8", "memory");
}

void func_002DD080(Blk64 *dst, Blk64 *src, float *offset)
{
    __asm__ volatile("lqc2     $vf4, 0(%2)\n"
                     "lqc2     $vf5, 0x30(%1)\n"
                     "lq       $7, 0(%1)\n"
                     "lq       $8, 0x10(%1)\n"
                     "lq       $9, 0x20(%1)\n"
                     "vadd.xyz $vf5, $vf5, $vf4\n"
                     "sq       $7, 0(%0)\n"
                     "sq       $8, 0x10(%0)\n"
                     "sq       $9, 0x20(%0)\n"
                     "sqc2     $vf5, 0x30(%0)"
                     :
                     : "r"(dst), "r"(src), "r"(offset)
                     : "$7", "$8", "$9", "memory");
}

void func_002DD0B0(void *pa, void *pb)
{
    __asm__ volatile("lq       $6, 0(%1)\n"
                     "sq       $6, 0(%0)"
                     :
                     : "r"(pa), "r"(pb)
                     : "$6", "memory");
}

void func_002DD0C0(void *pa, void *pb)
{
    __asm__ volatile("lq       $6, 0(%1)\n"
                     "lq       $7, 0x10(%1)\n"
                     "lq       $8, 0x20(%1)\n"
                     "lq       $9, 0x30(%1)\n"
                     "sq       $6, 0(%0)\n"
                     "sq       $7, 0x10(%0)\n"
                     "sq       $8, 0x20(%0)\n"
                     "sq       $9, 0x30(%0)"
                     :
                     : "r"(pa), "r"(pb)
                     : "$6", "$7", "$8", "$9", "memory");
}

void func_002DD0E8(void *dst, const void *src)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "vftoi4.xyzw $vf5, $vf4\n"
                     "sqc2     $vf5, 0(%1)"
                     :
                     : "r"(src), "r"(dst)
                     : "memory");
}

void func_002DD0F8(void *dst, const void *src)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "vftoi0.xyzw $vf5, $vf4\n"
                     "sqc2     $vf5, 0(%1)"
                     :
                     : "r"(src), "r"(dst)
                     : "memory");
}

void func_002DD108(void *dst, const void *src)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "vitof4.xyzw $vf5, $vf4\n"
                     "sqc2     $vf5, 0(%1)"
                     :
                     : "r"(src), "r"(dst)
                     : "memory");
}

void func_002DD118(void *dst, const void *src)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "vitof0.xyzw $vf5, $vf4\n"
                     "sqc2     $vf5, 0(%1)"
                     :
                     : "r"(src), "r"(dst)
                     : "memory");
}

void func_002DD128(void *dst)
{
    __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0\n"
                     "vadd.w   $vf4, $vf4, $vf0\n"
                     "vmr32.xyzw $vf5, $vf4\n"
                     "vmr32.xyzw $vf6, $vf5\n"
                     "vmr32.xyzw $vf7, $vf6\n"
                     "sqc2     $vf4, 0x30(%0)\n"
                     "sqc2     $vf5, 0x20(%0)\n"
                     "sqc2     $vf6, 0x10(%0)\n"
                     "sqc2     $vf7, 0(%0)"
                     :
                     : "r"(dst)
                     : "memory");
}


void func_002DD150(int unused0, int unused1, int unused2, int negate);
INCLUDE_HASM("game/platform/ffx_2DCE38", func_002DD150);

INCLUDE_HASM("game/platform/ffx_2DCE38", func_002DD1C8);

INCLUDE_HASM("game/platform/ffx_2DCE38", func_002DD270);

INCLUDE_HASM("game/platform/ffx_2DCE38", func_002DD318);

void func_002DD3C0(void *m, void *src, float *v)
{
    func_002DD1C8(m, src, v[2]);
    func_002DD318(m, m, v[1]);
    func_002DD270(m, m, v[0]);
}

void func_002DD410(void *dst, const void *src, float lower, float upper)
{
    __asm__ volatile("mfc1     $8, %0\n"
                     "mfc1     $9, %1\n"
                     "lqc2     $vf6, 0(%2)\n"
                     "qmtc2.ni $8, $vf4\n"
                     "qmtc2.ni $9, $vf5\n"
                     "vmaxx.xyzw $vf6, $vf6, $vf4x\n"
                     "vminix.xyzw $vf6, $vf6, $vf5x\n"
                     "sqc2     $vf6, 0(%3)"
                     :
                     : "f"(lower), "f"(upper), "r"(src), "r"(dst)
                     : "$8", "$9", "memory");
}

void func_002DD438(s32 arg0, float *arg1, void *arg2, s32 *arg3) {
    u8 sp[0x10];
    u8 sp10[0x10];
    u8 sp20[0x20];
    u8 sp40[0x10];

    func_002DD128(sp);
    func_002DCE80(sp40, arg3, arg2);
    func_002DCEC8(sp, sp40);
    func_002DCEC8(sp20, arg2);
    func_002DCE80(sp10, sp20, sp);
    func_002DD080((Blk64 *) sp, (Blk64 *) sp, arg1);
    func_002DCF48((u_long128 *)arg0, (const u_long128 *)sp);
}

void func_002DD4E8(float *m, void *r0, void *r1, void *r2)
{
    u8 sp[0x10];

    func_002DD068(sp, r0, -1.0f);
    func_002DCEC8(&m[0], sp);
    func_002DD068(sp, r1, -1.0f);
    func_002DCEC8(&m[4], sp);
    func_002DD068(sp, r2, -1.0f);
    func_002DCEC8(&m[8], sp);
    m[12] = m[13] = m[14] = 0.0f;
    m[15] = 1.0f;
    func_002DCF00((u_long128 *)m, (const u_long128 *)m);
}

void func_002DD5A8(Vec4 *m, void *r0, void *r1, void *r2, void *r3)
{
    func_002DD0B0(&m[0], r0);
    func_002DD0B0(&m[1], r1);
    func_002DD0B0(&m[2], r2);
    func_002DD0B0(&m[3], r3);
}

void func_002DD610(void *a, float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8)
{
    Vec4 *m = a;
    Vec4 sp[4];
    float f20 = (-f6 * f7 + f5 * f8) / (-f7 + f8);
    float f21 = f8 * f7 * (-f5 + f6) / (-f7 + f8);

    func_002DD128(m);
    m[0].x = f0;
    m[1].y = f0;
    m[2].z = 0.0f;
    m[2].w = m[3].z = 1.0f;
    m[3].w = 0.0f;
    func_002DD128(sp);
    sp[0].x = f1;
    sp[1].y = f2;
    sp[2].z = f21;
    sp[3].x = f3;
    sp[3].y = f4;
    sp[3].z = f20;
    func_002DCE38(m, sp, m);
}

void func_002DD718(float *out, float *p, float x, float y, float z, int flag)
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

void func_002DD8A8(void *dst, const void *matrix, const void *src, int count, int integerDepth)
{
    __asm__ volatile("lqc2     $vf4, 0(%1)\n"
                     "lqc2     $vf5, 0x10(%1)\n"
                     "lqc2     $vf6, 0x20(%1)\n"
                     "lqc2     $vf7, 0x30(%1)\n"
                     "1:\n"
                     "lqc2     $vf8, 0(%2)\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
                     "vdiv     Q, $vf0w, $vf9w\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf9, $vf9, Q\n"
                     "vftoi4.xyzw $vf10, $vf9\n"
                     "beqz     %4, 2f\n"
                     "vftoi0.zw $vf10, $vf9\n"
                     "2:\n"
                     "sqc2     $vf10, 0(%0)\n"
                     "addi     %3, %3, -1\n"
                     "addi     %2, %2, 16\n"
                     "addi     %0, %0, 16\n"
                     "bne      $0, %3, 1b"
                     : "+r"(dst), "+r"(matrix), "+r"(src), "+r"(count)
                     : "r"(integerDepth)
                     : "memory");
}

void func_002DD900(void *a, void *b, void *c, int flag)
{
    __asm__ volatile("lqc2     $vf4, 0x0(%0)\n"
                     "lqc2     $vf5, 0x10(%0)\n"
                     "lqc2     $vf6, 0x20(%0)\n"
                     "lqc2     $vf7, 0x30(%0)\n"
                     "lqc2     $vf8, 0x0(%1)\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
                     "vdiv     Q, $vf0w, $vf9w\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf9, $vf9, Q\n"
                     "vftoi4.xyzw $vf10, $vf9"
                     :
                     : "r"(b), "r"(c)
                     : "memory");
    if (flag) {
        __asm__ volatile("vftoi0.zw $vf10, $vf9");
    }
    __asm__ volatile("sqc2 $vf10, 0x0(%0)" : : "r"(a) : "memory");
}

void func_002DD948(void *dst, float *src)
{
    float *d = dst;

    d[0] = src[0];
    d[1] = src[1];
    d[2] = src[2];
}

void func_002DD968(void *dst, const void *lhs, const void *rhs, float weight)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "mfc1     $8, %2\n"
                     "qmtc2.ni $8, $vf6\n"
                     "vmove.w  $vf9, $vf4\n"
                     "vaddw.x  $vf7, $vf0, $vf0w\n"
                     "vsub.x   $vf8, $vf7, $vf6\n"
                     "vmulax.xyz ACC, $vf4, $vf6x\n"
                     "vmaddx.xyz $vf9, $vf5, $vf8x\n"
                     "sqc2     $vf9, 0(%3)"
                     :
                     : "r"(lhs), "r"(rhs), "f"(weight), "r"(dst)
                     : "$8", "memory");
}

void func_002DD998(void *dst, const void *src, float scale)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "mfc1     $8, %1\n"
                     "qmtc2.ni $8, $vf5\n"
                     "vmulx.xyz $vf4, $vf4, $vf5x\n"
                     "sqc2     $vf4, 0(%2)"
                     :
                     : "r"(src), "f"(scale), "r"(dst)
                     : "$8", "memory");
}

int func_002DD9B0(void *a)
{
    int r;
    u64 k;
    __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0");
    k = 0x4580000045800000UL;
    __asm__ volatile("lqc2 $vf7, 0x0(%0)" : : "r"(a) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf6" : : "r"(k));
    __asm__ volatile("ctc2.ni $0, $vi16");
    __asm__ volatile("vsub.xyw $vf5, $vf7, $vf4");
    __asm__ volatile("vsub.xy $vf5, $vf6, $vf7");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    VU0_CFC2_NI(r, 16);
    return r & 0xC0;
}

int func_002DD9F8(void *a, void *b, void *c)
{
    int r;
    u64 k;
    __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0");
    k = 0x4580000045800000UL;
    __asm__ volatile("lqc2 $vf6, 0x0(%0)" : : "r"(a) : "memory");
    __asm__ volatile("lqc2 $vf8, 0x0(%0)" : : "r"(b) : "memory");
    __asm__ volatile("lqc2 $vf9, 0x0(%0)" : : "r"(c) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf7" : : "r"(k));
    __asm__ volatile("ctc2.ni $0, $vi16");
    __asm__ volatile("vsub.xyw $vf5, $vf6, $vf4");
    __asm__ volatile("vsub.xy $vf5, $vf7, $vf6");
    __asm__ volatile("vsub.xyw $vf5, $vf8, $vf4");
    __asm__ volatile("vsub.xy $vf5, $vf7, $vf8");
    __asm__ volatile("vsub.xyw $vf5, $vf9, $vf4");
    __asm__ volatile("vsub.xy $vf5, $vf7, $vf9");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    VU0_CFC2_NI(r, 16);
    return r & 0xC0;
}

int func_002DDA58(const void *lower, const void *upper, const void *matrix, const void *vertices, int count)
{
    int flags;

    __asm__ volatile("lqc2     $vf8, 0(%1)\n"
                     "lqc2     $vf4, 0(%3)\n"
                     "lqc2     $vf5, 0x10(%3)\n"
                     "lqc2     $vf6, 0x20(%3)\n"
                     "lqc2     $vf7, 0x30(%3)\n"
                     "lqc2     $vf9, 0(%4)\n"
                     "lqc2     $vf10, 0(%5)\n"
                     "lqc2     $vf11, 0(%4)\n"
                     "lqc2     $vf12, 0(%5)\n"
                     "1:\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf8, $vf7, $vf8w\n"
                     "vmulw.xyz $vf11, $vf9, $vf8w\n"
                     "vmulw.xyz $vf12, $vf10, $vf8w\n"
                     "vnop\n"
                     "vnop\n"
                     "ctc2.ni  $0, $vi16\n"
                     "vsub.xyw $vf11, $vf8, $vf11\n"
                     "vsub.xyw $vf12, $vf12, $vf8\n"
                     "vmove.w  $vf11, $vf9\n"
                     "vmove.w  $vf12, $vf10\n"
                     "vnop\n"
                     "addi     %1, %1, 16\n"
                     "lqc2     $vf8, 0(%1)\n"
                     "addi     %2, %2, -1\n"
                     "cfc2.ni  %0, $vi16\n"
                     "andi     %0, %0, 0xc0\n"
                     "beqz     %0, 2f\n"
                     "bne      $0, %2, 1b\n"
                     "addi     %0, $0, 1\n"
                     "2:"
                     : "=&r"(flags), "+r"(vertices), "+r"(count)
                     : "r"(matrix), "r"(lower), "r"(upper)
                     : "memory");
    return flags;
}

extern u_long128 _ffx_D_00566310[2] __asm__("D_00566310");

void func_002DDAE8(void)
{
    *(volatile u32 *)0x10003830 = 0; /* volatile: VIF0_MARK (HW MMIO) */
    *(volatile u32 *)0x10003820 = 0; /* volatile: VIF0_ERR (HW MMIO) */
    *(volatile u32 *)0x10003810 = 1; /* volatile: VIF0_FBRST (HW MMIO) */
    __asm__ volatile("cfc2.ni  $8, $vi28\n"
                     "ori      $8, $8, 2\n"
                     "ctc2.ni  $8, $vi28\n"
                     "sync.p"
                     :
                     :
                     : "$8");
    *(volatile u_long128 *)0x10004000 = _ffx_D_00566310[0]; /* volatile: VIF0_FIFO (HW MMIO) */
    *(u_long128 *)0x10004000 = _ffx_D_00566310[1];
}
