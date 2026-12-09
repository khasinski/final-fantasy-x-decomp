/* tu_334 0x2d0af0-0x2d1d68: low; unk_2D0AF0 (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: misc globals (see w10.h). */
#include "common.h"
#include "vu0.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/w10.h"

#define OP_VECTOR_RECIPROCAL_LENGTH(in, tmp) ({ \
    VU0_OP("vmul.xyz $vf" #tmp ", $vf" #in ", $vf" #in); \
    VU0_OP("vaddy.x $vf" #tmp ", $vf" #tmp ", $vf" #tmp "y"); \
    VU0_OP("vaddz.x $vf" #tmp ", $vf" #tmp ", $vf" #tmp "z"); \
    VU0_OP("vsqrt Q, $vf" #tmp "x"); \
    VU0_OP("vwaitq"); \
    VU0_OP("vaddq.x $vf" #tmp ", $vf0, Q"); \
    VU0_OP("vdiv Q, $vf0w, $vf" #tmp "x"); \
})

#define OP_SCALE_DIRECTION(out, in) ({ \
    VU0_OP("vwaitq"); \
    VU0_OP("vmulq.xyz $vf" #out ", $vf" #in ", Q"); \
})

#define OP_NORMALIZE_DIRECTION(v) do { \
    OP_VECTOR_RECIPROCAL_LENGTH(v, 18); \
    OP_SCALE_DIRECTION(v, v); \
} while (0)

#define OP_TRANSFORM_DIRECTION(out, in) do { \
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf" #in "x"); \
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf" #in "y"); \
    VU0_OP("vmaddz.xyzw $vf" #out ", $vf30, $vf" #in "z"); \
} while (0)

static inline void opTransposeDirections(void)
{
    register u_long128 x __asm__("$2"); /* DEBT(REG): x in $2 holds an input quadword for the packed transpose. */
    register u_long128 y __asm__("$3"); /* DEBT(REG): y in $3 holds an input quadword for the packed transpose. */
    register u_long128 z __asm__("$4"); /* DEBT(REG): z in $4 holds an input quadword for the packed transpose. */
    register u_long128 w __asm__("$5"); /* DEBT(REG): w in $5 holds an input quadword for the packed transpose. */
    register u_long128 lowXY __asm__("$6"); /* DEBT(REG): lowXY in $6 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 highXY __asm__("$7"); /* DEBT(REG): highXY in $7 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 lowZW __asm__("$8"); /* DEBT(REG): lowZW in $8 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 highZW __asm__("$9"); /* DEBT(REG): highZW in $9 holds the interleaved pair of input rows used to assemble the transposed columns. */

    VU0_QMFC2_NI(x, 28);
    VU0_QMFC2_NI(y, 29);
    VU0_QMFC2_NI(z, 30);
    VU0_QMFC2_NI(w, 31);
    MMI_OP3V("pextlw", lowXY, y, x);
    MMI_OP3V("pextuw", highXY, y, x);
    MMI_OP3V("pextlw", lowZW, w, z);
    MMI_OP3V("pextuw", highZW, w, z);
    MMI_OP3V("pcpyld", x, lowZW, lowXY);
    MMI_OP3V("pcpyud", y, lowXY, lowZW);
    MMI_OP3V("pcpyld", z, highZW, highXY);
    MMI_OP3V("pcpyud", w, highXY, highZW);
    VU0_QMTC2_NI(28, x);
    VU0_QMTC2_NI(29, y);
    VU0_QMTC2_NI(30, z);
    VU0_QMTC2_NI(31, w);
}

static inline void opComposeDirections(Vec4 *dst, const Vec4 *rows, const Vec4 *basis,
                                       u32 signBits, int negate)
{
    register u32 sign __asm__("$2") = signBits; /* DEBT(REG): sign in $2 holds the sign mask transferred to the vector unit for direction composition. */
    __asm__ volatile("" : "+r"(sign)); /* DEBT(ORDER): Keep sign live here before VU0_QMTC2_NI. */
    VU0_QMTC2_NI(19, sign);
    VU0_LQC2(28, 0x0, rows);
    VU0_LQC2(29, 0x10, rows);
    VU0_LQC2(30, 0x20, rows);
    VU0_LQC2(31, 0x30, rows);
    VU0_OP("vmulx.xyz $vf28, $vf28, $vf19x");
    VU0_OP("vmulx.xyz $vf29, $vf29, $vf19x");
    VU0_OP("vmulx.xyz $vf30, $vf30, $vf19x");
    VU0_OP("vmulx.xyz $vf31, $vf31, $vf19x");
    OP_NORMALIZE_DIRECTION(28);
    OP_NORMALIZE_DIRECTION(29);
    OP_NORMALIZE_DIRECTION(30);
    OP_NORMALIZE_DIRECTION(31);
    VU0_OP("qmtc2.ni $0, $vf18");
    VU0_OP("vmulw.xyz $vf28, $vf28, $vf28w");
    VU0_OP("vmulw.xyz $vf29, $vf29, $vf29w");
    VU0_OP("vmulw.xyz $vf30, $vf30, $vf30w");
    VU0_OP("vmulw.xyz $vf31, $vf31, $vf31w");
    VU0_OP("vmove.w $vf28, $vf18");
    VU0_OP("vmove.w $vf29, $vf18");
    VU0_OP("vmove.w $vf30, $vf18");
    VU0_OP("vmove.w $vf31, $vf18");
    opTransposeDirections();
    VU0_LQC2(24, 0x0, basis);
    VU0_LQC2(25, 0x10, basis);
    VU0_LQC2(26, 0x20, basis);
    if (negate) {
        VU0_OP("vmove.w $vf24, $vf18");
        VU0_OP("vmove.w $vf25, $vf18");
        VU0_OP("vmove.w $vf26, $vf18");
    }
    OP_NORMALIZE_DIRECTION(24);
    OP_NORMALIZE_DIRECTION(25);
    OP_NORMALIZE_DIRECTION(26);
    if (!negate) {
        VU0_OP("vmove.w $vf24, $vf18");
        VU0_OP("vmove.w $vf25, $vf18");
        VU0_OP("vmove.w $vf26, $vf18");
    }
    OP_TRANSFORM_DIRECTION(20, 24);
    OP_TRANSFORM_DIRECTION(21, 25);
    OP_TRANSFORM_DIRECTION(22, 26);
    VU0_SQC2(20, 0x0, dst);
    VU0_SQC2(21, 0x10, dst);
    VU0_SQC2(22, 0x20, dst);
    VU0_SQC2(31, 0x30, dst);
}

void func_002D0AF0(Vec4 *output, const Vec4 *input, const Vec4 *axes)
{
    register Vec4 *dst __asm__("$13"); /* DEBT(REG): dst in $13 holds the destination address held while composing direction vectors. */
    register const Vec4 *rows __asm__("$12"); /* DEBT(REG): rows in $12 holds the source row addresses for direction composition. */
    register const Vec4 *basis __asm__("$11"); /* DEBT(REG): basis in $11 holds the reference basis used to compose the output directions. */
    register u32 scratch __asm__("$10"); /* DEBT(REG): scratch in $10 holds the scratchpad base used by the direction transform. */
    __asm__ volatile("lui %0, 0x7000" : "=r"(scratch));
    MIPS_MOVE(dst, output);
    MIPS_MOVE(rows, input);
    MIPS_MOVE(basis, axes);
    __asm__ volatile("ori %0, %0, 0x3f00" : "+r"(scratch));
    opComposeDirections(dst, rows, basis, 0xbf800000, 1);
}

void func_002D0CE0(Vec4 *output, const Vec4 *input, const Vec4 *axes)
{
    register Vec4 *dst __asm__("$12"); /* DEBT(REG): dst in $12 holds the destination address held while composing direction vectors. */
    register const Vec4 *rows __asm__("$11"); /* DEBT(REG): rows in $11 holds the source row addresses for direction composition. */
    register const Vec4 *basis __asm__("$10"); /* DEBT(REG): basis in $10 holds the reference basis used to compose the output directions. */
    MIPS_MOVE(dst, output);
    MIPS_MOVE(rows, input);
    MIPS_MOVE(basis, axes);
    opComposeDirections(dst, rows, basis, 0x3f800000, 0);
}

void func_002D0EC8(s32 arg0, s32 arg1, int unused2, s32 arg3)
{
    func_002B7208(arg1, arg0);
    func_002D0AF0((Vec4 *)arg0, (Vec4 *)arg0, (Vec4 *)arg3);
}

void func_002D0F10(W10MultiplierCount *info, int unused, W10MultiplierTable *table)
{
    int remaining = info->count;
    Vec4 *value = table->values;

    if (remaining > 0) {
        do {
            value->w = 1.0f;
            remaining--;
            value->z = 1.0f;
            value->y = 1.0f;
            value->x = 1.0f;
            value++;
        } while (remaining != 0);
    }
}

void func_002D0F50(void) {
}

#include "vu0.h"

/* DEBT(ORDER): empty asm statement that keeps the original statement order */
#define ORD_0F58(x) __asm__ volatile("" : : "r"(x))

void func_002D0F58(u8 *a0, u8 *a1, u8 *a2)
{
    u8 *w = *(u8 **)(a2 + 0x390);
    u8 *w_c0 = w + 0xC0;

    func_002B7208(w + 0x80, w_c0, w + 0x100);
    func_002D0AF0((Vec4 *)(w + 0x40), *(Vec4 **)(a1 + 0x28), *(Vec4 **)(a1 + 0x2C));
    func_002D0AF0((Vec4 *)w_c0, (Vec4 *)w_c0, *(Vec4 **)(a1 + 0x2C));
    {
        /* DEBT(REG): the original is one asm block working in fixed scratch registers */
        register u32 scratch __asm__("$4");
        u32 v0;
        register u32 v1 __asm__("$3");
        register u32 n __asm__("$8");
        register u8 *src __asm__("$9");
        register u8 *dst __asm__("$10");

        scratch = 0x70003F00;
        ORD_0F58(scratch);
        v0 = *(u32 *)(a1 + 0x24);
        VU0_LQC2(20, 0x0, v0);
        VU0_LQC2(21, 0x10, v0);
        VU0_LQC2(22, 0x20, v0);
        VU0_LQC2(23, 0x30, v0);
        VU0_LQC2(24, 0x40, w);
        VU0_LQC2(25, 0x50, w);
        VU0_LQC2(26, 0x60, w);
        VU0_LQC2(27, 0x70, w);
        VU0_LQC2(12, 0x80, w);
        VU0_LQC2(13, 0x90, w);
        VU0_LQC2(14, 0xA0, w);
        VU0_LQC2(15, 0xB0, w);
        VU0_LQC2(16, 0xC0, w);
        VU0_LQC2(17, 0xD0, w);
        VU0_LQC2(18, 0xE0, w);
        VU0_LQC2(19, 0xF0, w);
        v0 = *(volatile u8 *)(a1 + 0x4C);
        v1 = *(volatile u8 *)(a1 + 0x4C);
        MMI_OP3("pextlw", v0, v1, v0);
        v1 = 0x3C000000;
        VU0_QMTC2_NI(11, v0);
        VU0_QMTC2_NI(31, v1);
        VU0_OP("vitof0.xyzw $vf11, $vf11");
        VU0_OP("vmulx.xyzw $vf11, $vf11, $vf31x");
        VU0_OP("vsub.xyzw $vf10, $vf10, $vf10");
        n = *(u16 *)(a0 + 0x14);
        src = *(u8 **)(a1 + 0x3C);
        dst = *(u8 **)(a2 + 0x390);
    loop:
        VU0_LQC2(30, 0x0, src);
        if (n != 0) {
            VU0_OP("vsub.xyz $vf30, $vf0, $vf30");
            VU0_OP("vmove.w $vf30, $vf0");
            VU0_OP("vmulax.xyzw ACC, $vf24, $vf30x");
            VU0_OP("vmadday.xyzw ACC, $vf25, $vf30y");
            VU0_OP("vmaddaz.xyzw ACC, $vf26, $vf30z");
            VU0_OP("vmaddw.xyzw $vf29, $vf27, $vf30w");
            VU0_OP("vmax.xyzw $vf29, $vf29, $vf10");
            VU0_OP("vmulax.xyzw ACC, $vf20, $vf29x");
            VU0_OP("vmadday.xyzw ACC, $vf21, $vf29y");
            VU0_OP("vmaddaz.xyzw ACC, $vf22, $vf29z");
            VU0_OP("vmaddw.xyzw $vf29, $vf23, $vf29w");
            VU0_OP("vmax.xyzw $vf29, $vf29, $vf10");
            VU0_OP("vmulax.xyzw ACC, $vf16, $vf30x");
            VU0_OP("vmadday.xyzw ACC, $vf17, $vf30y");
            VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf30z");
            VU0_OP("vmaddw.xyzw $vf28, $vf19, $vf30w");
            VU0_OP("vmax.xyzw $vf28, $vf28, $vf10");
            VU0_OP("vmulax.xyzw ACC, $vf12, $vf28x");
            VU0_OP("vmadday.xyzw ACC, $vf13, $vf28y");
            VU0_OP("vmaddaz.xyzw ACC, $vf14, $vf28z");
            VU0_OP("vmaddw.xyzw $vf28, $vf15, $vf28w");
            VU0_OP("vmax.xyzw $vf28, $vf28, $vf10");
            VU0_OP("vmuly.xyzw $vf29, $vf29, $vf11y");
            VU0_OP("vmulx.xyzw $vf28, $vf28, $vf11x");
            VU0_OP("vadd.xyzw $vf29, $vf29, $vf28");
            MIPS_ADDI(n, -0x1);
            src += 0x10;
            VU0_SQC2(29, 0x0, dst);
            dst += 0x10;
            goto loop;
        }
        /* DEBT(FAKE): keeps the compiler from moving the epilogue's first load into the loop branch's delay slot
         * (the period assembler puts the lqc2 there, as in the original) */
        ORD_0F58(n);
    }
}
#undef ORD_0F58


#include "vu0.h"

extern u_long128 _func_002D10D8_env[] __asm__("D_00703FA0");

/* DEBT(ORDER): empty asm statements that keep the original instruction order (ORD) and hide a register's value from
 * the optimizer (OPQ); they emit no code */
#define ORD(x) __asm__ volatile("" : : "r"(x))
#define OPQ(x) __asm__ volatile("" : "+r"(x))

void func_002D10D8(u8 *p0, u8 *p1, u8 *p2)
{
    u_long128 unused[16];
    u8 *q1;
    register u8 *q0 __asm__("$19");
    register u8 *q2 __asm__("$18");
    u32 envp;
    /* DEBT(REG): the second half is one asm block in the original, working in fixed registers; every register it
     * names is pinned */
    u64 v0;
    register u64 v1 __asm__("$3");
    u64 a0;
    u32 a1;
    register u32 a2 __asm__("$6");
    register u32 a3 __asm__("$7");
    register u32 t0 __asm__("$8");
    register u32 t1 __asm__("$9");
    register u32 t2 __asm__("$10");
    u32 t3;
    u32 t4;
    register u32 t5 __asm__("$13");
    register u32 t6 __asm__("$14");
    register u32 t7 __asm__("$15");
    register u32 s0 __asm__("$16");
    u32 s1;

    /* DEBT(REG): argument registers; the (non-volatile) empty asm hides the copies from CSE */
    q1 = p1;
    q0 = p0;
    q2 = p2;
    __asm__("" : "+r"(q1), "+r"(q0), "+r"(q2));
    s1 = *(u32 *)(q2 + 0x390);
    s0 = s1 + 0xC0;
    func_002B7208((u8 *)(s1 + 0x80), (u8 *)s0, (u32 *)(s1 + 0x100));
    func_002D0AF0((Vec4 *)s0, (Vec4 *)s0, *(Vec4 **)(q1 + 0x2C));
    envp = (u32)_func_002D10D8_env; OPQ(envp);
    MMI_ASM_LQ(2, 0x10, envp);
    MMI_ASM_SQ(2, 0x280, q2);
    MMI_ASM_LQ(2, 0x40, envp);
    MMI_ASM_SQ(2, 0x290, q2);
    s0 = *(u32 *)(q0 + 0x1C); OPQ(s0);
    s0 = s0 + (u32)q0; OPQ(s0);
    s0 += 0x10; OPQ(s0);
    v0 = *(u8 *)(q1 + 0x4C); OPQ(v0);
    v1 = *(u8 *)(q1 + 0x4D); OPQ(v1);
    a0 = 0xFF; OPQ(a0);
    a0 = a0 << 32; OPQ(a0); /* dsll32 */
    v1 = v1 | a0; OPQ(v1);
    MMI_OP3V("pextlw", v0, v1, v0);
    v1 = (s32)0x3C000000; OPQ(v1);
    VU0_QMTC2_NI(3, v0);
    VU0_QMTC2_NI(31, v1);
    VU0_OP("vitof0.xyzw $vf3, $vf3");
    VU0_OP("vmulx.xy $vf3, $vf3, $vf31x");
    VU0_OP("vsub.xyzw $vf2, $vf2, $vf2");
    v0 = *(s32 *)(q1 + 0x20); OPQ(v0);
    VU0_LQC2(16, 0x0, v0);
    VU0_LQC2(17, 0x10, v0);
    VU0_LQC2(18, 0x20, v0);
    VU0_LQC2(19, 0x30, v0);
    VU0_SQC2(16, 0x240, q2);
    VU0_SQC2(17, 0x250, q2);
    VU0_SQC2(18, 0x260, q2);
    VU0_SQC2(19, 0x270, q2);
    v0 = *(s32 *)(q1 + 0x24); OPQ(v0);
    VU0_LQC2(20, 0x0, v0);
    VU0_LQC2(21, 0x10, v0);
    VU0_LQC2(22, 0x20, v0);
    VU0_LQC2(23, 0x30, v0);
    v0 = *(s32 *)(q1 + 0x28); OPQ(v0);
    VU0_LQC2(24, 0x0, v0);
    VU0_LQC2(25, 0x10, v0);
    VU0_LQC2(26, 0x20, v0);
    VU0_LQC2(27, 0x30, v0);
    v0 = *(s32 *)(q1 + 0x2C); OPQ(v0);
    VU0_LQC2(28, 0x0, v0);
    VU0_LQC2(29, 0x10, v0);
    VU0_LQC2(30, 0x20, v0);
    VU0_LQC2(31, 0x30, v0);
    VU0_LQC2(4, 0x80, s1);
    VU0_LQC2(5, 0x90, s1);
    VU0_LQC2(6, 0xA0, s1);
    VU0_LQC2(7, 0xB0, s1);
    VU0_LQC2(8, 0xC0, s1);
    VU0_LQC2(9, 0xD0, s1);
    VU0_LQC2(10, 0xE0, s1);
    VU0_LQC2(11, 0xF0, s1);
    OP_VECTOR_RECIPROCAL_LENGTH(28, 1);
    OP_SCALE_DIRECTION(12, 28);
    OP_VECTOR_RECIPROCAL_LENGTH(29, 1);
    OP_SCALE_DIRECTION(13, 29);
    OP_VECTOR_RECIPROCAL_LENGTH(30, 1);
    OP_SCALE_DIRECTION(14, 30);
    VU0_SQC2(12, 0x200, q2);
    VU0_SQC2(13, 0x210, q2);
    VU0_SQC2(14, 0x220, q2);
    t3 = *(u16 *)(q0 + 0x12); OPQ(t3);
    t4 = *(u32 *)(q1 + 0x3C); OPQ(t4);
    t5 = *(u32 *)(q2 + 0x390); OPQ(t5);
    t6 = *(u32 *)(q1 + 0x38); OPQ(t6);
    t7 = *(u32 *)(q2 + 0x394); OPQ(t7);
L_002D1288:
    if ((s32)t3 <= 0) {
        goto L_002D14B4;
    }
    MIPS_ADDI(t3, -0x1);
    VU0_LQC2(1, 0x0, t6);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf1z");
    VU0_OP("vmaddw.xyzw $vf1, $vf31, $vf1w");
    VU0_OP("vsub.xyz $vf16, $vf24, $vf1");
    VU0_OP("vsub.xyz $vf17, $vf25, $vf1");
    VU0_OP("vsub.xyz $vf18, $vf26, $vf1");
    VU0_OP("vsub.xyz $vf19, $vf27, $vf1");
    VU0_OP("vmul.xyz $vf12, $vf16, $vf16");
    VU0_OP("vmul.xyz $vf13, $vf17, $vf17");
    VU0_OP("vmul.xyz $vf14, $vf18, $vf18");
    VU0_OP("vmul.xyz $vf15, $vf19, $vf19");
    VU0_OP("vaddy.x $vf12, $vf12, $vf12y");
    VU0_OP("vaddy.x $vf13, $vf13, $vf13y");
    VU0_OP("vaddy.x $vf14, $vf14, $vf14y");
    VU0_OP("vaddy.x $vf15, $vf15, $vf15y");
    VU0_OP("vaddz.x $vf12, $vf12, $vf12z");
    VU0_OP("vaddz.x $vf13, $vf13, $vf13z");
    VU0_OP("vaddz.x $vf14, $vf14, $vf14z");
    VU0_OP("vaddz.x $vf15, $vf15, $vf15z");
    VU0_OP("vdiv Q, $vf0w, $vf12x");
    VU0_OP("vmulw.xyz $vf16, $vf16, $vf24w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf16, $vf16, Q");
    VU0_OP("vdiv Q, $vf0w, $vf13x");
    VU0_OP("vmulw.xyz $vf17, $vf17, $vf25w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf17, $vf17, Q");
    VU0_OP("vdiv Q, $vf0w, $vf14x");
    VU0_OP("vmulw.xyz $vf18, $vf18, $vf26w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf18, $vf18, Q");
    VU0_OP("vdiv Q, $vf0w, $vf15x");
    VU0_OP("vmulw.xyz $vf19, $vf19, $vf27w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf19, $vf19, Q");
    VU0_OP("vmove.w $vf16, $vf2");
    VU0_OP("vmove.w $vf17, $vf2");
    VU0_OP("vmove.w $vf18, $vf2");
    VU0_OP("vmove.w $vf19, $vf2");
    VU0_QMFC2_NI(v0, 16);
    VU0_QMFC2_NI(v1, 17);
    VU0_QMFC2_NI(a0, 18);
    VU0_QMFC2_NI(a1, 19);
    MMI_OP3V("pextlw", a2, v1, v0);
    MMI_OP3V("pextuw", a3, v1, v0);
    MMI_OP3V("pextlw", t0, a1, a0);
    MMI_OP3V("pextuw", t1, a1, a0);
    MMI_OP3V("pcpyld", v0, t0, a2);
    MMI_OP3V("pcpyud", v1, a2, t0);
    MMI_OP3V("pcpyld", a0, t1, a3);
    MMI_OP3V("pcpyud", a1, a3, t1);
    VU0_QMTC2_NI(16, v0);
    VU0_QMTC2_NI(17, v1);
    VU0_QMTC2_NI(18, a0);
    VU0_QMTC2_NI(19, a1);
    VU0_LQC2(1, 0x0, t6);
    VU0_LQC2(12, 0x240, q2);
    VU0_LQC2(13, 0x250, q2);
    VU0_LQC2(14, 0x260, q2);
    VU0_LQC2(15, 0x270, q2);
    VU0_OP("vmulax.xyzw ACC, $vf12, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf13, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf14, $vf1z");
    VU0_OP("vmaddw.xyzw $vf1, $vf15, $vf1w");
    VU0_OP("vdiv Q, $vf0w, $vf1w");
    VU0_LQC2(12, 0x280, q2);
    VU0_OP("vmulx.w $vf14, $vf1, $vf12x");
    VU0_OP("vadd.w $vf14, $vf14, $vf12");
    VU0_OP("vminiw.w $vf14, $vf14, $vf12w");
    VU0_OP("vmaxy.w $vf14, $vf14, $vf12y");
    VU0_OP("vsub.w $vf14, $vf3, $vf14");
    VU0_OP("vmulx.w $vf14, $vf14, $vf3x");
    VU0_OP("vsub.w $vf14, $vf3, $vf14");
    VU0_OP("vftoi4.xyzw $vf14, $vf14");
    VU0_SQC2(14, 0x10, t7);
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf1, $vf1, Q");
    VU0_OP("vmulq.w $vf1, $vf0, Q");
    VU0_SQC2(1, 0x0, t7);
    VU0_LQC2(12, 0x200, q2);
    VU0_LQC2(13, 0x210, q2);
    VU0_LQC2(14, 0x220, q2);
    VU0_OP("vmulax.xyzw ACC, $vf16, $vf12x");
    VU0_OP("vmadday.xyzw ACC, $vf17, $vf12y");
    VU0_OP("vmaddz.xyzw $vf12, $vf18, $vf12z");
    VU0_OP("vmulax.xyzw ACC, $vf16, $vf13x");
    VU0_OP("vmadday.xyzw ACC, $vf17, $vf13y");
    VU0_OP("vmaddz.xyzw $vf13, $vf18, $vf13z");
    VU0_OP("vmulax.xyzw ACC, $vf16, $vf14x");
    VU0_OP("vmadday.xyzw ACC, $vf17, $vf14y");
    VU0_OP("vmaddz.xyzw $vf14, $vf18, $vf14z");
    t2 = *(u16 *)((u8 *)s0 + 0x0); OPQ(t2);
    s0 += 0x2; /* delay slot */
    if (t2 == 0) {
        goto L_002D14A4;
    }
L_002D1414:
    v0 = *(u16 *)((u8 *)s0 + 0x0); OPQ(v0);
    v0 = v0 << 4; OPQ(v0); /* dsll */
    MIPS_ADD(v1, v0, t4);
    VU0_LQC2(1, 0x0, v1);
    VU0_OP("vmove.w $vf1, $vf0");
    VU0_OP("vmulax.xyzw ACC, $vf12, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf13, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf14, $vf1z");
    VU0_OP("vmaddw.xyzw $vf1, $vf11, $vf1w");
    VU0_OP("vmax.xyzw $vf1, $vf1, $vf2");
    VU0_OP("vmulax.xyzw ACC, $vf20, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf21, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf22, $vf1z");
    VU0_OP("vmaddw.xyzw $vf1, $vf23, $vf1w");
    VU0_OP("vmax.xyzw $vf16, $vf1, $vf2");
    VU0_LQC2(1, 0x0, v1);
    VU0_OP("vsub.xyz $vf1, $vf0, $vf1");
    VU0_OP("vmove.w $vf1, $vf0");
    VU0_OP("vmulax.xyzw ACC, $vf8, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf9, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf10, $vf1z");
    VU0_OP("vmaddw.xyzw $vf1, $vf11, $vf1w");
    VU0_OP("vmax.xyzw $vf1, $vf1, $vf2");
    VU0_OP("vmulax.xyzw ACC, $vf4, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf5, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf6, $vf1z");
    VU0_OP("vmaddw.xyzw $vf1, $vf7, $vf1w");
    VU0_OP("vmax.xyzw $vf17, $vf1, $vf2");
    VU0_OP("vmuly.xyzw $vf16, $vf16, $vf3y");
    VU0_OP("vmulx.xyzw $vf17, $vf17, $vf3x");
    VU0_OP("vadd.xyzw $vf1, $vf16, $vf17");
    MIPS_ADD(v0, v0, t5);
    MIPS_ADDI(t2, -0x1);
    VU0_SQC2(1, 0x0, v0);
    s0 += 0x2; /* delay slot */
    if ((s32)t2 > 0) {
        goto L_002D1414;
    }
L_002D14A4:
    /* asm, so that the compiler does not duplicate these two in front of the inner loop */
    MIPS_ASM_ADDIU(t6, 0x10);
    MIPS_ASM_ADDIU(t7, 0x20);
    goto L_002D1288;
L_002D14B4:
    ORD(v0); /* DEBT(FAKE): keeps the epilogue out of the loop branch delay slot */
}
#undef ORD
#undef OPQ


#include "vu0.h"

/* DEBT(ORDER): empty asm statements that keep the original instruction order (ORD) and hide a register's value from
 * the optimizer (OPQ); they emit no code */
#define ORD(x) __asm__ volatile("" : : "r"(x))
#define OPQ(x) __asm__ volatile("" : "+r"(x))

void func_002D14D8(u8 *p0, u8 *p1, u8 *p2)
{
    /* DEBT(REG): the original is one asm block working in fixed registers; every register it names is pinned */
    register u32 v0 __asm__("$2");
    register u32 v1 __asm__("$3");
    u32 a0;
    register u32 a1 __asm__("$5");
    register u64 a2 __asm__("$6");
    register u64 a3 __asm__("$7");
    register u64 t0 __asm__("$8");
    register u32 t1 __asm__("$9");
    register u64 t2 __asm__("$10");
    register u64 t3 __asm__("$11");
    u32 t4;
    register u32 t5 __asm__("$13");
    register u32 t6 __asm__("$14");
    register u32 t7 __asm__("$15");
    register u32 s0 __asm__("$16");
    register u32 s1 __asm__("$17");


    t5 = (u32)p1;
    /* DEBT(REG): the original asm block clobbers the scratch registers, which moves the first argument to $s2 */
    __asm__ volatile("" : : "r"(t5) : "$4", "$5", "$7", "$8", "$9", "$12", "$24", "$25");
    v0 = *(u32 *)((u8 *)t5 + 0x20); OPQ(v0);
    VU0_LQC2(16, 0x0, v0);
    VU0_LQC2(17, 0x10, v0);
    VU0_LQC2(18, 0x20, v0);
    VU0_LQC2(19, 0x30, v0);
    v1 = *(u32 *)((u8 *)t5 + 0x24); OPQ(v1);
    VU0_LQC2(20, 0x0, v1);
    VU0_LQC2(21, 0x10, v1);
    VU0_LQC2(22, 0x20, v1);
    VU0_LQC2(23, 0x30, v1);
    v0 = *(u32 *)((u8 *)t5 + 0x28); OPQ(v0);
    VU0_LQC2(24, 0x0, v0);
    VU0_LQC2(25, 0x10, v0);
    VU0_LQC2(26, 0x20, v0);
    VU0_LQC2(27, 0x30, v0);
    v1 = *(u32 *)((u8 *)t5 + 0x2C); OPQ(v1);
    VU0_LQC2(28, 0x0, v1);
    VU0_LQC2(29, 0x10, v1);
    VU0_LQC2(30, 0x20, v1);
    VU0_LQC2(31, 0x30, v1);
    s1 = *(u32 *)((u8 *)p2 + 0x390); OPQ(s1);
    s0 = *(u32 *)((u8 *)t5 + 0x38); OPQ(s0);
    t7 = *(u32 *)((u8 *)t5 + 0x3C); OPQ(t7);
    t6 = *(u32 *)((u8 *)p2 + 0x394); OPQ(t6);
    OP_VECTOR_RECIPROCAL_LENGTH(28, 1);
    VU0_OP("vsub.xyzw $vf2, $vf0, $vf0");
    OP_SCALE_DIRECTION(12, 28);
    OP_VECTOR_RECIPROCAL_LENGTH(29, 1);
    VU0_OP("vsub.xyzw $vf2, $vf0, $vf0");
    OP_SCALE_DIRECTION(13, 29);
    OP_VECTOR_RECIPROCAL_LENGTH(30, 1);
    VU0_OP("vsub.xyzw $vf2, $vf0, $vf0");
    OP_SCALE_DIRECTION(14, 30);
    v0 = *(u8 *)((u8 *)t5 + 0x4C); OPQ(v0);
    v1 = *(u8 *)((u8 *)t5 + 0x4D); OPQ(v1);
    MMI_OP3V("pextlw", v0, v1, v0);
    v1 = (s32)0x3C000000; OPQ(v1);
    VU0_QMTC2_NI(15, v0);
    VU0_QMTC2_NI(1, v1);
    VU0_OP("vitof0.xyzw $vf15, $vf15");
    VU0_OP("vmulx.xyzw $vf15, $vf15, $vf1x");
    t3 = (s32)0xFFFF0000; OPQ(t3);
    t3 = t3 >> 32; OPQ(t3); /* dsrl32 */
    t2 = 0x1; OPQ(t2);
    t2 = t2 << 32; OPQ(t2); /* dsll32 */
    t4 = *(u16 *)(p0 + 0x12); OPQ(t4);
L_002D15FC:
    if ((s32)t4 <= 0) {
        goto L_002D17D8;
    }
    MIPS_ADDI(t4, -0x1);
    a2 = *(s16 *)((u8 *)s0 + 0x4); OPQ(a2);
    a3 = *(s16 *)((u8 *)s0 + 0x2); OPQ(a3);
    t0 = *(s16 *)((u8 *)s0 + 0x0); OPQ(t0);
    a2 = a2 & t3; OPQ(a2);
    a2 = t2 | a2; OPQ(a2);
    t0 = t0 & t3; OPQ(t0);
    a3 = a3 << 32; OPQ(a3); /* dsll32 */
    a3 = a3 | t0; OPQ(a3);
    MMI_OP3V("pcpyld", a2, a2, a3);
    VU0_QMTC2_NI(1, a2);
    VU0_OP("vitof0.xyzw $vf1, $vf1");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf1z");
    VU0_OP("vmaddw.xyzw $vf2, $vf31, $vf1w");
    VU0_OP("vsub.xyz $vf8, $vf24, $vf2");
    VU0_OP("vsub.xyz $vf9, $vf25, $vf2");
    VU0_OP("vsub.xyz $vf10, $vf26, $vf2");
    VU0_OP("vsub.xyz $vf11, $vf27, $vf2");
    VU0_OP("vmul.xyz $vf4, $vf8, $vf8");
    VU0_OP("vmul.xyz $vf5, $vf9, $vf9");
    VU0_OP("vmul.xyz $vf6, $vf10, $vf10");
    VU0_OP("vmul.xyz $vf7, $vf11, $vf11");
    VU0_OP("vaddy.x $vf4, $vf4, $vf4y");
    VU0_OP("vaddy.x $vf5, $vf5, $vf5y");
    VU0_OP("vaddy.x $vf6, $vf6, $vf6y");
    VU0_OP("vaddy.x $vf7, $vf7, $vf7y");
    VU0_OP("vaddz.x $vf4, $vf4, $vf4z");
    VU0_OP("vaddz.x $vf5, $vf5, $vf5z");
    VU0_OP("vaddz.x $vf6, $vf6, $vf6z");
    VU0_OP("vaddz.x $vf7, $vf7, $vf7z");
    VU0_OP("vsub.xyzw $vf3, $vf3, $vf3");
    VU0_OP("vdiv Q, $vf0w, $vf4x");
    VU0_OP("vmulw.xyz $vf8, $vf8, $vf24w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf8, $vf8, Q");
    VU0_OP("vdiv Q, $vf0w, $vf5x");
    VU0_OP("vmulw.xyz $vf9, $vf9, $vf25w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf9, $vf9, Q");
    VU0_OP("vdiv Q, $vf0w, $vf6x");
    VU0_OP("vmulw.xyz $vf10, $vf10, $vf26w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf10, $vf10, Q");
    VU0_OP("vdiv Q, $vf0w, $vf7x");
    VU0_OP("vmulw.xyz $vf11, $vf11, $vf27w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf11, $vf11, Q");
    VU0_OP("vmove.w $vf8, $vf3");
    VU0_OP("vmove.w $vf9, $vf3");
    VU0_OP("vmove.w $vf10, $vf3");
    VU0_OP("vmove.w $vf11, $vf3");
    VU0_QMFC2_NI(v0, 8);
    VU0_QMFC2_NI(v1, 9);
    VU0_QMFC2_NI(a0, 10);
    VU0_QMFC2_NI(a1, 11);
    MMI_OP3V("pextlw", a2, v1, v0);
    MMI_OP3V("pextuw", a3, v1, v0);
    MMI_OP3V("pextlw", t0, a1, a0);
    MMI_OP3V("pextuw", t1, a1, a0);
    MMI_OP3V("pcpyld", v0, t0, a2);
    MMI_OP3V("pcpyud", v1, a2, t0);
    MMI_OP3V("pcpyld", a0, t1, a3);
    MMI_OP3V("pcpyud", a1, a3, t1);
    VU0_QMTC2_NI(8, v0);
    VU0_QMTC2_NI(9, v1);
    VU0_QMTC2_NI(10, a0);
    VU0_QMTC2_NI(11, a1);
    VU0_OP("vmulax.xyzw ACC, $vf8, $vf12x");
    VU0_OP("vmadday.xyzw ACC, $vf9, $vf12y");
    VU0_OP("vmaddz.xyzw $vf4, $vf10, $vf12z");
    VU0_OP("vmulax.xyzw ACC, $vf8, $vf13x");
    VU0_OP("vmadday.xyzw ACC, $vf9, $vf13y");
    VU0_OP("vmaddz.xyzw $vf5, $vf10, $vf13z");
    VU0_OP("vmulax.xyzw ACC, $vf8, $vf14x");
    VU0_OP("vmadday.xyzw ACC, $vf9, $vf14y");
    VU0_OP("vmaddz.xyzw $vf6, $vf10, $vf14z");
    VU0_OP("vmulax.xyzw ACC, $vf16, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf17, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf1z");
    VU0_OP("vmaddw.xyzw $vf2, $vf19, $vf1w");
    VU0_OP("vdiv Q, $vf0w, $vf2w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf2, $vf2, Q");
    VU0_OP("vmulq.w $vf2, $vf0, Q");
    VU0_SQC2(2, 0x0, t6);
    a2 = *(s16 *)((u8 *)t7 + 0x4); OPQ(a2);
    a3 = *(s16 *)((u8 *)t7 + 0x2); OPQ(a3);
    t0 = *(s16 *)((u8 *)t7 + 0x0); OPQ(t0);
    a2 = a2 & t3; OPQ(a2);
    a2 = t2 | a2; OPQ(a2);
    t0 = t0 & t3; OPQ(t0);
    a3 = a3 << 32; OPQ(a3); /* dsll32 */
    a3 = a3 | t0; OPQ(a3);
    MMI_OP3V("pcpyld", a2, a2, a3);
    VU0_QMTC2_NI(1, a2);
    VU0_OP("vitof12.xyzw $vf1, $vf1");
    VU0_OP("vsub.xyzw $vf3, $vf3, $vf3");
    VU0_OP("vmulax.xyzw ACC, $vf4, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf5, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf6, $vf1z");
    VU0_OP("vmaddw.xyzw $vf1, $vf11, $vf1w");
    VU0_OP("vmax.xyzw $vf1, $vf1, $vf3");
    VU0_OP("vmulax.xyzw ACC, $vf20, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf21, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf22, $vf1z");
    VU0_OP("vmaddw.xyzw $vf1, $vf23, $vf1w");
    VU0_OP("vmax.xyzw $vf1, $vf1, $vf3");
    VU0_OP("vmuly.xyzw $vf1, $vf1, $vf15y");
    VU0_OP("vaddx.xyzw $vf1, $vf1, $vf15x");
    VU0_SQC2(1, 0x0, s1);
    s0 += 0x6; OPQ(s0);
    t6 += 0x10; OPQ(t6);
    t7 += 0x6; OPQ(t7);
    s1 += 0x10; /* delay slot */
    goto L_002D15FC;
L_002D17D8:
    ORD(v0); /* DEBT(FAKE): keeps the epilogue out of the loop branch delay slot */
}
#undef ORD
#undef OPQ


#include "vu0.h"

/* DEBT(ORDER): empty asm statements that keep the original instruction order (ORD) and hide a register's value from
 * the optimizer (OPQ); they emit no code */
#define ORD(x) __asm__ volatile("" : : "r"(x))
#define OPQ(x) __asm__ volatile("" : "+r"(x))

void func_002D17F0(u8 *p0, u8 *p1, u8 *p2)
{
    /* DEBT(REG): the original is one asm block working in fixed registers; every register it names is pinned */
    register u32 v0 __asm__("$2");
    register u32 v1 __asm__("$3");
    u32 a0;
    register u32 a1 __asm__("$5");
    register u32 a2 __asm__("$6");
    register u32 a3 __asm__("$7");
    register u32 t0 __asm__("$8");
    register u32 t1 __asm__("$9");
    register u64 t2 __asm__("$10");
    register u64 t3 __asm__("$11");
    register u32 t4 __asm__("$12");
    register u32 t5 __asm__("$13");
    register u32 t6 __asm__("$14");
    register u32 t7 __asm__("$15");
    register u32 s0 __asm__("$16");
    register u32 s1 __asm__("$17");


    t5 = (u32)p1;
    /* DEBT(REG): the original asm block clobbers the scratch registers, which moves the first argument to $s2 */
    __asm__ volatile("" : : "r"(t5) : "$4", "$5", "$7", "$8", "$9", "$12", "$24", "$25");
    v0 = *(u32 *)((u8 *)t5 + 0x20); OPQ(v0);
    VU0_LQC2(16, 0x0, v0);
    VU0_LQC2(17, 0x10, v0);
    VU0_LQC2(18, 0x20, v0);
    VU0_LQC2(19, 0x30, v0);
    v1 = *(u32 *)((u8 *)t5 + 0x24); OPQ(v1);
    VU0_LQC2(20, 0x0, v1);
    VU0_LQC2(21, 0x10, v1);
    VU0_LQC2(22, 0x20, v1);
    VU0_LQC2(23, 0x30, v1);
    v0 = *(u32 *)((u8 *)t5 + 0x28); OPQ(v0);
    VU0_LQC2(24, 0x0, v0);
    VU0_LQC2(25, 0x10, v0);
    VU0_LQC2(26, 0x20, v0);
    VU0_LQC2(27, 0x30, v0);
    v1 = *(u32 *)((u8 *)t5 + 0x2C); OPQ(v1);
    VU0_LQC2(28, 0x0, v1);
    VU0_LQC2(29, 0x10, v1);
    VU0_LQC2(30, 0x20, v1);
    VU0_LQC2(31, 0x30, v1);
    s1 = *(u32 *)((u8 *)p2 + 0x390); OPQ(s1);
    s0 = *(u32 *)((u8 *)t5 + 0x38); OPQ(s0);
    t7 = *(u32 *)((u8 *)t5 + 0x3C); OPQ(t7);
    t6 = *(u32 *)((u8 *)p2 + 0x394); OPQ(t6);
    OP_VECTOR_RECIPROCAL_LENGTH(28, 1);
    VU0_OP("vsub.xyzw $vf2, $vf0, $vf0");
    OP_SCALE_DIRECTION(12, 28);
    OP_VECTOR_RECIPROCAL_LENGTH(29, 1);
    VU0_OP("vsub.xyzw $vf2, $vf0, $vf0");
    OP_SCALE_DIRECTION(13, 29);
    OP_VECTOR_RECIPROCAL_LENGTH(30, 1);
    VU0_OP("vsub.xyzw $vf2, $vf0, $vf0");
    OP_SCALE_DIRECTION(14, 30);
    v0 = *(u8 *)((u8 *)t5 + 0x4C); OPQ(v0);
    v1 = *(u8 *)((u8 *)t5 + 0x4D); OPQ(v1);
    MMI_OP3V("pextlw", v0, v1, v0);
    v1 = (s32)0x3C000000; OPQ(v1);
    VU0_QMTC2_NI(15, v0);
    VU0_QMTC2_NI(1, v1);
    VU0_OP("vitof0.xyzw $vf15, $vf15");
    VU0_OP("vmulx.xyzw $vf15, $vf15, $vf1x");
    t3 = (s32)0xFFFF0000; OPQ(t3);
    t3 = t3 >> 32; OPQ(t3); /* dsrl32 */
    t2 = 0x1; OPQ(t2);
    t2 = t2 << 32; OPQ(t2); /* dsll32 */
    t4 = *(u16 *)(p0 + 0x12); OPQ(t4);
L_002D1914:
    if ((s32)t4 <= 0) {
        goto L_002D1AA4;
    }
    MIPS_ADDI(t4, -0x1);
    VU0_LQC2(1, 0x0, s0);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf1z");
    VU0_OP("vmaddw.xyzw $vf2, $vf31, $vf1w");
    VU0_OP("vsub.xyz $vf8, $vf24, $vf2");
    VU0_OP("vsub.xyz $vf9, $vf25, $vf2");
    VU0_OP("vsub.xyz $vf10, $vf26, $vf2");
    VU0_OP("vsub.xyz $vf11, $vf27, $vf2");
    VU0_OP("vmul.xyz $vf4, $vf8, $vf8");
    VU0_OP("vmul.xyz $vf5, $vf9, $vf9");
    VU0_OP("vmul.xyz $vf6, $vf10, $vf10");
    VU0_OP("vmul.xyz $vf7, $vf11, $vf11");
    VU0_OP("vaddy.x $vf4, $vf4, $vf4y");
    VU0_OP("vaddy.x $vf5, $vf5, $vf5y");
    VU0_OP("vaddy.x $vf6, $vf6, $vf6y");
    VU0_OP("vaddy.x $vf7, $vf7, $vf7y");
    VU0_OP("vaddz.x $vf4, $vf4, $vf4z");
    VU0_OP("vaddz.x $vf5, $vf5, $vf5z");
    VU0_OP("vaddz.x $vf6, $vf6, $vf6z");
    VU0_OP("vaddz.x $vf7, $vf7, $vf7z");
    VU0_OP("vsub.xyzw $vf3, $vf3, $vf3");
    VU0_OP("vdiv Q, $vf0w, $vf4x");
    VU0_OP("vmulw.xyz $vf8, $vf8, $vf24w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf8, $vf8, Q");
    VU0_OP("vdiv Q, $vf0w, $vf5x");
    VU0_OP("vmulw.xyz $vf9, $vf9, $vf25w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf9, $vf9, Q");
    VU0_OP("vdiv Q, $vf0w, $vf6x");
    VU0_OP("vmulw.xyz $vf10, $vf10, $vf26w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf10, $vf10, Q");
    VU0_OP("vdiv Q, $vf0w, $vf7x");
    VU0_OP("vmulw.xyz $vf11, $vf11, $vf27w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf11, $vf11, Q");
    VU0_OP("vmove.w $vf8, $vf3");
    VU0_OP("vmove.w $vf9, $vf3");
    VU0_OP("vmove.w $vf10, $vf3");
    VU0_OP("vmove.w $vf11, $vf3");
    VU0_QMFC2_NI(v0, 8);
    VU0_QMFC2_NI(v1, 9);
    VU0_QMFC2_NI(a0, 10);
    VU0_QMFC2_NI(a1, 11);
    MMI_OP3V("pextlw", a2, v1, v0);
    MMI_OP3V("pextuw", a3, v1, v0);
    MMI_OP3V("pextlw", t0, a1, a0);
    MMI_OP3V("pextuw", t1, a1, a0);
    MMI_OP3V("pcpyld", v0, t0, a2);
    MMI_OP3V("pcpyud", v1, a2, t0);
    MMI_OP3V("pcpyld", a0, t1, a3);
    MMI_OP3V("pcpyud", a1, a3, t1);
    VU0_QMTC2_NI(8, v0);
    VU0_QMTC2_NI(9, v1);
    VU0_QMTC2_NI(10, a0);
    VU0_QMTC2_NI(11, a1);
    VU0_OP("vmulax.xyzw ACC, $vf8, $vf12x");
    VU0_OP("vmadday.xyzw ACC, $vf9, $vf12y");
    VU0_OP("vmaddz.xyzw $vf4, $vf10, $vf12z");
    VU0_OP("vmulax.xyzw ACC, $vf8, $vf13x");
    VU0_OP("vmadday.xyzw ACC, $vf9, $vf13y");
    VU0_OP("vmaddz.xyzw $vf5, $vf10, $vf13z");
    VU0_OP("vmulax.xyzw ACC, $vf8, $vf14x");
    VU0_OP("vmadday.xyzw ACC, $vf9, $vf14y");
    VU0_OP("vmaddz.xyzw $vf6, $vf10, $vf14z");
    VU0_OP("vmulax.xyzw ACC, $vf16, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf17, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf1z");
    VU0_OP("vmaddw.xyzw $vf2, $vf19, $vf1w");
    VU0_OP("vdiv Q, $vf0w, $vf2w");
    VU0_OP("vwaitq ");
    VU0_OP("vmulq.xyz $vf2, $vf2, Q");
    VU0_OP("vmulq.w $vf2, $vf0, Q");
    VU0_SQC2(2, 0x0, t6);
    VU0_LQC2(1, 0x0, t7);
    VU0_OP("vmove.w $vf1, $vf0");
    VU0_OP("vsub.xyzw $vf3, $vf3, $vf3");
    VU0_OP("vmulax.xyzw ACC, $vf4, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf5, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf6, $vf1z");
    VU0_OP("vmaddw.xyzw $vf1, $vf11, $vf1w");
    VU0_OP("vmax.xyzw $vf1, $vf1, $vf3");
    VU0_OP("vmulax.xyzw ACC, $vf20, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf21, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf22, $vf1z");
    VU0_OP("vmaddw.xyzw $vf1, $vf23, $vf1w");
    VU0_OP("vmax.xyzw $vf1, $vf1, $vf3");
    VU0_OP("vmuly.xyzw $vf1, $vf1, $vf15y");
    VU0_OP("vaddx.xyzw $vf1, $vf1, $vf15x");
    VU0_SQC2(1, 0x0, s1);
    s0 += 0x10; OPQ(s0);
    t6 += 0x10; OPQ(t6);
    t7 += 0x10; OPQ(t7);
    s1 += 0x10; /* delay slot */
    goto L_002D1914;
L_002D1AA4:
    ORD(v0); /* DEBT(FAKE): keeps the epilogue out of the loop branch delay slot */
}
#undef ORD
#undef OPQ


#include "vu0.h"

void func_002DCEC8(void *a, void *b);
void op_unit_m_scale(void *m, float a);
void func_002B56D8(void *a, void *b, void *c);

/* DEBT(ORDER): empty asm statements that keep the original instruction order (ORD) and hide a register's value from
 * the optimizer (OPQ); they emit no code */
#define ORD(x) __asm__ volatile("" : : "r"(x))
#define OPQ(x) __asm__ volatile("" : "+r"(x))

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for explicit nop padding. */
void func_002D1AB8(u8 *p0, u8 *p1, u8 *p2, u8 *p3, int p4, u32 p5, u32 p6)
{
    /* DEBT(REG): the second half is one asm block in the original, working in fixed registers; every register it
     * names is pinned */
    register int zero __asm__("$0");
    u64 v0;
    register u64 v1 __asm__("$3");
    register u32 a0 __asm__("$4");
    register u32 t0 __asm__("$8");
    register u32 t1 __asm__("$9");
    register u32 t2 __asm__("$10");
    register u32 t3 __asm__("$11");
    register u32 t4 __asm__("$12");
    register u32 t5 __asm__("$13");
    register u32 t6 __asm__("$14");
    register u32 t7 __asm__("$15");
    register u32 s0 __asm__("$16");
    register u32 s1 __asm__("$17");
    float f;

    {
        /* DEBT(REG)/DEBT(ORDER): the second argument is loaded first and the matrix pointer is formed last (in the
         * delay slot); the empty asm statements keep that order and the prologue order */
        void *a1;
        __asm__ volatile("");
        a1 = *(void **)(p1 + 0x2C);
        s0 = (u32)p3 + 0x40;
        func_002DCEC8(p3, a1);
    }
    func_002DCEC8(p3 + 0x10, *(u8 **)(p1 + 0x2C) + 0x10);
    func_002DCEC8(p3 + 0x20, *(u8 **)(p1 + 0x2C) + 0x20);
    op_unit_m_scale((void *)s0, (float)p4 * 0.000244140625f);
    func_002B56D8((void *)s0, p3, (void *)s0);
    __asm__ volatile(""); /* DEBT(ORDER): the copy below stays after the calls */
    /* DEBT(REG): the asm block of the original works on its own copy of these arguments */
    s1 = (u32)p3;
    f = 1048576.0f;
    __asm__ volatile("" : "+f"(f));
    s0 = 0x70003F00; OPQ(s0);
    *(float *)((u8 *)s1 + 0x70) = f;
    *(float *)((u8 *)s1 + 0x74) = f;
    /* DEBT(FAKE): keep the unused third argument in a register (it is an input of the original asm block) and
     * steer the allocation order of the fifth */
    VU0_LQC2(28, 0x0, s1);
    VU0_LQC2(29, 0x10, s1);
    VU0_LQC2(30, 0x20, s1);
    VU0_LQC2(31, 0x30, s1);
    VU0_LQC2(24, 0x40, s1);
    VU0_LQC2(25, 0x50, s1);
    VU0_LQC2(26, 0x60, s1);
    VU0_LQC2(27, 0x70, s1);
    v0 = (s32)0x40400000; OPQ(v0);
    v1 = (s32)0x3F000000; OPQ(v1);
    MMI_OP3V("pextlw", v0, v1, v0);
    VU0_QMTC2_NI(18, v0);
    MMI_OP3V("pextlw", v0, p6, p5);
    VU0_QMTC2_NI(19, v0);
    VU0_OP("vitof0.xyzw $vf19, $vf19");
    MMI_OP3V("pcpyld", t6, p6, p5);
    ORD(p2);
    v0 = 0x1000; OPQ(v0);
    MMI_OP3V("pextlw", v0, v0, v0);
    MMI_OP3V("pextlw", v0, v0, v0);
    MMI_IN2V("pdivw", v0, t6);
    MMI_OUT1V("pmflo", t7);
    t1 = *(u32 *)(p1 + 0x38); OPQ(t1);
    t3 = *(u32 *)(p1 + 0x3C); OPQ(t3);
    t4 = *(u32 *)(p0 + 0x1C); OPQ(t4);
    if (t4 == 0) {
        goto L_002D1C9C;
    }
    MIPS_ADD(t4, t4, p0);
    t4 += 0x10; OPQ(t4);
    t0 = *(u16 *)(p0 + 0x12); OPQ(t0);
L_002D1BE4:
    if ((s32)t0 <= 0) {
        goto L_002D1D38;
    }
    MIPS_ADDI(t0, -0x1);
    VU0_LQC2(1, 0x0, t1);
    VU0_OP("vmulax.xyzw ACC, $vf24, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf25, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf26, $vf1z");
    VU0_OP("vmaddw.xyzw $vf1, $vf0, $vf1w");
    VU0_OP("vftoi0.xyzw $vf1, $vf1");
    VU0_QMFC2_NI(v0, 1);
    MMI_OP2V("prot3w", v1, v0);
    v0 = v0 << 32; OPQ(v0); /* dsll32 */
    v1 = v1 << 32; OPQ(v1); /* dsll32 */
    v0 = (s64)v0 >> 32; OPQ(v0); /* dsra32 */
    v1 = (s64)v1 >> 32; OPQ(v1); /* dsra32 */
    MMI_OP3V("pcpyld", v0, v1, v0);
    MMI_IN2V("pdivw", v0, t6);
    MMI_OUT1V("pmfhi", t5);
    MMI_OP3V("pmultw", t5, t5, t7);
    MMI_OUT1V("pmflo", t5);
    MMI_OP2V("pexcw", t5, t5);
    t2 = *(u16 *)((u8 *)t4 + 0x0); OPQ(t2);
    t4 += 0x2; /* delay slot */
    if (t2 == 0) {
        goto L_002D1C90;
    }
L_002D1C44:
    v0 = *(u16 *)((u8 *)t4 + 0x0); OPQ(v0);
    v0 = v0 << 4; OPQ(v0); /* dsll */
    MIPS_ADD(v1, v0, t3);
    VU0_LQC2(1, 0x0, v1);
    VU0_OP("vmove.w $vf1, $vf0");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf1z");
    VU0_OP("vmaddw.xyzw $vf17, $vf0, $vf1w");
    VU0_OP("vaddx.xy $vf17, $vf17, $vf18x");
    VU0_OP("vmuly.xy $vf17, $vf17, $vf18y");
    VU0_OP("vftoi12.xyzw $vf17, $vf17");
    VU0_QMFC2_NI(a0, 17);
    MMI_OP3V("paddw", a0, a0, t5);
    MIPS_ADD(v0, v0, s1);
    MIPS_ADDI(t2, -0x1);
    MMI_ASM_SQ(4, 0x0, v0);
    t4 += 0x2; /* delay slot */
    if ((s32)t2 > 0) {
        goto L_002D1C44;
    }
L_002D1C90:
    /* asm, so that the compiler does not duplicate it in front of the inner loop */
    MIPS_ASM_ADDIU(t1, 0x10);
    goto L_002D1BE4;
L_002D1C9C:
    ORD(t4); /* DEBT(FAKE): keeps the load below out of the delay slot of the branch to here */
    t0 = *(u16 *)(p0 + 0x12); OPQ(t0);
L_002D1CA0:
    if ((s32)t0 <= 0) {
        goto L_002D1D38;
    }
    MIPS_ADDI(t0, -0x1);
    VU0_LQC2(1, 0x0, t1);
    VU0_OP("vmulax.xyzw ACC, $vf24, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf25, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf26, $vf1z");
    VU0_OP("vmaddw.xyzw $vf1, $vf0, $vf1w");
    VU0_OP("vftoi0.xyzw $vf1, $vf1");
    VU0_QMFC2_NI(v0, 1);
    MMI_OP2V("prot3w", v1, v0);
    v0 = v0 << 32; OPQ(v0); /* dsll32 */
    v1 = v1 << 32; OPQ(v1); /* dsll32 */
    v0 = (s64)v0 >> 32; OPQ(v0); /* dsra32 */
    v1 = (s64)v1 >> 32; OPQ(v1); /* dsra32 */
    MMI_OP3V("pcpyld", v0, v1, v0);
    MMI_IN2V("pdivw", v0, t6);
    MMI_OUT1V("pmfhi", t5);
    MMI_OP3V("pmultw", t5, t5, t7);
    MMI_OUT1V("pmflo", t5);
    MMI_OP2V("pexcw", t5, t5);
    VU0_LQC2(1, 0x0, t3);
    VU0_OP("vmove.w $vf1, $vf0");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf1x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf1y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf1z");
    VU0_OP("vmaddw.xyzw $vf17, $vf0, $vf1w");
    VU0_OP("vaddx.xy $vf17, $vf17, $vf18x");
    VU0_OP("vmuly.xy $vf17, $vf17, $vf18y");
    VU0_OP("vftoi12.xyzw $vf17, $vf17");
    VU0_QMFC2_NI(a0, 17);
    MMI_OP3V("paddw", a0, a0, t5);
    MMI_ASM_SQ(4, 0x0, s1);
    s1 += 0x10; OPQ(s1);
    t1 += 0x10; OPQ(t1);
    t3 += 0x10; /* delay slot */
    /* DEBT(FAKE): the original has an unreachable nop after this loop's closing `b`; branching on $zero == 0 gives
     * the same `beq $0, $0` encoding and keeps the nop reachable for the compiler */
    if (zero == 0) {
        goto L_002D1CA0;
    }
    MIPS_NOP();
L_002D1D38:
    ORD(v0); /* DEBT(FAKE): keeps the epilogue out of the loop branch delay slots */
}
#undef ORD
#undef OPQ

