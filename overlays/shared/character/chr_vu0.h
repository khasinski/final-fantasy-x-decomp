#ifndef OVERLAYS_CHR_VU0_H
#define OVERLAYS_CHR_VU0_H

#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

/*
 * Shared VU0/MMI macro-mode helpers and scratchpad/model types for two-pass
 * height-fog character mesh rendering (overlays 09470:0x01B03F40 and
 * 09341:0x01B02B28).
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} ChrVtx;

typedef struct {
    u32 u;
    u32 v;
    u32 pad08;
    u32 pad0C;
} ChrSt;

typedef struct {
    u16 i0;
    u16 i1;
    u16 i2;
    u16 pad06;
    u16 u0;
    u16 v0;
    u16 u1;
    u16 v1;
    u16 u2;
    u16 v2;
    u16 n0;
    u16 n1;
    u16 n2;
    u16 pad1A;
} ChrTri;

typedef struct {
    u8 type0;
    s8 type;
    u16 tri_cnt;
    u8 pad04[4];
    u32 tex0_lo;
    u32 tex0_hi;
    u8 pad10[0x10];
} ChrPrim;

typedef struct {
    u32 flags;
    u32 prim_off;
    u32 vtx_off;
    u32 nrm_off;
} ChrModel;

typedef struct {
    ChrModel *model;
    void *local_mtx;
    u32 pad08;
    u32 pad0C;
} ChrMesh;

typedef struct {
    u8 pad00[4];
    u8 mesh_cnt;
    u8 pad05[0xB];
    ChrMesh meshes[1];
} ChrPayload;

typedef struct {
    u8 pad00[8];
    unsigned long tex0;
    void *light_colors;
    void *light_directions;
    u8 pad18[0x18];
    void *color;
    u8 pad34[0x10];
    void *matrix;
    ChrPayload *payload;
    void *scale;
    float fogFullY;
    float fogEdgeY;
    unsigned long zbuf;
} ChrDrawCtx;

typedef struct {
    u_long128 gif_tag;       /* 0x0000 */
    unsigned long tex0;      /* 0x0010 */
    unsigned long tex0_reg;  /* 0x0018 */
    u8 pad20[0x40];          /* 0x0020 */
    ChrVtx vtx[3];           /* 0x0060 */
    u8 pad90[0x40];          /* 0x0090 */
    ChrSt st[3];             /* 0x00D0 */
    u32 buf_toggle;          /* 0x0100 */
    u8 *buf_start;           /* 0x0104 */
    u8 *buf_end;             /* 0x0108 */
    u8 *cur;                 /* 0x010C */
    unsigned long fog_tex0;  /* 0x0110 */
    unsigned long fog_reg;   /* 0x0118 */
    u8 vu0_state[0xB0];      /* 0x0120 */
    ChrModel *model;         /* 0x01D0 */
    u8 *vtx_base;            /* 0x01D4 */
    ChrPrim *prim;           /* 0x01D8 */
    ChrMesh *mesh;           /* 0x01DC */
    u8 dma_buf[2][0x1C00];   /* 0x01E0 */
    ChrVtx *vp2_save;        /* 0x39E0 */
    u16 tri_cnt;             /* 0x39E4 */
    u8 mesh_cnt;             /* 0x39E6 */
    u8 pad39E7[9];           /* 0x39E7 */
} ChrSpr;

/* CHR_VU0_INIT_STATE(spr, ctx, tbl, mtx, scale, col, context): the constants for the whole model, and the GIF state at spr->cur.
 * context is what ctx points to. CHR_VU0_MUL_MTX: the matrices of one mesh. CHR_VU0_DRAW_TRI: the triangle in spr->vtx and spr->st,
 * once textured and, above the start of the height fog, once more with the fog texture. */
#if VU0_ASM
/* INLINE_ASM: Initialize VU0 registers, GIF header packet, scaled view-projection
 * matrix, height-fog reciprocal, color scale, and light arrays in scratchpad.
 * Evidence: VU0 COP2 macro-mode (vsub, qmtc2, vaddx, lqc2, sqc2, vmulw, vmulx/y/z,
 * vsuby, vdiv, vwaitq, vaddq) and 128-bit MMI quadword copies (lq/sq). */
#define CHR_VU0_INIT_STATE(spr, ctx, tbl, mtx, scale, col_unused, context)   \
    __asm__ volatile(                                                        \
        ".set noreorder\n\t"                                                 \
        "vsub.xyzw $vf9, $vf0, $vf0\n\t"                                     \
        "lui $2, 0x3f00\n\t"                                                 \
        "qmtc2 $2, $vf31\n\t"                                                \
        "vaddx.z $vf23, $vf0, $vf31x\n\t"                                    \
        "vsub.w $vf23, $vf9, $vf0\n\t"                                       \
        "lw $2, 0x10c(%0)\n\t"                                               \
        "lq $3, 0x0(%2)\n\t"                                                 \
        "sq $3, 0x0($2)\n\t"                                                 \
        "lq $3, 0x20(%2)\n\t"                                                \
        "sq $3, 0x20($2)\n\t"                                                \
        "lq $3, 0x30(%2)\n\t"                                                \
        "sq $3, 0x30($2)\n\t"                                                \
        "lq $3, 0x40(%2)\n\t"                                                \
        "ld $4, 0x58(%1)\n\t"                                                \
        "and $3, $3, $4\n\t"                                                 \
        "sq $3, 0x10($2)\n\t"                                                \
        "addi $2, $2, 0x40\n\t"                                              \
        "sw $2, 0x10c(%0)\n\t"                                               \
        "lqc2 $vf16, 0x0(%3)\n\t"                                            \
        "lqc2 $vf17, 0x10(%3)\n\t"                                           \
        "lqc2 $vf18, 0x20(%3)\n\t"                                           \
        "lqc2 $vf19, 0x30(%3)\n\t"                                           \
        "lqc2 $vf31, 0x0(%4)\n\t"                                            \
        "vmulw.xyz $vf31, $vf31, $vf31w\n\t"                                 \
        "vmulx.xyzw $vf16, $vf16, $vf31x\n\t"                                \
        "vmuly.xyzw $vf17, $vf17, $vf31y\n\t"                                \
        "vmulz.xyzw $vf18, $vf18, $vf31z\n\t"                                \
        "sqc2 $vf16, 0x120(%0)\n\t"                                          \
        "sqc2 $vf17, 0x130(%0)\n\t"                                          \
        "sqc2 $vf18, 0x140(%0)\n\t"                                          \
        "sqc2 $vf19, 0x150(%0)\n\t"                                          \
        "lqc2 $vf10, 0x50(%1)\n\t"                                           \
        "vsuby.x $vf15, $vf10, $vf10y\n\t"                                   \
        "vdiv Q, $vf0w, $vf15x\n\t"                                          \
        "vwaitq\n\t"                                                         \
        "vaddq.z $vf10, $vf0, Q\n\t"                                         \
        "lqc2 $vf5, 0x0(%0)\n\t"                                             \
        "lqc2 $vf7, 0x110(%0)\n\t"                                           \
        "lui $2, 0x4580\n\t"                                                 \
        "qmtc2 $2, $vf31\n\t"                                                \
        "vaddx.xy $vf23, $vf0, $vf31x\n\t"                                   \
        "lw $2, 0x30(%1)\n\t"                                                \
        "lqc2 $vf31, 0x0($2)\n\t"                                            \
        "lui $2, 0x437f\n\t"                                                 \
        "qmtc2 $2, $vf15\n\t"                                                \
        "vmulx.xyz $vf4, $vf31, $vf15x\n\t"                                  \
        "lui $2, 0x4300\n\t"                                                 \
        "qmtc2 $2, $vf15\n\t"                                                \
        "vmulx.w $vf4, $vf31, $vf15x\n\t"                                    \
        "lw $2, 0x10(%1)\n\t"                                                \
        "lqc2 $vf1, 0x0($2)\n\t"                                             \
        "lqc2 $vf2, 0x10($2)\n\t"                                            \
        "lqc2 $vf3, 0x20($2)\n\t"                                            \
        "lqc2 $vf15, 0x30($2)\n\t"                                           \
        "sqc2 $vf15, 0x190(%0)\n\t"                                          \
        "lw $2, 0x14(%1)\n\t"                                                \
        "lq $3, 0x0($2)\n\t"                                                 \
        "sq $3, 0x1a0(%0)\n\t"                                               \
        "lq $3, 0x10($2)\n\t"                                                \
        "sq $3, 0x1b0(%0)\n\t"                                               \
        "lq $3, 0x20($2)\n\t"                                                \
        "sq $3, 0x1c0(%0)\n\t"                                               \
        ".set reorder"                                                       \
        :                                                                    \
        : "r"(spr), "r"(ctx), "r"(tbl), "r"(mtx), "r"(scale),                \
          "r"(col_unused)                                                    \
        : "$2", "$3", "$4", "memory")

/* INLINE_ASM: Multiply per-mesh local matrix ($vf27..$vf30) by scratchpad
 * view-projection matrix (spr+0x120..0x150) into $vf16..$vf19.
 * Evidence: VU0 COP2 macro-mode (lqc2, vmulax, vmadday, vmaddaz, vmaddw).
 * Read-only on memory (only lqc2 loads into VU0), so no "memory" clobber:
 * retail keeps spr->cur live across this block via GCSE PRE. */
#define CHR_VU0_MUL_MTX(spr, local_mtx)                                      \
    __asm__ volatile(                                                        \
        ".set noreorder\n\t"                                                 \
        "lqc2 $vf27, 0x0(%1)\n\t"                                            \
        "lqc2 $vf28, 0x10(%1)\n\t"                                           \
        "lqc2 $vf29, 0x20(%1)\n\t"                                           \
        "lqc2 $vf30, 0x30(%1)\n\t"                                           \
        "lqc2 $vf31, 0x120(%0)\n\t"                                          \
        "lqc2 $vf13, 0x130(%0)\n\t"                                          \
        "lqc2 $vf8, 0x140(%0)\n\t"                                           \
        "lqc2 $vf24, 0x150(%0)\n\t"                                          \
        "vmulax.xyzw ACC, $vf31, $vf27x\n\t"                                 \
        "vmadday.xyzw ACC, $vf13, $vf27y\n\t"                                \
        "vmaddaz.xyzw ACC, $vf8, $vf27z\n\t"                                 \
        "vmaddw.xyzw $vf16, $vf24, $vf27w\n\t"                               \
        "vmulax.xyzw ACC, $vf31, $vf28x\n\t"                                 \
        "vmadday.xyzw ACC, $vf13, $vf28y\n\t"                                \
        "vmaddaz.xyzw ACC, $vf8, $vf28z\n\t"                                 \
        "vmaddw.xyzw $vf17, $vf24, $vf28w\n\t"                               \
        "vmulax.xyzw ACC, $vf31, $vf29x\n\t"                                 \
        "vmadday.xyzw ACC, $vf13, $vf29y\n\t"                                \
        "vmaddaz.xyzw ACC, $vf8, $vf29z\n\t"                                 \
        "vmaddw.xyzw $vf18, $vf24, $vf29w\n\t"                               \
        "vmulax.xyzw ACC, $vf31, $vf30x\n\t"                                 \
        "vmadday.xyzw ACC, $vf13, $vf30y\n\t"                                \
        "vmaddaz.xyzw ACC, $vf8, $vf30z\n\t"                                 \
        "vmaddw.xyzw $vf19, $vf24, $vf30w\n\t"                               \
        ".set reorder"                                                       \
        :                                                                    \
        : "r"(spr), "r"(local_mtx))

/* INLINE_ASM: Transform, frustum-clip, backface-cull, 3-light Gouraud shade,
 * and emit 1 or 2 GIF triangle packets (base + height-fog pass) in VU0.
 * Evidence: VU0 COP2 macro-mode (lqc2, sqc2, vaddax, vmaddax/y/z, vdiv, vnop,
 * vaddq, vmulq, ctc2/cfc2 $vi16/$vi17, vsub, vopmula, vopmsub, vmul, vmaxx,
 * vminiw, vftoi0, vftoi4, vitof12) and EE maddu. */
#define CHR_VU0_DRAW_TRI(spr, tri_ptr, nrm_base)                             \
    __asm__ volatile(                                                        \
        ".set noreorder\n\t"                                                 \
        "lqc2 $vf31, 0x60(%0)\n\t"                                           \
        "vaddax.xyzw ACC, $vf19, $vf0x\n\t"                                  \
        "vmaddax.xyzw ACC, $vf16, $vf31x\n\t"                                \
        "vmadday.xyzw ACC, $vf17, $vf31y\n\t"                                \
        "vmaddz.xyzw $vf11, $vf18, $vf31z\n\t"                               \
        "vdiv Q, $vf0w, $vf11w\n\t"                                          \
        "lqc2 $vf13, 0x70(%0)\n\t"                                           \
        "vaddax.xyzw ACC, $vf19, $vf0x\n\t"                                  \
        "vmaddax.xyzw ACC, $vf16, $vf13x\n\t"                                \
        "vmadday.xyzw ACC, $vf17, $vf13y\n\t"                                \
        "vmaddz.xyzw $vf25, $vf18, $vf13z\n\t"                               \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vaddq.x $vf14, $vf0, Q\n\t"                                         \
        "vmulq.xyz $vf11, $vf11, Q\n\t"                                      \
        "ctc2 $0, $vi16\n\t"                                                 \
        "vsub.w $vf0, $vf11, $vf0\n\t"                                       \
        "vsub.xy $vf0, $vf11, $vf0\n\t"                                      \
        "vsub.xy $vf0, $vf23, $vf11\n\t"                                     \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "cfc2 $2, $vi16\n\t"                                                 \
        "andi $2, $2, 0xc0\n\t"                                              \
        "bnez $2, 9f\n\t"                                                    \
        "vnop\n\t"                                                           \
        "vdiv Q, $vf0w, $vf25w\n\t"                                          \
        "lqc2 $vf8, 0x80(%0)\n\t"                                            \
        "vaddax.xyzw ACC, $vf19, $vf0x\n\t"                                  \
        "vmaddax.xyzw ACC, $vf16, $vf8x\n\t"                                 \
        "vmadday.xyzw ACC, $vf17, $vf8y\n\t"                                 \
        "vmaddz.xyzw $vf26, $vf18, $vf8z\n\t"                                \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vaddq.y $vf14, $vf0, Q\n\t"                                         \
        "vmulq.xyz $vf25, $vf25, Q\n\t"                                      \
        "ctc2 $0, $vi16\n\t"                                                 \
        "vsub.w $vf0, $vf25, $vf0\n\t"                                       \
        "vsub.xy $vf0, $vf25, $vf0\n\t"                                      \
        "vsub.xy $vf0, $vf23, $vf25\n\t"                                     \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "cfc2 $2, $vi16\n\t"                                                 \
        "andi $2, $2, 0xc0\n\t"                                              \
        "bnez $2, 9f\n\t"                                                    \
        "vnop\n\t"                                                           \
        "vdiv Q, $vf0w, $vf26w\n\t"                                          \
        "vaddy.x $vf24, $vf0, $vf31y\n\t"                                    \
        "vaddy.y $vf24, $vf0, $vf13y\n\t"                                    \
        "vaddy.z $vf24, $vf0, $vf8y\n\t"                                     \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vaddq.z $vf14, $vf0, Q\n\t"                                         \
        "vmulq.xyz $vf26, $vf26, Q\n\t"                                      \
        "ctc2 $0, $vi16\n\t"                                                 \
        "vsub.w $vf0, $vf26, $vf0\n\t"                                       \
        "vsub.xy $vf0, $vf26, $vf0\n\t"                                      \
        "vsub.xy $vf0, $vf23, $vf26\n\t"                                     \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "cfc2 $2, $vi16\n\t"                                                 \
        "andi $2, $2, 0xc0\n\t"                                              \
        "bnez $2, 9f\n\t"                                                    \
        "vnop\n\t"                                                           \
        "vsub.xyz $vf20, $vf25, $vf11\n\t"                                   \
        "vsub.xyz $vf21, $vf26, $vf25\n\t"                                   \
        "vopmula.xyz ACC, $vf20, $vf21\n\t"                                  \
        "vopmsub.xyz $vf22, $vf21, $vf20\n\t"                                \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "cfc2 $2, $vi17\n\t"                                                 \
        "andi $2, $2, 0x20\n\t"                                              \
        "beqz $2, 9f\n\t"                                                    \
        "vnop\n\t"                                                           \
        "lw $5, 0x10c(%0)\n\t"                                               \
        "addi $4, $0, 2\n\t"                                                 \
        "vaddax.xyz ACC, $vf30, $vf0x\n\t"                                   \
        "vmaddax.xyz ACC, $vf27, $vf31x\n\t"                                 \
        "vmadday.xyz ACC, $vf28, $vf31y\n\t"                                 \
        "vmaddz.xyz $vf31, $vf29, $vf31z\n\t"                                \
        "vaddax.xyz ACC, $vf30, $vf0x\n\t"                                   \
        "vmaddax.xyz ACC, $vf27, $vf13x\n\t"                                 \
        "vmadday.xyz ACC, $vf28, $vf13y\n\t"                                 \
        "vmaddz.xyz $vf13, $vf29, $vf13z\n\t"                                \
        "vaddax.xyz ACC, $vf30, $vf0x\n\t"                                   \
        "vmaddax.xyz ACC, $vf27, $vf8x\n\t"                                  \
        "vmadday.xyz ACC, $vf28, $vf8y\n\t"                                  \
        "vmaddz.xyz $vf8, $vf29, $vf8z\n\t"                                  \
        "addi $3, $0, 16\n\t"                                                \
        "lqc2 $vf20, 0x1a0(%0)\n\t"                                          \
        "lqc2 $vf21, 0x1b0(%0)\n\t"                                          \
        "lqc2 $vf22, 0x1c0(%0)\n\t"                                          \
        "lqc2 $vf15, 0x190(%0)\n\t"                                          \
        "vmove.xyz $vf9, $vf15\n\t"                                          \
        "lhu $2, 0x14(%1)\n\t"                                               \
        "mtlo %2\n\t"                                                        \
        "maddu $2, $2, $3\n\t"                                               \
        "lqc2 $vf15, 0x0($2)\n\t"                                            \
        "vaddax.xyz ACC, $vf9, $vf0x\n\t"                                    \
        "vmul.xyz $vf31, $vf15, $vf20\n\t"                                   \
        "vaddy.x $vf31, $vf31, $vf31y\n\t"                                   \
        "vaddz.x $vf31, $vf31, $vf31z\n\t"                                   \
        "vmaxx.x $vf31, $vf31, $vf0x\n\t"                                    \
        "vmaddax.xyz ACC, $vf1, $vf31x\n\t"                                  \
        "vmul.xyz $vf31, $vf15, $vf21\n\t"                                   \
        "vaddy.x $vf31, $vf31, $vf31y\n\t"                                   \
        "vaddz.x $vf31, $vf31, $vf31z\n\t"                                   \
        "vmaxx.x $vf31, $vf31, $vf0x\n\t"                                    \
        "vmaddax.xyz ACC, $vf2, $vf31x\n\t"                                  \
        "vmul.xyz $vf31, $vf15, $vf22\n\t"                                   \
        "vaddy.x $vf31, $vf31, $vf31y\n\t"                                   \
        "vaddz.x $vf31, $vf31, $vf31z\n\t"                                   \
        "vmaxx.x $vf31, $vf31, $vf0x\n\t"                                    \
        "vmaddx.xyz $vf31, $vf3, $vf31x\n\t"                                 \
        "vminiw.xyz $vf31, $vf31, $vf0w\n\t"                                 \
        "vmaxx.xyz $vf31, $vf31, $vf0x\n\t"                                  \
        "vmul.xyz $vf31, $vf4, $vf31\n\t"                                    \
        "lhu $2, 0x16(%1)\n\t"                                               \
        "mtlo %2\n\t"                                                        \
        "maddu $2, $2, $3\n\t"                                               \
        "lqc2 $vf15, 0x0($2)\n\t"                                            \
        "vaddax.xyz ACC, $vf9, $vf0x\n\t"                                    \
        "vmul.xyz $vf13, $vf15, $vf20\n\t"                                   \
        "vaddy.x $vf13, $vf13, $vf13y\n\t"                                   \
        "vaddz.x $vf13, $vf13, $vf13z\n\t"                                   \
        "vmaxx.x $vf13, $vf13, $vf0x\n\t"                                    \
        "vmaddax.xyz ACC, $vf1, $vf13x\n\t"                                  \
        "vmul.xyz $vf13, $vf15, $vf21\n\t"                                   \
        "vaddy.x $vf13, $vf13, $vf13y\n\t"                                   \
        "vaddz.x $vf13, $vf13, $vf13z\n\t"                                   \
        "vmaxx.x $vf13, $vf13, $vf0x\n\t"                                    \
        "vmaddax.xyz ACC, $vf2, $vf13x\n\t"                                  \
        "vmul.xyz $vf13, $vf15, $vf22\n\t"                                   \
        "vaddy.x $vf13, $vf13, $vf13y\n\t"                                   \
        "vaddz.x $vf13, $vf13, $vf13z\n\t"                                   \
        "vmaxx.x $vf13, $vf13, $vf0x\n\t"                                    \
        "vmaddx.xyz $vf13, $vf3, $vf13x\n\t"                                 \
        "vminiw.xyz $vf13, $vf13, $vf0w\n\t"                                 \
        "vmaxx.xyz $vf13, $vf13, $vf0x\n\t"                                  \
        "vmul.xyz $vf13, $vf4, $vf13\n\t"                                    \
        "lhu $2, 0x18(%1)\n\t"                                               \
        "mtlo %2\n\t"                                                        \
        "maddu $2, $2, $3\n\t"                                               \
        "lqc2 $vf15, 0x0($2)\n\t"                                            \
        "vaddax.xyz ACC, $vf9, $vf0x\n\t"                                    \
        "vmul.xyz $vf8, $vf15, $vf20\n\t"                                    \
        "vaddy.x $vf8, $vf8, $vf8y\n\t"                                      \
        "vaddz.x $vf8, $vf8, $vf8z\n\t"                                      \
        "vmaxx.x $vf8, $vf8, $vf0x\n\t"                                      \
        "vmaddax.xyz ACC, $vf1, $vf8x\n\t"                                   \
        "vmul.xyz $vf8, $vf15, $vf21\n\t"                                    \
        "vaddy.x $vf8, $vf8, $vf8y\n\t"                                      \
        "vaddz.x $vf8, $vf8, $vf8z\n\t"                                      \
        "vmaxx.x $vf8, $vf8, $vf0x\n\t"                                      \
        "vmaddax.xyz ACC, $vf2, $vf8x\n\t"                                   \
        "vmul.xyz $vf8, $vf15, $vf22\n\t"                                    \
        "vaddy.x $vf8, $vf8, $vf8y\n\t"                                      \
        "vaddz.x $vf8, $vf8, $vf8z\n\t"                                      \
        "vmaxx.x $vf8, $vf8, $vf0x\n\t"                                      \
        "vmaddx.xyz $vf8, $vf3, $vf8x\n\t"                                   \
        "vminiw.xyz $vf8, $vf8, $vf0w\n\t"                                   \
        "vmaxx.xyz $vf8, $vf8, $vf0x\n\t"                                    \
        "vmul.xyz $vf8, $vf4, $vf8\n\t"                                      \
        "vmove.w $vf12, $vf4\n\t"                                            \
        "vaddw.xyz $vf12, $vf0, $vf0w\n\t"                                   \
        "vsubx.xyz $vf0, $vf24, $vf10x\n\t"                                  \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "cfc2 $2, $vi17\n\t"                                                 \
        "andi $2, $2, 0xe0\n\t"                                              \
        "beqz $2, 2f\n\t"                                                    \
        "addi $4, $4, -1\n\t"                                                \
        "lqc2 $vf6, 0x10(%0)\n\t"                                            \
        "sqc2 $vf6, 0x10($5)\n\t"                                            \
        "1:\n\t"                                                             \
        "sqc2 $vf5, 0x0($5)\n\t"                                             \
        "vmulx.w $vf31, $vf12, $vf12x\n\t"                                   \
        "vftoi0.xyzw $vf15, $vf31\n\t"                                       \
        "sqc2 $vf15, 0x30($5)\n\t"                                           \
        "vftoi4.xyz $vf9, $vf11\n\t"                                         \
        "sqc2 $vf9, 0x40($5)\n\t"                                            \
        "lqc2 $vf15, 0xd0(%0)\n\t"                                           \
        "vitof12.xyzw $vf15, $vf15\n\t"                                      \
        "vaddx.z $vf15, $vf0, $vf14x\n\t"                                    \
        "vmulx.xy $vf15, $vf15, $vf14x\n\t"                                  \
        "sqc2 $vf15, 0x20($5)\n\t"                                           \
        "vmuly.w $vf13, $vf12, $vf12y\n\t"                                   \
        "vftoi0.xyzw $vf15, $vf13\n\t"                                       \
        "sqc2 $vf15, 0x60($5)\n\t"                                           \
        "vftoi4.xyz $vf9, $vf25\n\t"                                         \
        "sqc2 $vf9, 0x70($5)\n\t"                                            \
        "lqc2 $vf15, 0xe0(%0)\n\t"                                           \
        "vitof12.xyzw $vf15, $vf15\n\t"                                      \
        "vaddy.z $vf15, $vf0, $vf14y\n\t"                                    \
        "vmuly.xy $vf15, $vf15, $vf14y\n\t"                                  \
        "sqc2 $vf15, 0x50($5)\n\t"                                           \
        "vmulz.w $vf8, $vf12, $vf12z\n\t"                                    \
        "vftoi0.xyzw $vf15, $vf8\n\t"                                        \
        "sqc2 $vf15, 0x90($5)\n\t"                                           \
        "vftoi4.xyz $vf9, $vf26\n\t"                                         \
        "sqc2 $vf9, 0xa0($5)\n\t"                                            \
        "lqc2 $vf15, 0xf0(%0)\n\t"                                           \
        "vitof12.xyzw $vf15, $vf15\n\t"                                      \
        "vaddz.z $vf15, $vf0, $vf14z\n\t"                                    \
        "vmulz.xy $vf15, $vf15, $vf14z\n\t"                                  \
        "sqc2 $vf15, 0x80($5)\n\t"                                           \
        "addi $5, $5, 0xb0\n\t"                                              \
        "beqz $4, 3f\n\t"                                                    \
        "vnop\n\t"                                                           \
        "vaddy.xyz $vf15, $vf0, $vf10y\n\t"                                  \
        "vsub.xyz $vf0, $vf15, $vf24\n\t"                                    \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "vnop\n\t"                                                           \
        "cfc2 $2, $vi17\n\t"                                                 \
        "andi $2, $2, 0xe0\n\t"                                              \
        "beqz $2, 3f\n\t"                                                    \
        "vnop\n\t"                                                           \
        "vsuby.xyz $vf15, $vf24, $vf10y\n\t"                                 \
        "vmulz.xyz $vf15, $vf15, $vf10z\n\t"                                 \
        "vmaxx.xyz $vf15, $vf15, $vf0x\n\t"                                  \
        "vminiw.xyz $vf12, $vf15, $vf0w\n\t"                                 \
        "2:\n\t"                                                             \
        "sqc2 $vf7, 0x10($5)\n\t"                                            \
        "addi $4, $4, -1\n\t"                                                \
        "b 1b\n\t"                                                           \
        "vnop\n\t"                                                           \
        "3:\n\t"                                                             \
        "sw $5, 0x10c(%0)\n\t"                                               \
        "9:\n\t"                                                             \
        ".set reorder"                                                       \
        :                                                                    \
        : "r"(spr), "r"(tri_ptr), "r"(nrm_base)                              \
        : "$2", "$3", "$4", "$5", "memory")

#else
/* $vf1..3: light colours, $vf4: model colour, $vf5: GIF tag, $vf7: fog texture, $vf10: fog start, end and 1 / (start - end),
 * $vf23: GS screen size */
static inline void chrInitState(ChrSpr *spr, const void *setup, unsigned long long clampMask, const void *projection, const void *scale,
                                const void *color, const float *fog, const void *lightColors, const void *lightDirections)
{
    const u8 *in = setup, *lights = lightColors;
    Vu0Vec *vf = vu0_regs.vf, v = vu0m_load(scale), row[4];
    unsigned long long clamp;
    int i;

    vu0m_copy(spr->cur, in);
    vu0m_copy(spr->cur + 0x20, in + 0x20);
    vu0m_copy(spr->cur + 0x30, in + 0x30);
    vu0m_copy(spr->cur + 0x10, in + 0x40);
    __builtin_memcpy(&clamp, in + 0x40, sizeof(clamp));
    clamp &= clampMask;
    __builtin_memcpy(spr->cur + 0x10, &clamp, sizeof(clamp));
    spr->cur += 0x40;

    vu0m_load4(row, projection);
    for (i = 0; i < 3; i++) {
        row[i] = vu0m_scalev(row[i], v.f[i] * v.f[3], 4);
    }
    __builtin_memcpy(spr->vu0_state, row, sizeof(row));
    vf[10] = vu0m_vec(fog[0], fog[1], vu0m_div(1.0f, fog[0] - fog[1]), 0.0f);
    vf[5] = vu0m_load(&spr->gif_tag);
    vf[7] = vu0m_load(&spr->fog_tex0);
    vf[23] = vu0m_vec(4096.0f, 4096.0f, 0.5f, -1.0f);
    v = vu0m_load(color);
    vf[4] = vu0m_scalev(v, 255.0f, 3);
    vf[4].f[3] = v.f[3] * 128.0f;
    for (i = 0; i < 3; i++) {
        vf[1 + i] = vu0m_load(lights + 16 * i);
    }
    vu0m_copy(spr->vu0_state + 0x70, lights + 0x30);
    __builtin_memcpy(spr->vu0_state + 0x80, lightDirections, 0x30);
}

static inline float chrClamp(float x) { return x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x; }

/* the sum of the three lights and the ambient light, times the model colour */
static inline Vu0Vec chrLight(const ChrSpr *spr, Vu0Vec normal)
{
    Vu0Vec sum = vu0m_load(spr->vu0_state + 0x70);
    int i;

    for (i = 0; i < 3; i++) {
        float d = vu0m_dot3v(normal, vu0m_load(spr->vu0_state + 0x80 + 16 * i));

        sum = vu0m_addv(sum, vu0m_scalev(vu0_regs.vf[1 + i], vu0m_max(d, 0.0f), 3), 3);
    }
    for (i = 0; i < 3; i++) {
        sum.f[i] = chrClamp(sum.f[i]) * vu0_regs.vf[4].f[i];
    }
    return sum;
}

static inline void chrPutPass(ChrSpr *spr, Vu0Vec texture, const Vu0Vec *screen, const Vu0Vec *color, Vu0Vec weight)
{
    u8 *p = spr->cur;
    int i;

    vu0m_store(p, vu0_regs.vf[5]);
    vu0m_store(p + 0x10, texture);
    p += 0x20;
    for (i = 0; i < 3; i++, p += 0x30) {
        Vu0Vec st = vu0m_scalev(vu0m_itofv(vu0m_load(&spr->st[i]), 12, 4), screen[i].f[3], 2), rgba = color[i];

        st.f[2] = screen[i].f[3];
        rgba.f[3] = vu0_regs.vf[4].f[3] * weight.f[i];
        vu0m_store(p, st);
        vu0m_store(p + 0x10, vu0m_ftoiv(rgba, 0, 4));
        ovl_put_screen_point(p + 0x20, screen[i]);
    }
    spr->cur = p;
}

static inline void chrDrawTriangle(ChrSpr *spr, const ChrTri *triangle, const u8 *normals)
{
    float start = vu0_regs.vf[10].f[0], end = vu0_regs.vf[10].f[1];
    Vu0Vec screen[3], color[3], weight;
    u16 index[3];
    int i, below = 0, above = 0;

    for (i = 0; i < 3; i++) {
        Vu0Vec v = vu0m_load(&spr->vtx[i]);
        float w;

        v.f[3] = 1.0f;
        v = ovl_xform(16, v);
        w = v.f[3];
        screen[i] = v = ovl_perspective(v);
        if (!(w > 1.0f && v.f[0] > 0.0f && v.f[1] > 0.0f && v.f[0] < vu0_regs.vf[23].f[0] && v.f[1] < vu0_regs.vf[23].f[1])) {
            return;
        }
    }
    if (!(vu0m_crossv(vu0m_subv(screen[1], screen[0], 3), vu0m_subv(screen[2], screen[1], 3)).f[2] < 0.0f)) {
        return;
    }
    index[0] = triangle->n0;
    index[1] = triangle->n1;
    index[2] = triangle->n2;
    for (i = 0; i < 3; i++) {
        float y = spr->vtx[i].y;

        color[i] = chrLight(spr, vu0m_load(normals + 16 * index[i]));
        below |= y < start;
        above |= y > end;
        weight.f[i] = 1.0f;
    }
    if (below) {
        chrPutPass(spr, vu0m_load(&spr->tex0), screen, color, weight);
        if (!above) {
            return;
        }
        for (i = 0; i < 3; i++) {
            weight.f[i] = chrClamp((spr->vtx[i].y - end) * vu0_regs.vf[10].f[2]);
        }
    }
    chrPutPass(spr, vu0_regs.vf[7], screen, color, weight);
}

#define CHR_VU0_INIT_STATE(spr, ctx, tbl, mtx, scale, col, context) \
    chrInitState(spr, tbl, (context).zbuf, mtx, scale, col, &(context).fogFullY, (context).light_colors, (context).light_directions)
#define CHR_VU0_MUL_MTX(spr, local_mtx) \
    (OVL_LOAD_ROWS4(27, 28, 29, 30, local_mtx), vu0m_mul_matrix(&vu0_regs.vf[16], (spr)->vu0_state, local_mtx))
#define CHR_VU0_DRAW_TRI(spr, tri_ptr, nrm_base) chrDrawTriangle(spr, tri_ptr, nrm_base)
#endif

#endif /* OVERLAYS_CHR_VU0_H */
