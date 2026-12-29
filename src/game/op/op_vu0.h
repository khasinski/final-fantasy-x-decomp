#ifndef FFX_OP_VU0_H
#define FFX_OP_VU0_H

/* VU0, MMI and hardware helpers of the effect code in src/game/op: the asm that matches the original and the same
 * operation in C. The general ones are in vu0.h. */
#include "vu0.h"
#include "ffx/dma_channel.h"
#include "ffx/op_trail.h"
#include "ffx/varargs.h"

/* INLINE_ASM: Start the GIF DMA channel in chain mode at the scratchpad packet buf + 0x100.
 * Evidence: a dead `li $3, 4` (unused channel mask), impossible from C at -O2, and fixed registers in every copy. */
#if VU0_ASM
#define OP_GIF_DMA_KICK(buf) \
    __asm__ volatile( \
        "lui   $5, 0x8000\n\t" \
        "ori   $5, $5, 0x100\n\t" \
        "addu  $5, %0, $5\n\t" \
        "lui   $2, 0x1000\n\t" \
        "ori   $2, $2, 0x8000\n\t" \
        "li    $3, 4\n\t" \
        "li    $4, 0x105\n\t" \
        "sw    $0, 0x2020($2)\n\t" \
        "sw    $5, 0x2030($2)\n\t" \
        "sw    $4, 0x2000($2)" \
        : : "r"(buf) : "$2", "$3", "$4", "$5", "memory")
#else
#define OP_GIF_DMA_KICK(buf) \
    (DMA_GIF_CHANNEL->qwc = 0, DMA_GIF_CHANNEL->tadr = DMA_SCRATCHPAD_ADDR((u8 *)(buf) + 0x100), \
     DMA_GIF_CHANNEL->chcr.word = DMA_CHCR_SEND_CHAIN)
#endif

/* One step of filling four parallel tables with the quadword q: stores it at all four pointers and advances
 * them. One statement: the two nops before the branch of the original loops are the compiler's padding of a short loop, which
 * counts a statement as one instruction. */
#if VU0_ASM
#define OP_FILL4(q, a, b, c, d) \
    __asm__ volatile("sq %4, 0(%0)\n\tsq %4, 0(%1)\n\tsq %4, 0(%2)\n\tsq %4, 0(%3)\n\t" \
                     "addi %0, %0, 0x10\n\taddi %1, %1, 0x10\n\taddi %2, %2, 0x10\n\taddi %3, %3, 0x10" \
                     : "+r"(a), "+r"(b), "+r"(c), "+r"(d) : "r"(q) : "memory")
#else
#define OP_FILL4(q, a, b, c, d) \
    (*(u_long128 *)(a) = *(u_long128 *)(b) = *(u_long128 *)(c) = *(u_long128 *)(d) = (q), \
     (a) += 0x10, (b) += 0x10, (c) += 0x10, (d) += 0x10)
#endif

/* ---- colours ---- */

#if !VU0_ASM
/* the four floats at color, limited to 0..255, as an RGBA word */
static inline u32 vu0m_pack_rgba(const void *color)
{
    Vu0Vec v = vu0m_ftoiv(vu0m_clampv(vu0m_load(color), 0.0f, 255.0f, 4), 0, 4);

    return v.u[0] | v.u[1] << 8 | v.u[2] << 16 | v.u[3] << 24;
}
#endif

/* dst[i] = byte i of rgba / 128 */
static inline void op_rgba_to_shade(float *dst, int rgba)
{
#if VU0_ASM
    __asm__ volatile("pextlb   $2, $0, %1\n\t"
                     "pextlh   $2, $0, $2\n\t"
                     "qmtc2.ni $2, $vf31\n\t"
                     "vitof0.xyzw $vf31, $vf31\n\t"
                     "sqc2     $vf31, 0(%0)\n\t"
                     "lui      $2, 0x437f\n\t"
                     "lui      $3, 0x3c00\n\t"
                     "ctc2.ni  $2, $vi21\n\t"
                     "qmtc2.ni $3, $vf29\n\t"
                     "lqc2     $vf31, 0(%0)\n\t"
                     "vmulx.xyzw $vf31, $vf31, $vf29x\n\t"
                     "vsub.xyzw $vf30, $vf0, $vf0\n\t"
                     "vminii.xyzw $vf31, $vf31, I\n\t"
                     "vmax.xyzw $vf31, $vf31, $vf30\n\t"
                     "sqc2     $vf31, 0(%0)"
                     : : "r"(dst), "r"(rgba) : "$2", "$3", "memory");
#else
    int i;

    for (i = 0; i < 4; i++) {
        dst[i] = (float)((u32)rgba >> (i * 8) & 0xFF) / 128.0f;
    }
#endif
}

/* dst.xyz = the two colour factors of a character multiplied, 1.0 for 0x80 * 0x80; dst.w = alpha byte of the first */
static inline void op_status_shade(float *dst, const OpCharacterStatus *status)
{
#if VU0_ASM
    __asm__ volatile("lw       $2, 0x10(%1)\n\t"
                     "pextlb   $2, $0, $2\n\t"
                     "pextlh   $2, $0, $2\n\t"
                     "qmtc2.ni $2, $vf31\n\t"
                     "vitof0.xyzw $vf31, $vf31\n\t"
                     "lw       $3, 0x18(%1)\n\t"
                     "pextlb   $3, $0, $3\n\t"
                     "pextlh   $3, $0, $3\n\t"
                     "qmtc2.ni $3, $vf30\n\t"
                     "vitof0.xyzw $vf30, $vf30\n\t"
                     "lui      $2, 0x3880\n\t"
                     "qmtc2.ni $2, $vf29\n\t"
                     "vmul.xyz $vf31, $vf30, $vf31\n\t"
                     "vmulx.xyz $vf31, $vf31, $vf29x\n\t"
                     "sqc2     $vf31, 0(%0)"
                     : : "r"(dst), "r"(status) : "$2", "$3", "memory");
#else
    int i;

    for (i = 0; i < 3; i++) {
        dst[i] = (float)(status->primaryRgba >> (i * 8) & 0xFF) * (float)(status->secondaryRgba >> (i * 8) & 0xFF) / 16384.0f;
    }
    dst[3] = (float)(status->primaryRgba >> 24);
#endif
}

/* ---- light fade of opu_ffxlight ---- */

/* light[0] = t->pos - src->pos, light[1] = (src->params[0].xyz * w / 32768, w) with w = src->params[0].w */
static inline void op_light_from_slot(void *light, const ScriptSub *t, const ScriptSub *src)
{
#if VU0_ASM
    __asm__ volatile("lqc2     $vf16, 0x90(%0)\n\t"
                     "lqc2     $vf17, 0x90(%1)\n\t"
                     "vsub.xyzw $vf31, $vf16, $vf17\n\t"
                     "sqc2     $vf31, 0x0(%2)\n\t"
                     "lui      $3, 0x3800\n\t"
                     "qmtc2.ni $3, $vf12\n\t"
                     "lqc2     $vf31, 0x30(%1)\n\t"
                     "vmulw.xyz $vf31, $vf31, $vf31w\n\t"
                     "vmulx.xyz $vf31, $vf31, $vf12x\n\t"
                     "sqc2     $vf31, 0x10(%2)"
                     : : "r"(t), "r"(src), "r"(light) : "$3", "memory");
#else
    Vu0Vec color = vu0m_load(&src->params[0]);

    vu0m_sub(light, t->pos, src->pos, 4);
    vu0m_store((Vu0Vec *)light + 1, vu0m_scalev(vu0m_scalev(color, color.f[3], 3), 1.0f / 32768.0f, 3));
#endif
}

#if !VU0_ASM
static inline Vu0Vec vu0m_blend_light(Vu0Vec v, Vu0Vec base)
{
    v = vu0m_scalev(vu0m_scalev(vu0m_subv(v, base, 4), vu0_regs.vf[13].f[0], 3), vu0_regs.vf[12].f[0], 3);
    v = vu0m_addv(v, base, 3);
    v.f[3] = 1.0f;
    return v;
}
#endif

/* light[0].xyz moves from base[0] towards light[0] by t * scale, w = 1. scale is given as float bits.
 * op_light_blend_color then does the same for the colour light[1], limited to 0..limit; it uses the factors of the
 * direction, which stay in $vf12/$vf13. */
static inline void op_light_blend_direction(void *light, const void *base, float t, u32 scale)
{
#if VU0_ASM
    __asm__ volatile("qmtc2.ni %0, $vf12\n\t"
                     "mfc1     $3, %1\n\t"
                     "qmtc2.ni $3, $vf13\n\t"
                     "lqc2     $vf16, 0x0(%2)\n\t"
                     "lqc2     $vf17, 0x0(%3)\n\t"
                     "vsub.xyzw $vf31, $vf16, $vf17\n\t"
                     "vmulx.xyz $vf31, $vf31, $vf13x\n\t"
                     "vmulx.xyz $vf31, $vf31, $vf12x\n\t"
                     "vadd.xyz $vf31, $vf31, $vf17\n\t"
                     "vmove.w  $vf31, $vf0\n\t"
                     "sqc2     $vf31, 0x0(%2)"
                     : : "r"(scale), "f"(t), "r"(light), "r"(base) : "$3", "memory");
#else
    vu0_regs.vf[12].u[0] = scale;
    vu0_regs.vf[13].f[0] = t;
    vu0m_store(light, vu0m_blend_light(vu0m_load(light), vu0m_load(base)));
#endif
}

static inline void op_light_blend_color(void *light, const void *base, u32 limit)
{
#if VU0_ASM
    __asm__ volatile("ctc2.ni  %0, $vi21\n\t"
                     "vsub.xyzw $vf30, $vf0, $vf0\n\t"
                     "lqc2     $vf16, 0x10(%1)\n\t"
                     "lqc2     $vf17, 0x10(%2)\n\t"
                     "vsub.xyzw $vf31, $vf16, $vf17\n\t"
                     "vmulx.xyz $vf31, $vf31, $vf13x\n\t"
                     "vmulx.xyz $vf31, $vf31, $vf12x\n\t"
                     "vadd.xyz $vf31, $vf31, $vf17\n\t"
                     "vminii.xyzw $vf31, $vf31, I\n\t"
                     "vmax.xyzw $vf31, $vf31, $vf30\n\t"
                     "vmove.w  $vf31, $vf0\n\t"
                     "sqc2     $vf31, 0x10(%1)"
                     : : "r"(limit), "r"(light), "r"(base) : "memory");
#else
    Vu0Vec *color = (Vu0Vec *)light + 1;
    Vu0Vec v = vu0m_blend_light(vu0m_load(color), vu0m_load((const Vu0Vec *)base + 1));

    vu0m_store(color, vu0m_clampv(v, 0.0f, vu0m_float((s32)limit), 3));
#endif
}

/* ---- whole structs of the effect runtime ----
 * The block has the size of the struct on the EE. With 64-bit pointers the structs are larger, so the C versions take the
 * size from the type of the argument.
 *   OPUS_POOL_COPY(d, s)        *d = *s, two OpusPool *. The EE copies the whole 0x100-byte header. $2..$5 are scratch, the
 *                               original keeps all addresses out of them
 *   OPUS_SLOT_CLEAR(sub)        clears a ScriptSub
 *   OPUS_RESET_TASKS(sub)       clears the tasks and waitTicks of a ScriptSub
 *   OP_CHR_STATUS_CLEAR(status) clears an OpCharacterStatus */
#if VU0_ASM
#define OPUS_POOL_COPY(d, s) \
    __asm__ volatile("lq $2, 0x00(%1)\n\tlq $3, 0x10(%1)\n\tlq $4, 0x20(%1)\n\tlq $5, 0x30(%1)\n\t" \
                     "sq $2, 0x00(%0)\n\tsq $3, 0x10(%0)\n\tsq $4, 0x20(%0)\n\tsq $5, 0x30(%0)\n\t" \
                     "lq $2, 0x40(%1)\n\tlq $3, 0x50(%1)\n\tlq $4, 0x60(%1)\n\tlq $5, 0x70(%1)\n\t" \
                     "sq $2, 0x40(%0)\n\tsq $3, 0x50(%0)\n\tsq $4, 0x60(%0)\n\tsq $5, 0x70(%0)\n\t" \
                     "lq $2, 0x80(%1)\n\tlq $3, 0x90(%1)\n\tlq $4, 0xA0(%1)\n\tlq $5, 0xB0(%1)\n\t" \
                     "sq $2, 0x80(%0)\n\tsq $3, 0x90(%0)\n\tsq $4, 0xA0(%0)\n\tsq $5, 0xB0(%0)\n\t" \
                     "lq $2, 0xC0(%1)\n\tlq $3, 0xD0(%1)\n\tlq $4, 0xE0(%1)\n\tlq $5, 0xF0(%1)\n\t" \
                     "sq $2, 0xC0(%0)\n\tsq $3, 0xD0(%0)\n\tsq $4, 0xE0(%0)\n\tsq $5, 0xF0(%0)" \
                     : : "r"(d), "r"(s) : "$2", "$3", "$4", "$5", "memory")
#define OPUS_SLOT_CLEAR(sub) MMI_ZERO_256(sub)
#define OPUS_RESET_TASKS(sub) MMI_ZERO_20(sub)
#define OP_CHR_STATUS_CLEAR(status) MMI_ZERO_32(status)
#else
#define OPUS_POOL_COPY(d, s) __builtin_memcpy(d, s, sizeof(*(d)))
#define OPUS_SLOT_CLEAR(sub) vu0m_zero(sub, sizeof(*(sub)))
#define OPUS_RESET_TASKS(sub) (vu0m_zero((sub)->tasks, sizeof((sub)->tasks)), vu0m_zero((sub)->waitTicks, sizeof((sub)->waitTicks)))
#define OP_CHR_STATUS_CLEAR(status) vu0m_zero(status, sizeof(*(status)))
#endif

/* ---- command slots (opus.c) ----
 * p points at six vectors: position[2], velocity[2], acceleration[2] of a ScriptSub, followed by its pos.
 * $vf20/$vf21 = position, $vf22/$vf23 = velocity, $vf26x = scale of the final position.
 * No "memory" clobber: opu_main_host does not reload ScriptThread.secondPass after them. */
#if VU0_ASM
#define OPUS_MOTION_LOAD_POSITION(p) __asm__ volatile("lqc2 $vf20, 0x0(%0)\n\tlqc2 $vf21, 0x10(%0)" : : "r"(p))
#define OPUS_MOTION_SET_SCALE(bits) __asm__ volatile("qmtc2.ni %0, $vf26" : : "r"(bits))
#define OPUS_MOTION_LOAD_VELOCITY(p) __asm__ volatile("lqc2 $vf22, 0x20(%0)" : : "r"(p))
/* velocity += acceleration, position += velocity, both stored */
#define OPUS_MOTION_INTEGRATE(p) \
    __asm__ volatile("lqc2 $vf23, 0x30(%0)\n\tlqc2 $vf24, 0x40(%0)\n\tlqc2 $vf25, 0x50(%0)\n\t" \
                     "vadd.xyzw $vf22, $vf22, $vf24\n\tvadd.xyzw $vf23, $vf23, $vf25\n\t" \
                     "sqc2 $vf22, 0x20(%0)\n\tsqc2 $vf23, 0x30(%0)\n\t" \
                     "vadd.xyzw $vf20, $vf22, $vf20\n\tvadd.xyzw $vf21, $vf23, $vf21\n\t" \
                     "sqc2 $vf20, 0x0(%0)\n\tsqc2 $vf21, 0x10(%0)" \
                     : : "r"(p))
/* pos = position[1] * scale */
#define OPUS_MOTION_STORE_POS(p) \
    __asm__ volatile("vmulx.xyzw $vf21, $vf21, $vf26x\n\tsqc2 $vf21, 0x60(%0)" : : "r"(p))
#else
#define OPUS_MOTION_LOAD_POSITION(p) \
    (vu0_regs.vf[20] = vu0m_load(p), vu0_regs.vf[21] = vu0m_load((const Vu0Vec *)(p) + 1))
#define OPUS_MOTION_SET_SCALE(bits) (vu0_regs.vf[26].f[0] = VU0M_RAW(bits))
#define OPUS_MOTION_LOAD_VELOCITY(p) (vu0_regs.vf[22] = vu0m_load((const Vu0Vec *)(p) + 2))
static inline void OPUS_MOTION_INTEGRATE(void *p)
{
    Vu0Vec *v = p, *vf = vu0_regs.vf;

    vf[22] = vu0m_addv(vf[22], vu0m_load(&v[4]), 4);
    vf[23] = vu0m_addv(vu0m_load(&v[3]), vu0m_load(&v[5]), 4);
    vf[20] = vu0m_addv(vf[22], vf[20], 4);
    vf[21] = vu0m_addv(vf[23], vf[21], 4);
    vu0m_store(&v[2], vf[22]);
    vu0m_store(&v[3], vf[23]);
    vu0m_store(&v[0], vf[20]);
    vu0m_store(&v[1], vf[21]);
}
#define OPUS_MOTION_STORE_POS(p) \
    vu0m_store((Vu0Vec *)(p) + 6, vu0_regs.vf[21] = vu0m_scalev(vu0_regs.vf[21], vu0_regs.vf[26].f[0], 4))
#endif

/* ---- random numbers (op_scratch.c, opp_vu0.h) ----
 * r = next number of the VU0 generator, in [1, 2). The value is r * 2 - 3 (signed, [-1, 1)) or r - 1 (unsigned, [0, 1)),
 * times range. The generator restarts from the bits of r - 1.8872: 23 bits, the exponent does not matter. */
#if VU0_ASM
#define OP_RAND_SIGNED_INSNS(range) \
    "lui      $3, 0x4000\n\t" \
    "lui      $4, 0x4040\n\t" \
    "lui      $5, 0x3ff1\n\t" \
    "ori      $5, $5, 0x9120\n\t" \
    "vrnext.xyzw $vf31, R\n\t" \
    range \
    "qmtc2.ni $3, $vf29\n\t" \
    "qmtc2.ni $4, $vf28\n\t" \
    "qmtc2.ni $5, $vf27\n\t" \
    "vmul.x   $vf31, $vf31, $vf29\n\t" \
    "vsubx.w  $vf25, $vf31, $vf27x\n\t" \
    "vsub.x   $vf31, $vf31, $vf28\n\t"
#define OP_RAND_UNSIGNED_INSNS(range) \
    "lui      $3, 0x3f80\n\t" \
    "lui      $5, 0x3ff1\n\t" \
    "ori      $5, $5, 0x9120\n\t" \
    "vrnext.xyzw $vf31, R\n\t" \
    range \
    "qmtc2.ni $3, $vf29\n\t" \
    "qmtc2.ni $5, $vf27\n\t" \
    "vsub.x   $vf31, $vf31, $vf29\n\t" \
    "vsubx.w  $vf25, $vf31, $vf27x\n\t"
#define OP_RAND_FLOAT_RESULT_INSNS \
    "vmul.x   $vf31, $vf31, $vf30\n\t" \
    "qmfc2.ni %0, $vf31\n\t" \
    "mtc1     %0, %1\n\t" \
    "vrinit   R, $vf25w"
#define OP_RAND_INT_RESULT_INSNS \
    "vmul.x   $vf30, $vf31, $vf30\n\t" \
    "vftoi0.x $vf30, $vf30\n\t" \
    "qmfc2.ni %0, $vf30\n\t" \
    "vrinit   R, $vf25w"
/* out = random value as a float, or as an int cut towards zero. bits is an integer scratch variable. */
#define OP_RAND_FLOAT(out, bits, range) \
    { \
        union { float f; u32 u; } _range; \
        _range.f = (range); \
        __asm__ volatile(OP_RAND_SIGNED_INSNS("qmtc2.ni %0, $vf30\n\t") : : "r"(_range.u) : "$3", "$4", "$5"); \
        __asm__ volatile(OP_RAND_FLOAT_RESULT_INSNS : "=r"(bits), "=f"(out)); \
    }
#define OP_RAND_FLOAT_POSITIVE(out, bits, range) \
    { \
        union { float f; u32 u; } _range; \
        _range.f = (range); \
        __asm__ volatile(OP_RAND_UNSIGNED_INSNS("qmtc2.ni %0, $vf30\n\t") : : "r"(_range.u) : "$3", "$5"); \
        __asm__ volatile(OP_RAND_FLOAT_RESULT_INSNS : "=r"(bits), "=f"(out)); \
    }
/* The two integer blocks are not volatile although they restart the generator, because only then do the bytes of
 * oppAddRandomScale, opp_anmm_branch_random and opp_anmm_wait_random match: the compiler may join two equal calls in one basic block, so use them once per value.
 * The two shifts widen the 32-bit result to the whole register.
 * DEBT(REG): clobbers beyond the text: $2, and an early clobber the text does not need (op_irandom, opp_anmm_branch_random,
 * oppAddRandomScale) */
#define OP_RAND_INT(out, range) \
    __asm__("qmtc2.ni %1, $vf30\n\t" OP_RAND_SIGNED_INSNS("vitof0.xyzw $vf30, $vf30\n\t") OP_RAND_INT_RESULT_INSNS \
                     "\n\tdsll32   %0, %0, 0\n\tdsra32   %0, %0, 0" \
                     : "=&r"(out) : "r"(range) : "$2", "$3", "$4", "$5")
/* DEBT(REG): clobbers beyond the text: $2, $4, and an early clobber the text does not need (opp_anmm_seq, op_irandom_p,
 * opp_anmm_wait_random) */
#define OP_RAND_INT_POSITIVE(out, range) \
    __asm__("qmtc2.ni %1, $vf30\n\t" OP_RAND_UNSIGNED_INSNS("vitof0.x $vf30, $vf30\n\t") OP_RAND_INT_RESULT_INSNS \
                     : "=&r"(out) : "r"(range) : "$2", "$3", "$4", "$5")
#else
static inline float vu0m_op_rand(int signedRange)
{
    float r = vu0m_rand_next();

    vu0_regs.r = (u32)vu0m_bits(r - vu0m_float(0x3FF19120)) & 0x7FFFFF;
    return signedRange ? r * 2.0f - 3.0f : r - 1.0f;
}
#define OP_RAND_FLOAT(out, bits, range) ((bits) = 0, (out) = vu0m_op_rand(1) * (range))
#define OP_RAND_FLOAT_POSITIVE(out, bits, range) ((bits) = 0, (out) = vu0m_op_rand(0) * (range))
#define OP_RAND_INT(out, range) ((out) = vu0m_ftoi(vu0m_op_rand(1) * (float)(range)))
#define OP_RAND_INT_POSITIVE(out, range) ((out) = vu0m_ftoi(vu0m_op_rand(0) * (float)(range)))
#endif

/* Running length along the points of a trail ring, kept in $vf28x: OP_FIFO_LENGTH_BEGIN clears it, OP_FIFO_LENGTH_ADD
 * adds the distance between the points at the byte offsets from and to and stores the sum in the w of the latter. */
#if VU0_ASM
#define OP_FIFO_LENGTH_BEGIN() __asm__ volatile("vmove.xyzw $vf28, $vf0")
#define OP_FIFO_LENGTH_ADD(points, from, to) \
    __asm__ volatile( \
        "add      $2, %0, %1\n\t" \
        "add      $3, %0, %2\n\t" \
        "lqc2     $vf31, 0($2)\n\t" \
        "lqc2     $vf30, 0($3)\n\t" \
        "vsub.xyz $vf31, $vf31, $vf30\n\t" \
        "vmul.xyz $vf31, $vf31, $vf31\n\t" \
        "vaddy.x  $vf31, $vf31, $vf31y\n\t" \
        "vaddz.x  $vf31, $vf31, $vf31z\n\t" \
        "vsqrt    Q, $vf31x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x  $vf28, $vf28, Q\n\t" \
        "qmfc2.ni $2, $vf28\n\t" \
        "sw       $2, 12($3)" \
        : : "r"(points), "r"(from), "r"(to) : "$2", "$3", "memory")
#else
#define OP_FIFO_LENGTH_BEGIN() (vu0_regs.vf[28].f[0] = 0.0f)
#define OP_FIFO_LENGTH_ADD(points, from, to) \
    (vu0_regs.vf[28].f[0] += vu0m_sqrt(vu0m_dist2((points) + (to), (points) + (from))), \
     ((float *)((points) + (to)))[3] = vu0_regs.vf[28].f[0])
#endif

/* The body of op_num: hands its arguments on to the debug text function of the overlay, if debug text is on.
 * The original passes the argument registers through untouched, which C cannot do. */
#if VU0_ASM
#define OP_NUM_OVERLAY_CALL \
        "addiu $29, $29, -0x10\n\t" \
        "sd $31, 0x0($29)\n\t" \
        "jal func_20673A0\n\t" \
        " nop\n\t" \
        "nop\n\t" \
        "ld $31, 0x0($29)\n\t" \
        "addiu $29, $29, 0x10\n"

#define OP_NUM_FORWARD_SINGLE(fmt) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "nop\n\t" \
        OP_NUM_OVERLAY_CALL \
        ".set reorder" \
        : : : "$2", "memory")
#define OP_NUM_FORWARD(state, fmt) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lb $2, 0x14(%0)\n\t" \
        "bne $0, $2, 1f\n\t" \
        " nop\n\t" \
        "nop\n\t" \
        "lb $2, 0x10(%0)\n\t" \
        "beq $0, $2, 2f\n\t" \
        " nop\n\t" \
        "nop\n" \
        "1:\n\t" \
        OP_NUM_OVERLAY_CALL \
        "2:\n\t" \
        ".set reorder" \
        : : "r"(state) : "$2", "memory")
#else
extern void func_20673A0(const char *fmt, ...);
#define OP_NUM_FORWARD_SINGLE(fmt) \
    do { \
        char _text[0x400]; \
        va_list _ap; \
        va_start(_ap, fmt); \
        __builtin_vsnprintf(_text, sizeof(_text), fmt, _ap); \
        va_end(_ap); \
        func_20673A0("%s", _text); \
    } while (0)
#define OP_NUM_FORWARD(state, fmt) \
    do { \
        if ((state)->primary || (state)->mirror) { \
            OP_NUM_FORWARD_SINGLE(fmt); \
        } \
    } while (0)
#endif

/* ---- vectors (op_math.c) ---- */

/* d.xz = a.xz - b.xz, d.y and d.w are those of b. save keeps $vf30/$vf31 for OP_MIRROR_END. */
#if VU0_ASM
#define OP_MIRROR_BEGIN(d, a, b, save) \
    __asm__ volatile("sqc2 $vf30, 0(%0)\n\tsqc2 $vf31, 0x10(%0)\n\tlqc2 $vf30, 0(%1)\n\tlqc2 $vf31, 0(%2)\n\t" \
                     "vsub.xz $vf31, $vf30, $vf31\n\tsqc2 $vf31, 0(%3)" \
                     : : "r"(save), "r"(a), "r"(b), "r"(d) : "memory")
/* out.xz = a.xz + d.xz, out.y and out.w are those of a */
#define OP_MIRROR_END(out, a, d, save) \
    __asm__ volatile("lqc2 $vf30, 0(%0)\n\tlqc2 $vf31, 0(%1)\n\tvadd.xz $vf30, $vf30, $vf31\n\tsqc2 $vf30, 0(%2)\n\t" \
                     "lqc2 $vf31, 0x10(%3)\n\tlqc2 $vf30, 0(%3)" \
                     : : "r"(a), "r"(d), "r"(out), "r"(save) : "memory")
#else
static inline void OP_MIRROR_BEGIN(void *d, const void *a, const void *b, void *save)
{
    Vu0Vec from = vu0m_load(a), v = vu0m_load(b);

    v.f[0] = from.f[0] - v.f[0];
    v.f[2] = from.f[2] - v.f[2];
    vu0m_store(d, v);
}
static inline void OP_MIRROR_END(void *out, const void *a, const void *d, const void *save)
{
    Vu0Vec v = vu0m_load(a), add = vu0m_load(d);

    v.f[0] += add.f[0];
    v.f[2] += add.f[2];
    vu0m_store(out, v);
}
#endif

/* slanted = 1 if x or z of the vector direction has a bit set, else 0: the direction is not vertical.
 * INLINE_ASM: integer instructions only, but the block is the original's own asm. Evidence: a written `nop` stands behind
 * the beqz although the assembler had already filled its delay slot with the move, and another stands at the target; gcc
 * would fold the 0 + 1 to a constant.
 * DEBT(REG): clobbers beyond the text: $4, $5, $6 (op_vector_m) */
#if VU0_ASM
#define OP_DIRECTION_NOT_VERTICAL(slanted, direction) \
    __asm__ volatile( \
        "lw    $2, %1\n\t" \
        "lw    $3, %2\n\t" \
        "or    $2, $2, $3\n\t" \
        "move  %0, $0\n\t" \
        "beqz  $2, 1f\n\t" \
        "nop\n\t" \
        "addiu %0, %0, 1\n" \
        "1:\n\t" \
        "nop" \
        : "=r"(slanted) : "m"(((u32 *)(direction))[0]), "m"(((u32 *)(direction))[2]) : "$2", "$3", "$4", "$5", "$6")
#else
static inline int vu0m_direction_not_vertical(const void *direction)
{
    u32 w[3];

    __builtin_memcpy(w, direction, sizeof(w));
    return (w[0] | w[2]) != 0;
}
#define OP_DIRECTION_NOT_VERTICAL(slanted, direction) ((slanted) = vu0m_direction_not_vertical(direction))
#endif

/* *(pkt + 0xC0) = q + (1, 1, 0, 0). q holds the texture coordinates (s, t, 1, 0) of a GS packet as a u_long128. */
#if VU0_ASM
#define OP_STORE_ST_PLUS_ONE(pkt, q) \
    __asm__ volatile( \
        "lui       $2, 0x3f80\n\t" \
        "pextlw    $2, $2, $2\n\t" \
        "qmtc2.ni  %0, $vf31\n\t" \
        "qmtc2.ni  $2, $vf30\n\t" \
        "vadd.xyzw $vf31, $vf31, $vf30\n\t" \
        "sqc2      $vf31, 0xC0(%1)" \
        : : "r"(q), "r"(pkt) : "$2", "memory")
#else
#define OP_STORE_ST_PLUS_ONE(pkt, q) \
    do { \
        u_long128 _stq = (q); \
        vu0m_store((pkt) + 0xC0, vu0m_addv(vu0m_load(&_stq), vu0m_vec(1.0f, 1.0f, 0.0f, 0.0f), 4)); \
    } while (0)
#endif

/* ---- GS words ---- */

/* q = a vertex (x, y, 0xFFFFFFFE, 0) for x = y = 0x7000 or 0x9000, q being a u_long128. The packets send it as XYZF2 (4). */
#if VU0_ASM
#define OP_XYZ2_INSNS(load) \
    "ori %0, $0, 0xFFFF\n\tdsll %0, %0, 16\n\tori %0, %0, 0xFFFE\n\tpcpyld %0, %0, $0\n\t" load "\n\tdsll32 %0, %0, 0\n\tori %0, %0, "
#define OP_XYZ2_FAR_7000(q) __asm__ volatile(OP_XYZ2_INSNS("addiu %0, $0, 0x7000") "0x7000" : "=r"(q))
#define OP_XYZ2_FAR_9000(q) __asm__ volatile(OP_XYZ2_INSNS("ori %0, $0, 0x9000") "0x9000" : "=r"(q))
#else
#define OP_XYZ2_FAR_7000(q) ((q) = U128(00000000FFFFFFFE, 0000700000007000))
#define OP_XYZ2_FAR_9000(q) ((q) = U128(00000000FFFFFFFE, 0000900000009000))
#endif

/* *dst = the four bytes of color as four words, for RGBAQ. The block of the original computes in a scratch register and stores the result
 * itself: with a separate store gcc gives other registers to the constants of op_frame_draw_acc_path3. */
static inline void op_store_rgba_words(u_long128 *dst, u32 color)
{
#if VU0_ASM
    u_long128 words;

    __asm__ volatile("pextlb %0, $0, %2\n\tpextlh %0, $0, %0\n\tsq %0, %1" : "=r"(words), "=m"(*dst) : "r"(color));
#else
    *dst = vu0m_expand_u8x4(color);
#endif
}

/* texture and palette base address of a TEX0 value */
#if VU0_ASM
#define OP_TEX0_BASES(tbp, cbp, tex0) \
    __asm__ volatile("andi %0,%2,0x3fff\n\tdsrl32 %1,%2,5\n\tandi %1,%1,0x3fff" : "=&r"(tbp), "=&r"(cbp) : "r"(tex0))
#else
#define OP_TEX0_BASES(tbp, cbp, tex0) ((tbp) = (int)((tex0) & 0x3FFF), (cbp) = (int)((tex0) >> 37 & 0x3FFF))
#endif

/* tex0 (a u64 variable): its texture and palette base address replaced by the low 14 bits of tbp and cbp. The original wrote this as asm although
 * it is plain integer work: it makes the all-ones word with the trapping `addi`, which gcc never emits (it uses addiu), and builds
 * the constant mask at run time. Only for op_shape_tex0_set_uv_range. */
#if VU0_ASM
#define OP_TEX0_SET_BASES(tex0, tbp, cbp) \
    __asm__ volatile("addi   $2, $0, -1\n\t" \
                     "li     $3, 0x3fff\n\t" \
                     "dsll32 $3, $3, 5\n\t" \
                     "ori    $3, $3, 0x3fff\n\t" \
                     "xor    $3, $3, $2\n\t" \
                     "and    %0, %0, $3\n\t" \
                     "andi   $2, %1, 0x3fff\n\t" \
                     "andi   $3, %2, 0x3fff\n\t" \
                     "dsll32 $3, $3, 5\n\t" \
                     "or     $2, $2, $3\n\t" \
                     "or     %0, %0, $2" \
                     : "+&r"(tex0) \
                     : "r"(tbp), "r"(cbp) \
                     : "$2", "$3")
#else
#define OP_TEX0_SET_BASES(tex0, tbp, cbp) \
    ((tex0) = ((tex0) & ~(0x3FFFULL << 37 | 0x3FFF)) | ((u64)(tbp) & 0x3FFF) | ((u64)(cbp) & 0x3FFF) << 37)
#endif

/* Korean International returns the original bases so the next pass can restore them.
 * Both signed displacements use trapping ADD, which EE GCC never emits for C addition. */
#if VU0_ASM
#define OP_TEX0_ORIGINAL(original, tex0, tbp, deltaTbp, cbp, deltaCbp) \
    __asm__("dli $2, 0xfff8001fffffc000\n\t" \
            "and $2, $2, %1\n\t" \
            "add $3, %2, %3\n\t" \
            "andi $3, $3, 0x3fff\n\t" \
            "add $4, %4, %5\n\t" \
            "andi $4, $4, 0x3fff\n\t" \
            "dsll32 $4, $4, 5\n\t" \
            "or $2, $2, $3\n\t" \
            "or $2, $2, $4\n\t" \
            "move %0, $2" \
            : "=&r"(original) \
            : "r"(tex0), "r"(tbp), "r"(deltaTbp), "r"(cbp), "r"(deltaCbp) \
            : "$2", "$3", "$4")
#else
#define OP_TEX0_ORIGINAL(original, tex0, tbp, deltaTbp, cbp, deltaCbp) \
    do { \
        (original) = (tex0); \
        OP_TEX0_SET_BASES(original, (tbp) + (deltaTbp), (cbp) + (deltaCbp)); \
    } while (0)
#endif

/* tex0 (a u64 variable) = a TEX0 with only the texture and palette base address, the low 14 bits of tbp and cbp: the last lines of
 * OP_TEX0_SET_BASES with the same scratch registers. gcc could write each of these instructions; the evidence is that sister block and the
 * register of the result, the first one that is free while both arguments still live, which C does not give. Only for
 * op_md_tex0_change_tbp_cbp and op_md_tex0_change_limit_tbp_cbp. */
#if VU0_ASM
#define OP_TEX0_FROM_BASES(tex0, tbp, cbp) \
    __asm__ volatile("andi   $2, %1, 0x3fff\n\t" \
                     "andi   $3, %2, 0x3fff\n\t" \
                     "dsll32 $3, $3, 5\n\t" \
                     "or     %0, $2, $3" \
                     : "=&r"(tex0) \
                     : "r"(tbp), "r"(cbp) \
                     : "$2", "$3")
#else
#define OP_TEX0_FROM_BASES(tex0, tbp, cbp) ((tex0) = ((u64)(tbp) & 0x3FFF) | ((u64)(cbp) & 0x3FFF) << 37)
#endif

/* group->tex0 = the 64-bit value v, stored as two words. hi is a scratch variable. */
#if VU0_ASM
#define OP_STORE_TEX0(group, v, hi) \
    __asm__ volatile("dsrl32 %0, %1, 0\n\tsw %1, 0x8(%2)\n\tsw %0, 0xC(%2)" : "=&r"(hi) : "r"(v), "r"(group) : "memory")
#else
#define OP_STORE_TEX0(group, v, hi) ((hi) = (u32)((v) >> 32), __builtin_memcpy(&(group)->tex0, &(v), 8))
#endif

/* INLINE_ASM: Transform k points at v by m and grow the box $vf16 (minimum) .. $vf17 (maximum) around them. v and k are
 * changed. Evidence: `.set noreorder` with a trapping addi in the delay slot. */
#if VU0_ASM
#define OP_MD_BBOX_TRANSFORM_VERTS(m, v, k) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lqc2 $vf28, 0x0(%2)\n\t" \
        "lqc2 $vf29, 0x10(%2)\n\t" \
        "lqc2 $vf30, 0x20(%2)\n\t" \
        "lqc2 $vf31, 0x30(%2)\n" \
        "1:\n\t" \
        "blez %1, 2f\n\t" \
        "addi %1, %1, -1\n\t" \
        "lqc2 $vf24, 0(%0)\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf24x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf24y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf24z\n\t" \
        "vmaddw.xyzw $vf24, $vf31, $vf0w\n\t" \
        "vmini.xyz $vf16, $vf16, $vf24\n\t" \
        "vmax.xyz $vf17, $vf17, $vf24\n\t" \
        "b 1b\n\t" \
        "addiu %0, %0, 0x10\n\t" \
        "nop\n" \
        "2:\n\t" \
        ".set reorder" \
        : "+r"(v), "+r"(k) \
        : "r"(m) \
        : "memory")
#else
#define OP_MD_BBOX_TRANSFORM_VERTS(m, v, k) \
    do { \
        for (; (k) > 0; (k)--, (v)++) { \
            vu0m_grow_box(m, v); \
        } \
    } while (0)
static inline void vu0m_grow_box(const void *m, const void *v)
{
    Vu0Vec p, *min = &vu0_regs.vf[16], *max = &vu0_regs.vf[17];
    int i;

    vu0m_apply_point(&p, m, v);
    for (i = 0; i < 3; i++) {
        min->f[i] = p.f[i] < min->f[i] ? p.f[i] : min->f[i];
        max->f[i] = p.f[i] > max->f[i] ? p.f[i] : max->f[i];
    }
}
#endif

/* ---- Added with op_md.c: the light set of a character for the model drawers ---- */

/* dir[k] = (-dir[k].xyz, 1) for the three light directions ($vf28-$vf30). The original sets w twice: with vmove.w, and
 * with the three sw behind the vectors. */
static inline void op_light_flip_directions(void *dir)
{
#if VU0_ASM
    __asm__ volatile("lui $2, 0x3f80\n\t"
                     "lqc2 $vf28, 0(%0)\n\tlqc2 $vf29, 0x10(%0)\n\tlqc2 $vf30, 0x20(%0)\n\t"
                     "vsub.xyzw $vf28, $vf0, $vf28\n\tvsub.xyzw $vf29, $vf0, $vf29\n\tvsub.xyzw $vf30, $vf0, $vf30\n\t"
                     "vmove.w $vf28, $vf0\n\tvmove.w $vf29, $vf0\n\tvmove.w $vf30, $vf0\n\t"
                     "sqc2 $vf28, 0(%0)\n\tsqc2 $vf29, 0x10(%0)\n\tsqc2 $vf30, 0x20(%0)\n\t"
                     "sw $2, 0xC(%0)\n\tsw $2, 0x1C(%0)\n\tsw $2, 0x2C(%0)" : : "r"(dir) : "$2", "memory");
#else
    Vu0Vec *row = dir;
    int i;

    for (i = 0; i < 3; i++) {
        Vu0Vec v = vu0m_load(&row[i]);

        vu0m_store(&row[i], vu0m_vec(0.0f - v.f[0], 0.0f - v.f[1], 0.0f - v.f[2], 1.0f));
    }
#endif
}

/* res = an RGBA word from a light colour: each lane times 256, at most 255. OP_LIGHT_COLOR_RGB sets the alpha byte to 0.
 * Lanes below 0 are not limited ($vf29-$vf31). Macros, because the original forms the address of the colour late. */
#if VU0_ASM
#define OP_LIGHT_COLOR_PACK(res, color, change_w) \
    { \
        u32 _t; \
        u32 _k; \
        _t = 0xFFFFFFFF; \
        MMI_OP2Z("pextlb", _t, _t); \
        MMI_OP2Z("pextlh", _t, _t); \
        VU0_QMTC2_NI(30, _t); \
        VU0_OP("vitof0.xyzw $vf30, $vf30"); \
        _k = 0x43800000; \
        VU0_QMTC2_NI(29, _k); \
        VU0_LQC2(31, 0, color); \
        __asm__ volatile(change_w "vmulx.xyzw $vf31, $vf31, $vf29x\n\tvmini.xyzw $vf31, $vf31, $vf30\n\t" \
                         "vftoi0.xyzw $vf31, $vf31\n\tqmfc2.ni %0, $vf31" : "=r"(_t)); \
        MMI_OP2Z("ppach", _t, _t); \
        MMI_OP2Z("ppacb", res, _t); \
    }
#define OP_LIGHT_COLOR_RGBA(res, color) OP_LIGHT_COLOR_PACK(res, color, "")
#define OP_LIGHT_COLOR_RGB(res, color) OP_LIGHT_COLOR_PACK(res, color, "vsub.w $vf31, $vf0, $vf0\n\t")
#else
static inline u32 vu0m_light_color_pack(const void *color, u32 mask)
{
    Vu0Vec v = vu0m_scalev(vu0m_load(color), 256.0f, 4);
    int i;

    for (i = 0; i < 4; i++) {
        v.f[i] = v.f[i] < 255.0f ? v.f[i] : 255.0f;
    }
    return vu0m_pack_u8x4(vu0m_ftoiv(v, 0, 4)) & mask;
}
#define OP_LIGHT_COLOR_RGBA(res, color) ((res) = vu0m_light_color_pack(color, 0xFFFFFFFF))
#define OP_LIGHT_COLOR_RGB(res, color) ((res) = vu0m_light_color_pack(color, 0x00FFFFFF))
#endif

#endif /* FFX_OP_VU0_H */
