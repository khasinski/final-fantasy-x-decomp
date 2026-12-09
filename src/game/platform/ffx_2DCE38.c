/* tu_351 0x2dce38-0x2ddb48: low; ~FFXVu0InnerProduct (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/v7.h"

void func_002DCE38(void *dst, void *left, void *right)
{
    register int columns __asm__("$7"); /* DEBT(REG): columns in $7 holds the number of matrix columns remaining to transform. */
    register int zero __asm__("$0"); /* DEBT(REG): zero in $0 holds the architectural zero used by the counted loop branch. */

    VU0_LQC2(4, 0, left);
    VU0_LQC2(5, 0x10, left);
    VU0_LQC2(6, 0x20, left);
    VU0_LQC2(7, 0x30, left);
    MIPS_ADDIU0(columns, 4);
    __asm__ volatile("" : "=r"(zero)); /* DEBT(FAKE): Model the implicit value of zero without emitting a definition. */
    do {
        VU0_LQC2(8, 0, right);
        VU0_OP("vmulax.xyzw ACC, $vf4, $vf8x");
        VU0_OP("vmadday.xyzw ACC, $vf5, $vf8y");
        VU0_OP("vmaddaz.xyzw ACC, $vf6, $vf8z");
        VU0_OP("vmaddw.xyzw $vf9, $vf7, $vf8w");
        VU0_SQC2(9, 0, dst);
        MIPS_ADDI(columns, -1);
        MIPS_ADDI(right, 16);
        MIPS_ADDI(dst, 16);
    } while (zero != columns);
}

void func_002DCE80(void *dst, const void *lhs, const void *rhs)
{
    VU0_LQC2(4, 0, lhs);
    VU0_LQC2(5, 0, rhs);
    VU0_OP("vopmula.xyz ACC, $vf4, $vf5");
    VU0_OP("vopmsub.xyz $vf6, $vf5, $vf4");
    VU0_OP("vsub.w $vf6, $vf6, $vf6");
    VU0_SQC2(6, 0, dst);
}

/* dot product of the xyz of two vectors */
float func_002DCEA0(const void *lhs, const void *rhs)
{
    u32 bits;
    float r;

    VU0_LQC2(4, 0, lhs);
    VU0_LQC2(5, 0, rhs);
    VU0_OP("vmul.xyz $vf5, $vf4, $vf5");
    VU0_OP("vaddy.x $vf5, $vf5, $vf5y");
    VU0_OP("vaddz.x $vf5, $vf5, $vf5z");
    VU0_QMFC2_NI(bits, 5);
    MIPS_ASM_MTC1(r, bits);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
    return r;
}

void func_002DCEC8(void *dst, void *src)
{
    VU0_LQC2(4, 0, src);
    VU0_OP("vmul.xyz $vf5, $vf4, $vf4");
    VU0_OP("vaddy.x $vf5, $vf5, $vf5y");
    VU0_OP("vaddz.x $vf5, $vf5, $vf5z");
    VU0_OP("vsqrt Q, $vf5x");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.x $vf5, $vf0, Q");
    VU0_OP("vdiv Q, $vf0w, $vf5x");
    VU0_OP("vsub.xyzw $vf6, $vf0, $vf0");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf6, $vf4, Q");
    VU0_SQC2(6, 0, dst);
}

void func_002DCF00(volatile u_long128 *dst, const volatile u_long128 *src)
{
    register u_long128 row0 __asm__("$8"); /* DEBT(REG): row0 in $8 holds an input quadword for the packed transpose. */
    register u_long128 row1 __asm__("$9"); /* DEBT(REG): row1 in $9 holds an input quadword for the packed transpose. */
    register u_long128 row2 __asm__("$10"); /* DEBT(REG): row2 in $10 holds an input quadword for the packed transpose. */
    register u_long128 row3 __asm__("$11"); /* DEBT(REG): row3 in $11 holds an input quadword for the packed transpose. */
    register u_long128 lo01 __asm__("$12"); /* DEBT(REG): lo01 in $12 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 hi01 __asm__("$13"); /* DEBT(REG): hi01 in $13 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 lo23 __asm__("$14"); /* DEBT(REG): lo23 in $14 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 hi23 __asm__("$15"); /* DEBT(REG): hi23 in $15 holds the interleaved pair of input rows used to assemble the transposed columns. */

    row0 = src[0];
    row1 = src[1];
    row2 = src[2];
    row3 = src[3];
    MMI_OP3V("pextlw", lo01, row1, row0);
    MMI_OP3V("pextuw", hi01, row1, row0);
    MMI_OP3V("pextlw", lo23, row3, row2);
    MMI_OP3V("pextuw", hi23, row3, row2);
    MMI_OP3V("pcpyld", row0, lo23, lo01);
    MMI_OP3V("pcpyud", row1, lo01, lo23);
    MMI_OP3V("pcpyld", row2, hi23, hi01);
    MMI_OP3V("pcpyud", row3, hi01, hi23);
    dst[0] = row0;
    dst[1] = row1;
    dst[2] = row2;
    dst[3] = row3;
}

void func_002DCF48(volatile u_long128 *dst, const volatile u_long128 *src)
{
    register u_long128 row0 __asm__("$8"); /* DEBT(REG): row0 in $8 holds an input quadword for the packed transpose. */
    register u_long128 row1 __asm__("$9"); /* DEBT(REG): row1 in $9 holds an input quadword for the packed transpose. */
    register u_long128 row2 __asm__("$10"); /* DEBT(REG): row2 in $10 holds an input quadword for the packed transpose. */
    register u_long128 row3 __asm__("$11"); /* DEBT(REG): row3 in $11 holds an input quadword for the packed transpose. */
    register u_long128 lo01 __asm__("$12"); /* DEBT(REG): lo01 in $12 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 hi01 __asm__("$13"); /* DEBT(REG): hi01 in $13 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 lo23 __asm__("$14"); /* DEBT(REG): lo23 in $14 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 hi23 __asm__("$15"); /* DEBT(REG): hi23 in $15 holds the interleaved pair of input rows used to assemble the transposed columns. */

    row0 = src[0];
    row1 = src[1];
    row2 = src[2];
    VU0_LQC2(4, 0x30, src);
    VU0_OP("vmove.xyzw $vf5, $vf4");
    VU0_OP("vsub.xyz $vf4, $vf4, $vf4");
    VU0_OP("vmove.xyzw $vf9, $vf4");
    VU0_QMFC2_NI(row3, 4);
    MMI_OP3V("pextlw", lo01, row1, row0);
    MMI_OP3V("pextuw", hi01, row1, row0);
    MMI_OP3V("pextlw", lo23, row3, row2);
    MMI_OP3V("pextuw", hi23, row3, row2);
    MMI_OP3V("pcpyld", row0, lo23, lo01);
    MMI_OP3V("pcpyud", row1, lo01, lo23);
    MMI_OP3V("pcpyld", row2, hi23, hi01);
    VU0_QMTC2_NI(6, row0);
    VU0_QMTC2_NI(7, row1);
    VU0_QMTC2_NI(8, row2);
    VU0_OP("vmulax.xyz ACC, $vf6, $vf5x");
    VU0_OP("vmadday.xyz ACC, $vf7, $vf5y");
    VU0_OP("vmaddz.xyz $vf4, $vf8, $vf5z");
    VU0_OP("vsub.xyz $vf4, $vf9, $vf4");
    dst[0] = row0;
    dst[1] = row1;
    dst[2] = row2;
    VU0_SQC2(4, 0x30, dst);
}

void func_002DCFB8(void *dst, const void *src, float divisor)
{
    register int divisorBits __asm__("$8"); /* DEBT(REG): divisorBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    VU0_LQC2(4, 0, src);
    MIPS_MFC1(divisorBits, divisor);
    VU0_QMTC2_NI(5, divisorBits);
    VU0_OP("vdiv Q, $vf0w, $vf5x");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyzw $vf4, $vf4, Q");
    VU0_SQC2(4, 0, dst);
}

void func_002DCFD8(void *dst, const void *src, float divisor)
{
    register int divisorBits __asm__("$8"); /* DEBT(REG): divisorBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    VU0_LQC2(4, 0, src);
    MIPS_MFC1(divisorBits, divisor);
    VU0_QMTC2_NI(5, divisorBits);
    VU0_OP("vdiv Q, $vf0w, $vf5x");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf4, $vf4, Q");
    VU0_SQC2(4, 0, dst);
}

void func_002DCFF8(void *dst, const void *lhs, const void *rhs, float weight)
{
    register int weightBits __asm__("$8"); /* DEBT(REG): weightBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    VU0_LQC2(4, 0, lhs);
    VU0_LQC2(5, 0, rhs);
    MIPS_MFC1(weightBits, weight);
    VU0_QMTC2_NI(6, weightBits);
    VU0_OP("vaddw.x $vf7, $vf0, $vf0w");
    VU0_OP("vsub.x $vf8, $vf7, $vf6");
    VU0_OP("vmulax.xyzw ACC, $vf4, $vf6x");
    VU0_OP("vmaddx.xyzw $vf9, $vf5, $vf8x");
    VU0_SQC2(9, 0, dst);
}

void func_002DD020(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    VU0_LQC2(4, 0, lhs);
    VU0_LQC2(5, 0, rhs);
    VU0_OP("vadd.xyzw $vf6, $vf4, $vf5");
    VU0_SQC2(6, 0, dst);
}

void func_002DD038(Vec4 *dst, Vec4 *lhs, Vec4 *rhs)
{
    VU0_LQC2(4, 0, lhs);
    VU0_LQC2(5, 0, rhs);
    VU0_OP("vsub.xyzw $vf6, $vf4, $vf5");
    VU0_SQC2(6, 0, dst);
}

void func_002DD050(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    VU0_LQC2(4, 0, lhs);
    VU0_LQC2(5, 0, rhs);
    VU0_OP("vmul.xyzw $vf6, $vf4, $vf5");
    VU0_SQC2(6, 0, dst);
}

void func_002DD068(void *dst, void *src, float scale)
{
    register int scaleBits __asm__("$8"); /* DEBT(REG): scaleBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    VU0_LQC2(4, 0, src);
    MIPS_MFC1(scaleBits, scale);
    VU0_QMTC2_NI(5, scaleBits);
    VU0_OP("vmulx.xyzw $vf6, $vf4, $vf5x");
    VU0_SQC2(6, 0, dst);
}

void func_002DD080(Blk64 *dst, Blk64 *src, float *offset)
{
    register u_long128 row0 __asm__("$7"); /* DEBT(REG): row0 in $7 holds the source quadword until its matching destination row is stored. */
    register u_long128 row1 __asm__("$8"); /* DEBT(REG): row1 in $8 holds the source quadword until its matching destination row is stored. */
    register u_long128 row2 __asm__("$9"); /* DEBT(REG): row2 in $9 holds the source quadword until its matching destination row is stored. */

    VU0_LQC2(4, 0, offset);
    VU0_LQC2(5, 0x30, src);
    row0 = ((const volatile u_long128 *)src)[0];
    row1 = ((const volatile u_long128 *)src)[1];
    row2 = ((const volatile u_long128 *)src)[2];
    VU0_OP("vadd.xyz $vf5, $vf5, $vf4");
    ((volatile u_long128 *)dst)[0] = row0;
    ((volatile u_long128 *)dst)[1] = row1;
    ((volatile u_long128 *)dst)[2] = row2;
    VU0_SQC2(5, 0x30, dst);
}

void func_002DD0B0(void *pa, void *pb)
{
    u_long128 *a = pa, *b = pb;
    register u_long128 t __asm__("$6") = *b;
    *a = t;
}

void func_002DD0C0(void *pa, void *pb)
{
    u_long128 *a = pa, *b = pb;
    register u_long128 t0 __asm__("$6");
    register u_long128 t1 __asm__("$7");
    register u_long128 t2 __asm__("$8");
    register u_long128 t3 __asm__("$9");
    t0 = b[0];
    __asm__ volatile("");
    t1 = b[1];
    __asm__ volatile("");
    t2 = b[2];
    __asm__ volatile("");
    t3 = b[3];
    __asm__ volatile("");
    a[0] = t0;
    __asm__ volatile("");
    a[1] = t1;
    __asm__ volatile("");
    a[2] = t2;
    __asm__ volatile("");
    a[3] = t3;
}

void func_002DD0E8(void *dst, const void *src)
{
    VU0_LQC2(4, 0, src);
    VU0_OP("vftoi4.xyzw $vf5, $vf4");
    VU0_SQC2(5, 0, dst);
}

void func_002DD0F8(void *dst, const void *src)
{
    VU0_LQC2(4, 0, src);
    VU0_OP("vftoi0.xyzw $vf5, $vf4");
    VU0_SQC2(5, 0, dst);
}

void func_002DD108(void *dst, const void *src)
{
    VU0_LQC2(4, 0, src);
    VU0_OP("vitof4.xyzw $vf5, $vf4");
    VU0_SQC2(5, 0, dst);
}

void func_002DD118(void *dst, const void *src)
{
    VU0_LQC2(4, 0, src);
    VU0_OP("vitof0.xyzw $vf5, $vf4");
    VU0_SQC2(5, 0, dst);
}

void func_002DD128(void *dst)
{
    VU0_OP("vsub.xyzw $vf4, $vf0, $vf0");
    VU0_OP("vadd.w $vf4, $vf4, $vf0");
    VU0_OP("vmr32.xyzw $vf5, $vf4");
    VU0_OP("vmr32.xyzw $vf6, $vf5");
    VU0_OP("vmr32.xyzw $vf7, $vf6");
    VU0_SQC2(4, 0x30, dst);
    VU0_SQC2(5, 0x20, dst);
    VU0_SQC2(6, 0x10, dst);
    VU0_SQC2(7, 0, dst);
}

extern const Vec4 D_00566300;

void func_002DD150(int unused0, int unused1, int unused2, int negate);
INCLUDE_ASM("build/ee_asm/game/platform/ffx_2DCE38", func_002DD150);

INCLUDE_ASM("build/ee_asm/game/platform/ffx_2DCE38", func_002DD1C8);

INCLUDE_ASM("build/ee_asm/game/platform/ffx_2DCE38", func_002DD270);

INCLUDE_ASM("build/ee_asm/game/platform/ffx_2DCE38", func_002DD318);

void func_002DD3C0(void *m, void *src, float *v)
{
    func_002DD1C8(m, src, v[2]);
    func_002DD318(m, m, v[1]);
    func_002DD270(m, m, v[0]);
}

void func_002DD410(void *dst, const void *src, float lower, float upper)
{
    register int lowerBits __asm__("$8"); /* DEBT(REG): lowerBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */
    register int upperBits __asm__("$9"); /* DEBT(REG): upperBits in $9 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    MIPS_MFC1(lowerBits, lower);
    MIPS_MFC1(upperBits, upper);
    VU0_LQC2(6, 0, src);
    VU0_QMTC2_NI(4, lowerBits);
    VU0_QMTC2_NI(5, upperBits);
    VU0_OP("vmaxx.xyzw $vf6, $vf6, $vf4x");
    VU0_OP("vminix.xyzw $vf6, $vf6, $vf5x");
    VU0_SQC2(6, 0, dst);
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

void func_002DD718(float *out, float *p, int flag, float x, float y, float z)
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
    register int zero __asm__("$0"); /* DEBT(REG): zero in $0 holds the architectural zero used by the counted loop branch. */

    VU0_LQC2(4, 0, matrix);
    VU0_LQC2(5, 0x10, matrix);
    VU0_LQC2(6, 0x20, matrix);
    VU0_LQC2(7, 0x30, matrix);
    __asm__ volatile("" : "=r"(zero)); /* DEBT(FAKE): Model the implicit value of zero without emitting a definition. */
    do {
        VU0_LQC2(8, 0, src);
        VU0_OP("vmulax.xyzw ACC, $vf4, $vf8x");
        VU0_OP("vmadday.xyzw ACC, $vf5, $vf8y");
        VU0_OP("vmaddaz.xyzw ACC, $vf6, $vf8z");
        VU0_OP("vmaddw.xyzw $vf9, $vf7, $vf8w");
        VU0_OP("vdiv Q, $vf0w, $vf9w");
        VU0_OP("vwaitq");
        VU0_OP("vmulq.xyz $vf9, $vf9, Q");
        VU0_OP("vftoi4.xyzw $vf10, $vf9");
        if (integerDepth) {
            VU0_OP("vftoi0.zw $vf10, $vf9");
        }
        VU0_SQC2(10, 0, dst);
        MIPS_ADDI(count, -1);
        MIPS_ADDI(src, 16);
        MIPS_ADDI(dst, 16);
    } while (zero != count);
}

void func_002DD900(void *a, void *b, void *c, int flag)
{
    VU0_LQC2(4, 0x0, b);
    VU0_LQC2(5, 0x10, b);
    VU0_LQC2(6, 0x20, b);
    VU0_LQC2(7, 0x30, b);
    VU0_LQC2(8, 0x0, c);
    VU0_OP("vmulax.xyzw ACC, $vf4, $vf8x");
    VU0_OP("vmadday.xyzw ACC, $vf5, $vf8y");
    VU0_OP("vmaddaz.xyzw ACC, $vf6, $vf8z");
    VU0_OP("vmaddw.xyzw $vf9, $vf7, $vf8w");
    VU0_OP("vdiv Q, $vf0w, $vf9w");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf9, $vf9, Q");
    VU0_OP("vftoi4.xyzw $vf10, $vf9");
    if (flag) {
        VU0_OP("vftoi0.zw $vf10, $vf9");
    }
    VU0_SQC2(10, 0x0, a);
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
    register int weightBits __asm__("$8"); /* DEBT(REG): weightBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    VU0_LQC2(4, 0, lhs);
    VU0_LQC2(5, 0, rhs);
    MIPS_MFC1(weightBits, weight);
    VU0_QMTC2_NI(6, weightBits);
    VU0_OP("vmove.w $vf9, $vf4");
    VU0_OP("vaddw.x $vf7, $vf0, $vf0w");
    VU0_OP("vsub.x $vf8, $vf7, $vf6");
    VU0_OP("vmulax.xyz ACC, $vf4, $vf6x");
    VU0_OP("vmaddx.xyz $vf9, $vf5, $vf8x");
    VU0_SQC2(9, 0, dst);
}

void func_002DD998(void *dst, const void *src, float scale)
{
    register int scaleBits __asm__("$8"); /* DEBT(REG): scaleBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    VU0_LQC2(4, 0, src);
    MIPS_MFC1(scaleBits, scale);
    VU0_QMTC2_NI(5, scaleBits);
    VU0_OP("vmulx.xyz $vf4, $vf4, $vf5x");
    VU0_SQC2(4, 0, dst);
}

int func_002DD9B0(void *a)
{
    int r;
    register u64 k __asm__("$2");
    VU0_OP("vsub.xyzw $vf4, $vf0, $vf0");
    k = 0x4580000045800000UL;
    __asm__ volatile("" : : "r"(k));
    VU0_LQC2(7, 0x0, a);
    VU0_QMTC2_NI(6, k);
    VU0_CTC2_NI_ZERO(16);
    VU0_OP("vsub.xyw $vf5, $vf7, $vf4");
    VU0_OP("vsub.xy $vf5, $vf6, $vf7");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_CFC2_NI(r, 16);
    return r & 0xC0;
}

int func_002DD9F8(void *a, void *b, void *c)
{
    int r;
    register u64 k __asm__("$2");
    VU0_OP("vsub.xyzw $vf4, $vf0, $vf0");
    k = 0x4580000045800000UL;
    __asm__ volatile("" : : "r"(k));
    VU0_LQC2(6, 0x0, a);
    VU0_LQC2(8, 0x0, b);
    VU0_LQC2(9, 0x0, c);
    VU0_QMTC2_NI(7, k);
    VU0_CTC2_NI_ZERO(16);
    VU0_OP("vsub.xyw $vf5, $vf6, $vf4");
    VU0_OP("vsub.xy $vf5, $vf7, $vf6");
    VU0_OP("vsub.xyw $vf5, $vf8, $vf4");
    VU0_OP("vsub.xy $vf5, $vf7, $vf8");
    VU0_OP("vsub.xyw $vf5, $vf9, $vf4");
    VU0_OP("vsub.xy $vf5, $vf7, $vf9");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_CFC2_NI(r, 16);
    return r & 0xC0;
}

int func_002DDA58(const void *lower, const void *upper, const void *matrix, const void *vertices, int count)
{
    register int zero __asm__("$0"); /* DEBT(REG): zero in $0 holds the architectural zero used by the counted loop branch. */
    register int flags __asm__("$2"); /* DEBT(REG): flags in $2 holds the vector-unit status word read for the clip test. */

    VU0_LQC2(8, 0, vertices);
    VU0_LQC2(4, 0, matrix);
    VU0_LQC2(5, 0x10, matrix);
    VU0_LQC2(6, 0x20, matrix);
    VU0_LQC2(7, 0x30, matrix);
    VU0_LQC2(9, 0, lower);
    VU0_LQC2(10, 0, upper);
    VU0_LQC2(11, 0, lower);
    VU0_LQC2(12, 0, upper);
    __asm__ volatile("" : "=r"(zero)); /* DEBT(FAKE): Model the implicit value of zero without emitting a definition. */
    do {
        VU0_OP("vmulax.xyzw ACC, $vf4, $vf8x");
        VU0_OP("vmadday.xyzw ACC, $vf5, $vf8y");
        VU0_OP("vmaddaz.xyzw ACC, $vf6, $vf8z");
        VU0_OP("vmaddw.xyzw $vf8, $vf7, $vf8w");
        VU0_OP("vmulw.xyz $vf11, $vf9, $vf8w");
        VU0_OP("vmulw.xyz $vf12, $vf10, $vf8w");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf11, $vf8, $vf11");
        VU0_OP("vsub.xyw $vf12, $vf12, $vf8");
        VU0_OP("vmove.w $vf11, $vf9");
        VU0_OP("vmove.w $vf12, $vf10");
        VU0_OP("vnop");
        MIPS_ADDI(vertices, 16);
        VU0_LQC2(8, 0, vertices);
        MIPS_ADDI(count, -1);
        VU0_CFC2_NI(flags, 16);
        flags &= 0xC0;
        if (!flags) {
            goto done;
        }
    } while (zero != count);
    MIPS_ADDI0(flags, 1);
done:
    __asm__ volatile("" : "+r"(flags)); /* DEBT(ORDER): Keep flags live here before the return of flags. */
    return flags;
}

extern u_long128 _ffx_D_00566310[2] __asm__("D_00566310");

void func_002DDAE8(void)
{
    register u32 t0 __asm__("$8");

    *(volatile u32 *)0x10003830 = 0;
    *(volatile u32 *)0x10003820 = 0;
    *(volatile u32 *)0x10003810 = 1;
    VU0_CFC2_NI(t0, 28);
    t0 |= 2;
    VU0_CTC2_NI(28, t0);
    SYNC_P();
    *(volatile u_long128 *)0x10004000 = _ffx_D_00566310[0];
    *(volatile u_long128 *)0x10004000 = _ffx_D_00566310[1];
}
