#ifndef FFX_VU0_SG_H
#define FFX_VU0_SG_H

/* VU0/MMI loops of the Sg model library (0x1238B0) over indexed vertices. The tables are found through two globals:
 * D_00580E00 holds the address of the positions and D_00580E04 that of the normals, 16 bytes per entry. */

#include "vu0.h"
#include "ffx/chr_cmd.h"

/* INLINE_ASM: for each of `count` (> 0) index pairs: dst[0] = position[indices[0]], dst[1] = normal[indices[1]], then
 * indices += 2 and dst += 3 quadwords (the third is not written). Advances all three operands. Evidence: trapping addi. */
#if VU0_ASM
#define VU0_SG_COPY_INDEXED(dst, indices, count) \
    __asm__ volatile("lui      $15, %%hi(D_00580E00)\n" \
            "lw       $15, %%lo(D_00580E00)($15)\n" \
            "lui      $24, %%hi(D_00580E04)\n" \
            "lw       $24, %%lo(D_00580E04)($24)\n" \
            "1:\n" \
            "lhu      $8, 0(%1)\n" \
            "sll      $8, $8, 4\n" \
            "addu     $9, $8, $15\n" \
            "lq       $11, 0($9)\n" \
            "lhu      $8, 2(%1)\n" \
            "sll      $8, $8, 4\n" \
            "addu     $9, $8, $24\n" \
            "lq       $10, 0($9)\n" \
            "sq       $11, 0(%0)\n" \
            "sq       $10, 0x10(%0)\n" \
            "addi     %2, %2, -1\n" \
            "addi     %1, %1, 4\n" \
            "addi     %0, %0, 0x30\n" \
            "bne      $0, %2, 1b\n" \
            "nop" \
            : "+r"(dst), "+r"(indices), "+r"(count) \
            : \
            : "$8", "$9", "$10", "$11", "$15", "$24", "memory")
#else
#define VU0_SG_COPY_INDEXED(dst, indices, count) \
    do { \
        u8 *_out = (u8 *)(dst); \
        const Vu0Vec *_pos = (const Vu0Vec *)(uptr)(u32)D_00580E00; \
        const Vu0Vec *_nrm = (const Vu0Vec *)(uptr)(u32)D_00580E04; \
        do { \
            vu0m_copy(_out, &_pos[(indices)[0]]); \
            vu0m_copy(_out + 0x10, &_nrm[(indices)[1]]); \
            (indices) += 2; \
            _out += 0x30; \
        } while (--(count) != 0); \
        (dst) = (void *)_out; \
    } while (0)
#endif

/* INLINE_ASM: for each of `count` (> 0) vertices: p = M * position[*(u16 *)indices] (M in $vf4-$vf7, loaded by the caller),
 * *dst++ = p / p.w as 28.4 fixed point, indices += stride bytes. Advances the first three operands.
 * Evidence: trapping addi, fixed scratch registers. */
#if VU0_ASM
#define VU0_SG_PERSPECTIVE_INDEXED(dst, indices, count, stride) \
    __asm__ volatile("lui      $15, %%hi(D_00580E00)\n" \
            "lw       $15, %%lo(D_00580E00)($15)\n" \
            "1:\n" \
            "lhu      $8, 0(%1)\n" \
            "addu     %1, %1, %3\n" \
            "sll      $8, $8, 4\n" \
            "addu     $9, $8, $15\n" \
            "lqc2     $vf8, 0($9)\n" \
            "vmulax.xyzw ACC, $vf4, $vf8x\n" \
            "vmadday.xyzw ACC, $vf5, $vf8y\n" \
            "vmaddaz.xyzw ACC, $vf6, $vf8z\n" \
            "vmaddw.xyzw $vf12, $vf7, $vf8w\n" \
            "vdiv     Q, $vf0w, $vf12w\n" \
            "vwaitq\n" \
            "vmulq.xyzw $vf12, $vf12, Q\n" \
            "vftoi4.xyzw $vf13, $vf12\n" \
            "sqc2     $vf13, 0(%0)\n" \
            "addi     %0, %0, 0x10\n" \
            "addi     %2, %2, -1\n" \
            "bne      $0, %2, 1b\n" \
            "nop" \
            : "+r"(dst), "+r"(indices), "+r"(count) \
            : "r"(stride) \
            : "$8", "$9", "$15", "memory")
#else
#define VU0_SG_PERSPECTIVE_INDEXED(dst, indices, count, stride) \
    do { \
        const Vu0Vec *_pos = (const Vu0Vec *)(uptr)(u32)D_00580E00; \
        do { \
            Vu0Vec _v = vu0m_load(&_pos[*(const u16 *)(indices)]); \
            _v = vu0m_xform(&vu0_regs.vf[4], _v.f[0], _v.f[1], _v.f[2], _v.f[3]); \
            vu0m_store(dst, vu0m_ftoiv(vu0m_scalev(_v, vu0m_div(1.0f, _v.f[3]), 4), 4, 4)); \
            (indices) += (stride); \
            (dst) = (void *)((u8 *)(dst) + 16); \
        } while (--(count) != 0); \
    } while (0)
#endif

#endif /* FFX_VU0_SG_H */
