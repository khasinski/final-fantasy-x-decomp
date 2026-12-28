/* Korean frame filter. op_filter_frame processes a GS tile in place in groups of four RGBA pixels. */
#ifdef FFX_TARGET_INTL
#include "vu0.h"

/* RGB to luma and two chroma components. The filter keeps Y and alpha. */
float g_OpFilterColorMatrix[4][4] __attribute__((aligned(16))) = {
    {0.299f, -0.1686f,  0.4998f, 0.0f},
    {0.587f, -0.3311f, -0.4185f, 0.0f},
    {0.114f,  0.4997f, -0.0813f, 0.0f},
    {0.0f,    0.0f,     0.0f,    1.0f}
};

/* The companion transform maps luma and chroma back to RGB. */
float g_OpFilterInverseMatrix[4][4] __attribute__((aligned(16))) = {
    {1.0f,    1.0f,     1.0f,   0.0f},
    {0.0f,   -0.3444f,  1.733f, 0.0f},
    {1.4026f,-0.7114f,  0.0f,   0.0f},
    {0.0f,    0.0f,     0.0f,   1.0f}
};

/* Blend each RGB channel towards luma * tint / 128, then scale by brightness. */
void op_filter_color(void *dst, void *src, int count, u32 tint, float blend, float brightness)
{
#if VU0_ASM
    /* DEBT(REG): without $t0 here ee-gcc swaps the matrix with the source pointer. */
    register float (*matrix)[4] __asm__("$8") = g_OpFilterColorMatrix;

    /* VU0 leaf. The first pixel of the next batch is read in the branch delay slot.
     * vf12..15 hold the matrix, vf16..19 the source colours and vf28..31 the output. */
    __asm__ volatile(
        ".set noreorder\n\t"
        "lqc2     $vf12, 0(%3)\n\t"
        "lqc2     $vf13, 16(%3)\n\t"
        "lqc2     $vf14, 32(%3)\n\t"
        "lqc2     $vf15, 48(%3)\n\t"
        "pextlb   $2, $0, %4\n\t"
        "pextlh   $2, $0, $2\n\t"
        "qmtc2.ni $2, $vf20\n\t"
        "vitof0.xyzw $vf20, $vf20\n\t"
        "lui      $2, 0x3c00\n\t"
        "qmtc2.ni $2, $vf31\n\t"
        "vmulx.xyzw $vf20, $vf20, $vf31x\n\t"
        "mfc1     $2, %5\n\t"
        "qmtc2.ni $2, $vf24\n\t"
        "mfc1     $2, %6\n\t"
        "qmtc2.ni $2, $vf21\n\t"
        "lui      $2, 0x437f\n\t"
        "qmtc2.ni $2, $vf22\n"
        "1:\n\t"
        "beqz     %2, 2f\n\t"
        "lw       $2, 0(%1)\n\t"
        "lw       $3, 4(%1)\n\t"
        "lw       $4, 8(%1)\n\t"
        "lw       $5, 12(%1)\n\t"
        "pextlb   $2, $0, $2\n\t"
        "pextlb   $3, $0, $3\n\t"
        "pextlb   $4, $0, $4\n\t"
        "pextlb   $5, $0, $5\n\t"
        "pextlh   $2, $0, $2\n\t"
        "pextlh   $3, $0, $3\n\t"
        "pextlh   $4, $0, $4\n\t"
        "pextlh   $5, $0, $5\n\t"
        "qmtc2.ni $2, $vf16\n\t"
        "qmtc2.ni $3, $vf17\n\t"
        "qmtc2.ni $4, $vf18\n\t"
        "qmtc2.ni $5, $vf19\n\t"
        "vitof0.xyzw $vf16, $vf16\n\t"
        "vitof0.xyzw $vf17, $vf17\n\t"
        "vitof0.xyzw $vf18, $vf18\n\t"
        "vitof0.xyzw $vf19, $vf19\n\t"
        "vmulax.xyzw ACC, $vf12, $vf16x\n\t"
        "vmadday.xyzw ACC, $vf13, $vf16y\n\t"
        "vmaddaz.xyzw ACC, $vf14, $vf16z\n\t"
        "vmaddw.xyzw $vf28, $vf15, $vf16w\n\t"
        "vmulax.xyzw ACC, $vf12, $vf17x\n\t"
        "vmadday.xyzw ACC, $vf13, $vf17y\n\t"
        "vmaddaz.xyzw ACC, $vf14, $vf17z\n\t"
        "vmaddw.xyzw $vf29, $vf15, $vf17w\n\t"
        "vmulax.xyzw ACC, $vf12, $vf18x\n\t"
        "vmadday.xyzw ACC, $vf13, $vf18y\n\t"
        "vmaddaz.xyzw ACC, $vf14, $vf18z\n\t"
        "vmaddw.xyzw $vf30, $vf15, $vf18w\n\t"
        "vmulax.xyzw ACC, $vf12, $vf19x\n\t"
        "vmadday.xyzw ACC, $vf13, $vf19y\n\t"
        "vmaddaz.xyzw ACC, $vf14, $vf19z\n\t"
        "vmaddw.xyzw $vf31, $vf15, $vf19w\n\t"
        /* Broadcast each pixel's luma to RGB. Preserve the transformed alpha. */
        "qmfc2.ni $2, $vf28\n\t"
        "qmfc2.ni $3, $vf29\n\t"
        "qmfc2.ni $4, $vf30\n\t"
        "qmfc2.ni $5, $vf31\n\t"
        "pextlw   $2, $2, $2\n\t"
        "pextlw   $3, $3, $3\n\t"
        "pextlw   $4, $4, $4\n\t"
        "pextlw   $5, $5, $5\n\t"
        "pextlw   $2, $2, $2\n\t"
        "pextlw   $3, $3, $3\n\t"
        "pextlw   $4, $4, $4\n\t"
        "pextlw   $5, $5, $5\n\t"
        "qmtc2.ni $2, $vf8\n\t"
        "qmtc2.ni $3, $vf9\n\t"
        "qmtc2.ni $4, $vf10\n\t"
        "qmtc2.ni $5, $vf11\n\t"
        "vmove.xyz $vf28, $vf8\n\t"
        "vmove.xyz $vf29, $vf9\n\t"
        "vmove.xyz $vf30, $vf10\n\t"
        "vmove.xyz $vf31, $vf11\n\t"
        "vmul.xyz $vf28, $vf28, $vf20\n\t"
        "vmul.xyz $vf29, $vf29, $vf20\n\t"
        "vmul.xyz $vf30, $vf30, $vf20\n\t"
        "vmul.xyz $vf31, $vf31, $vf20\n\t"
        "vsub.xyz $vf28, $vf28, $vf16\n\t"
        "vsub.xyz $vf29, $vf29, $vf17\n\t"
        "vsub.xyz $vf30, $vf30, $vf18\n\t"
        "vsub.xyz $vf31, $vf31, $vf19\n\t"
        "vmulx.xyz $vf28, $vf28, $vf21x\n\t"
        "vmulx.xyz $vf29, $vf29, $vf21x\n\t"
        "vmulx.xyz $vf30, $vf30, $vf21x\n\t"
        "vmulx.xyz $vf31, $vf31, $vf21x\n\t"
        "vadd.xyz $vf28, $vf28, $vf16\n\t"
        "vadd.xyz $vf29, $vf29, $vf17\n\t"
        "vadd.xyz $vf30, $vf30, $vf18\n\t"
        "vadd.xyz $vf31, $vf31, $vf19\n\t"
        "vmulx.xyz $vf28, $vf28, $vf24x\n\t"
        "vmulx.xyz $vf29, $vf29, $vf24x\n\t"
        "vmulx.xyz $vf30, $vf30, $vf24x\n\t"
        "vmulx.xyz $vf31, $vf31, $vf24x\n\t"
        /* Saturate channels, truncate and pack back to RGBA32. */
        "vminix.xyz $vf28, $vf28, $vf22x\n\t"
        "vminix.xyz $vf29, $vf29, $vf22x\n\t"
        "vminix.xyz $vf30, $vf30, $vf22x\n\t"
        "vminix.xyz $vf31, $vf31, $vf22x\n\t"
        "vmaxx.xyz $vf28, $vf28, $vf0x\n\t"
        "vmaxx.xyz $vf29, $vf29, $vf0x\n\t"
        "vmaxx.xyz $vf30, $vf30, $vf0x\n\t"
        "vmaxx.xyz $vf31, $vf31, $vf0x\n\t"
        "vftoi0.xyzw $vf28, $vf28\n\t"
        "vftoi0.xyzw $vf29, $vf29\n\t"
        "vftoi0.xyzw $vf30, $vf30\n\t"
        "vftoi0.xyzw $vf31, $vf31\n\t"
        "qmfc2.ni $2, $vf28\n\t"
        "qmfc2.ni $3, $vf29\n\t"
        "qmfc2.ni $4, $vf30\n\t"
        "qmfc2.ni $5, $vf31\n\t"
        "ppach    $2, $0, $2\n\t"
        "ppach    $3, $0, $3\n\t"
        "ppach    $4, $0, $4\n\t"
        "ppach    $5, $0, $5\n\t"
        "ppacb    $2, $0, $2\n\t"
        "ppacb    $3, $0, $3\n\t"
        "ppacb    $4, $0, $4\n\t"
        "ppacb    $5, $0, $5\n\t"
        "sw       $2, 0(%0)\n\t"
        "sw       $3, 4(%0)\n\t"
        "sw       $4, 8(%0)\n\t"
        "sw       $5, 12(%0)\n\t"
        "addi     %2, %2, -4\n\t"
        "addi     %0, %0, 16\n\t"
        "b        1b\n\t"
        "addi     %1, %1, 16\n"
        "2:\n\t"
        ".set reorder"
        : "+r"(dst), "+r"(src), "+r"(count)
        : "r"(matrix), "r"(tint), "f"(brightness), "f"(blend)
        : "$2", "$3", "$4", "$5", "memory");
#else
    Vu0Vec matrix[4];
    Vu0Vec scale = vu0m_scalev(vu0m_itofv(vu0m_unpack_u8x4(tint), 0, 4), 1.0f / 128.0f, 3);
    int i, k;

    vu0m_load4(matrix, g_OpFilterColorMatrix);
    for (i = 0; i < count; i++) {
        Vu0Vec pixel = vu0m_itofv(vu0m_unpack_u8x4(((u32 *)src)[i]), 0, 4);
        Vu0Vec result = vu0m_xform(matrix, pixel.f[0], pixel.f[1], pixel.f[2], pixel.f[3]);
        float y = result.f[0];

        for (k = 0; k < 3; k++) {
            float delta = y * scale.f[k] - pixel.f[k];
            result.f[k] = (pixel.f[k] + delta * blend) * brightness;
        }
        ((u32 *)dst)[i] = vu0m_pack_color(result);
    }
#endif
}
#endif
