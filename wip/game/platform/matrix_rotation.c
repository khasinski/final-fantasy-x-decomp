#include "common.h"
#include "vu0.h"

extern void func_002DD150(int, int, int, int);

/* The shared trigonometric routine receives its argument in vf6.x and
 * the sign flag in a3. It returns sine and cosine in vf4. */
static inline void rotation_terms(float angle)
{
    /* DEBT(REG): Keep bits in $8 for the MIPS_MFC1 operands. */
    register int bits __asm__("$8");
    int negative = angle < 0.0f;
    if (negative)
        angle = 1.57079632679f + angle;
    else
        angle = 1.57079632679f - angle;
    /* DEBT(FAKE): MIPS_MFC1 explicitly selects the instruction for bits, angle. */
    MIPS_MFC1(bits, angle);
    VU0_QMTC2_NI(6, bits);
    func_002DD150(0, 0, 0, negative);
}

static inline void apply_rotation(u_long128 *dst, const u_long128 *src)
{
    /* DEBT(REG): Keep count in $7 for the MIPS_ADDIU0 operands. */
    register int count __asm__("$7");
    /* DEBT(FAKE): MIPS_ADDIU0 explicitly selects the instruction for count, 4. */
    MIPS_ADDIU0(count, 4);
    do {
        VU0_LQC2(4, 0, src);
        VU0_OP("vmulax.xyzw ACC, $vf6, $vf4x");
        VU0_OP("vmadday.xyzw ACC, $vf7, $vf4y");
        VU0_OP("vmaddaz.xyzw ACC, $vf8, $vf4z");
        VU0_OP("vmaddw.xyzw $vf5, $vf9, $vf4w");
        VU0_SQC2(5, 0, dst);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for count, -1. */
        MIPS_ADDI(count, -1);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for src, 16. */
        MIPS_ADDI(src, 16);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for dst, 16. */
        MIPS_ADDI(dst, 16);
    } while (count != 0);
}

void func_002DD1C8(void *dst, void *src, float angle)
{
    rotation_terms(angle);
    VU0_OP("vmove.xyzw $vf6, $vf5");
    VU0_OP("vmove.xyzw $vf7, $vf5");
    VU0_OP("vmove.xyzw $vf9, $vf0");
    VU0_OP("vsub.xyz $vf9, $vf9, $vf9");
    VU0_OP("vmr32.xyzw $vf8, $vf9");
    VU0_OP("vsub.zw $vf4, $vf4, $vf4");
    VU0_OP("vaddx.y $vf6, $vf5, $vf4x");
    VU0_OP("vaddy.x $vf6, $vf5, $vf4y");
    VU0_OP("vsubx.x $vf7, $vf5, $vf4x");
    VU0_OP("vaddy.y $vf7, $vf5, $vf4y");
    apply_rotation(dst, src);
}

void func_002DD270(void *dst, void *src, float angle)
{
    rotation_terms(angle);
    VU0_OP("vmove.xyzw $vf6, $vf5");
    VU0_OP("vmove.xyzw $vf7, $vf5");
    VU0_OP("vmove.xyzw $vf8, $vf5");
    VU0_OP("vmove.xyzw $vf9, $vf5");
    VU0_OP("vaddw.x $vf6, $vf5, $vf0w");
    VU0_OP("vaddw.w $vf9, $vf5, $vf0w");
    VU0_OP("vsub.zw $vf4, $vf4, $vf4");
    VU0_OP("vaddx.z $vf7, $vf5, $vf4x");
    VU0_OP("vaddy.y $vf7, $vf5, $vf4y");
    VU0_OP("vsubx.y $vf8, $vf5, $vf4x");
    VU0_OP("vaddy.z $vf8, $vf5, $vf4y");
    apply_rotation(dst, src);
}

void func_002DD318(void *dst, void *src, float angle)
{
    rotation_terms(angle);
    VU0_OP("vmove.xyzw $vf6, $vf5");
    VU0_OP("vmove.xyzw $vf7, $vf5");
    VU0_OP("vmove.xyzw $vf8, $vf5");
    VU0_OP("vmove.xyzw $vf9, $vf5");
    VU0_OP("vaddw.y $vf7, $vf5, $vf0w");
    VU0_OP("vaddw.w $vf9, $vf5, $vf0w");
    VU0_OP("vsub.zw $vf4, $vf4, $vf4");
    VU0_OP("vsubx.z $vf6, $vf5, $vf4x");
    VU0_OP("vaddy.x $vf6, $vf5, $vf4y");
    VU0_OP("vaddx.x $vf8, $vf5, $vf4x");
    VU0_OP("vaddy.z $vf8, $vf5, $vf4y");
    apply_rotation(dst, src);
}
