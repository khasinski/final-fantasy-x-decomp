/* Shared arc renderer. A point or line-strip GIF packet is emitted for each active arc. */
#include "common.h"
#include "ffx/dma_channel.h"
#include "vu0.h"

typedef unsigned long u_long64;


static inline void d2_wait(void)
{
wait:
    if (*(volatile u32 *)0x1000A000 & 0x100) { /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
        goto wait; /* DEBT(GOTO): DMA polling loop; while loop likely original */
    }
}

/* INLINE_ASM: Kick a scratchpad DMA chain on GIF channel (D2).
 * Evidence (docs/ASM_POLICY.md §6 rule 2): retains the unused `li $3, 4`
 * immediate alongside the D2_CHCR setup and uses fixed scratch registers ($2-$5).
 * Consumes: tag (scratchpad address of the DMA chain tag). */
#define D2_KICK(tag) \
    __asm__ volatile( \
        "lui    $5, 0x8000\n\t" \
        "subu   $5, %0, $5\n\t" \
        "lui    $2, 0x1000\n\t" \
        "ori    $2, $2, 0x8000\n\t" \
        "li     $3, 4\n\t" \
        "li     $4, 0x105\n\t" \
        "sw     $0, 0x2020($2)\n\t" \
        "sw     $5, 0x2030($2)\n\t" \
        "sw     $4, 0x2000($2)" \
        : \
        : "r"(tag) \
        : "$2", "$3", "$4", "$5")

typedef struct {
    float vector[4];
    s16 phase, phase_step, sweep, lifetime;
    u32 color;
    s8 fade_in;
    u8 pad[3];
} Arc;

typedef struct {
    u32 count;
    u8 pad[12];
    Arc arcs[1];
} ArcList;

typedef union {
    u8 *p;
    u32 u;
} ArcBufPtr; /* DEBT(TYPE): alias-set-0 union keeps buf->cur/start from reordering past *(u32 *)p |= 0x8000 and list->count */

typedef struct {
    u8 data[0x1000];
    s32 alpha, alpha_step, pad1008, pad100C, angle_step, segments;
    u8 pad1018[8];
    u32 pad1020, total_vertices, pad1028, pad102C;
    u32 diff;
    u8 pad1034[12];
    ArcBufPtr start, cur, last;
    u8 pad104C[0xB4];
    u_long128 point_tag, strip_tag;
} ArcBuffer;

extern void func_002B37A0(void);
extern void func_002B37A8(void);
extern void func_002B37B0(void);
extern u32 D_006F2E60[];
extern float D_004F4610[]; /* eff_sin_t */
extern void *func_002B3888(s32 size);
extern void func_002B39C0(s32 size);
extern u32 func_002DA610(s32, s32);

/* INLINE_ASM: Hand-scheduled VU0/MMI arc vertex emission (line-strip loop or single point).
 * Evidence (docs/ASM_POLICY.md §6 rule 2): trapping `add` instructions for sine-table
 * indexing, angle stepping, and alpha stepping, plus explicit `.set noreorder` nop
 * branch delay slots on bgez/bnez/b (none emitted by ee-gcc 2.9).
 * Consumes arc, buf, sine table, and vertex_count; updates buf->last, buf->cur,
 * buf->alpha, and vertex_count while writing the GIF packet and projected vertices. */
#define DRAW_ARC_VERTICES_BODY(sin_reg) \
    ".set noreorder\n\t" \
    "lw       $9, 4164(%2)\n\t" \
    "sw       $9, 4168(%2)\n\t" \
    "lw       $8, 4116(%2)\n\t" \
    "beq      $8, $0, 3f\n\t" \
    "lh       $10, 16(%1)\n\t" \
    "lq       $2, 4368(%2)\n\t" \
    "sq       $2, 0($9)\n\t" \
    "sb       $8, 0($9)\n\t" \
    "addiu    $9, $9, 16\n\t" \
    "lqc2     $vf28, 0(%1)\n\t" \
    "lw       $7, 4112(%2)\n" \
    "1:\n\t" \
    "dsll     $2, $10, 2\n\t" \
    "andi     $2, $2, 0x3ffc\n\t" \
    "addiu    $3, $2, 4096\n\t" \
    "andi     $3, $3, 0x3ffc\n\t" \
    "add      $2, $2, " sin_reg "\n\t" \
    "add      $3, $3, " sin_reg "\n\t" \
    "lw       $2, 0($2)\n\t" \
    "lw       $3, 0($3)\n\t" \
    "ppacw    $3, $3, $2\n\t" \
    "qmtc2    $3, $vf30\n\t" \
    "vmove.xyzw $vf31, $vf28\n\t" \
    "vmul.xz  $vf31, $vf30, $vf31\n\t" \
    "vmulw.xz $vf31, $vf31, $vf31w\n\t" \
    "vmulax.xyzw ACC, $vf16, $vf31x\n\t" \
    "vmadday.xyzw ACC, $vf17, $vf31y\n\t" \
    "vmaddaz.xyzw ACC, $vf18, $vf31z\n\t" \
    "vmaddw.xyzw $vf31, $vf19, $vf0w\n\t" \
    "vdiv     Q, $vf0w, $vf31w\n\t" \
    "vwaitq\n\t" \
    "vmulq.xyz $vf31, $vf31, Q\n\t" \
    "vftoi4.xyz $vf31, $vf31\n\t" \
    "sqc2     $vf31, 16($9)\n\t" \
    "sw       $0, 28($9)\n\t" \
    "lw       $2, 24(%1)\n\t" \
    "pextlb   $2, $0, $2\n\t" \
    "pextlh   $2, $0, $2\n\t" \
    "sq       $2, 0($9)\n\t" \
    "lb       $2, 4096(%2)\n\t" \
    "sb       $2, 12($9)\n\t" \
    "addiu    $9, $9, 32\n\t" \
    "addiu    %0, %0, 1\n\t" \
    "add      $10, $10, $7\n\t" \
    "lw       $2, 4096(%2)\n\t" \
    "lw       $3, 4100(%2)\n\t" \
    "add      $2, $2, $3\n\t" \
    "bgez     $2, 2f\n\t" \
    "nop\n\t" \
    "move     $2, $0\n" \
    "2:\n\t" \
    "sw       $2, 4096(%2)\n\t" \
    "addiu    $8, $8, -1\n\t" \
    "bne      $8, $0, 1b\n\t" \
    "nop\n\t" \
    "b        4f\n\t" \
    "nop\n" \
    "3:\n\t" \
    "lqc2     $vf31, 0(%1)\n\t" \
    "dsll     $2, $10, 2\n\t" \
    "andi     $2, $2, 0x3ffc\n\t" \
    "addiu    $3, $2, 4096\n\t" \
    "andi     $3, $3, 0x3ffc\n\t" \
    "add      $2, $2, " sin_reg "\n\t" \
    "add      $3, $3, " sin_reg "\n\t" \
    "lw       $2, 0($2)\n\t" \
    "lw       $3, 0($3)\n\t" \
    "ppacw    $3, $3, $2\n\t" \
    "qmtc2    $3, $vf30\n\t" \
    "vmul.xz  $vf31, $vf30, $vf31\n\t" \
    "vmulw.xz $vf31, $vf31, $vf31w\n\t" \
    "lq       $2, 4352(%2)\n\t" \
    "sq       $2, 0($9)\n\t" \
    "addiu    $9, $9, 16\n\t" \
    "vmulax.xyzw ACC, $vf16, $vf31x\n\t" \
    "vmadday.xyzw ACC, $vf17, $vf31y\n\t" \
    "vmaddaz.xyzw ACC, $vf18, $vf31z\n\t" \
    "vmaddw.xyzw $vf31, $vf19, $vf0w\n\t" \
    "vdiv     Q, $vf0w, $vf31w\n\t" \
    "vwaitq\n\t" \
    "vmulq.xyz $vf31, $vf31, Q\n\t" \
    "vftoi4.xyz $vf31, $vf31\n\t" \
    "sqc2     $vf31, 16($9)\n\t" \
    "sw       $0, 28($9)\n\t" \
    "lw       $2, 24(%1)\n\t" \
    "pextlb   $2, $0, $2\n\t" \
    "pextlh   $2, $0, $2\n\t" \
    "sq       $2, 0($9)\n\t" \
    "lb       $2, 4096(%2)\n\t" \
    "sb       $2, 12($9)\n\t" \
    "addiu    $9, $9, 32\n\t" \
    "addiu    %0, %0, 1\n" \
    "4:\n\t" \
    "sw       $9, 4164(%2)\n\t" \
    ".set reorder"

#define DRAW_ARC_VERTICES(arc_ptr, buf_ptr, sin_tbl, vcount) \
    __asm__ volatile( \
        DRAW_ARC_VERTICES_BODY("%3") \
        : "+r"(vcount) \
        : "r"(arc_ptr), "r"(buf_ptr), "r"(sin_tbl) \
        : "$2", "$3", "$7", "$8", "$9", "$10", "memory")

#define DRAW_ARC_VERTICES_A0(arc_ptr, buf_ptr, vcount) \
    __asm__ volatile( \
        DRAW_ARC_VERTICES_BODY("$4") \
        : "+r"(vcount) \
        : "r"(arc_ptr), "r"(buf_ptr) \
        : "$2", "$3", "$7", "$8", "$9", "$10", "memory")

/* Finalize the GIF packet and submit its DMA chain. Full buffers alternate between scratch pages. */
#define FLUSH_ARCS(swap_buffers) { \
    p = buf->last.p; \
    *(u32 *)p |= 0x8000; \
    p = buf->start.p; \
    diff = (s32)(buf->cur.p - p); \
    p -= 16; \
    MMI_SQ_ZERO(0, p); \
    diff = (diff / 16) + 0x70000000; \
    *(u32 *)p = diff; \
    d2_wait(); \
    D2_KICK(p); \
    if (swap_buffers) { \
        diff = buf->diff; \
        buf->total_vertices += vertex_count; \
        diff = (diff + 1) & 1; \
        buf->diff = diff; \
        buf->start.p = buf->cur.p = buf->data + (diff << 11); \
    } else { \
        buf->total_vertices += vertex_count; \
    } \
}

void DRAW_ARCS(ArcList *list, u8 *effect, float *matrix, int paused)
{
    ArcBuffer *buf = func_002B3888(0x1200);
    int vertex_count;
    u32 arc_index;
    Arc *arc;
    u8 *p;
    s32 diff;
    __asm__ volatile("lqc2     $vf16, 0(%0)\n"
                     "lqc2     $vf17, 16(%0)\n"
                     "lqc2     $vf18, 32(%0)\n"
                     "lqc2     $vf19, 48(%0)"
                     :
                     : "r"(matrix)
                     : "memory");
    *(u_long64 *)buf->data = 0x70000002;
    *(u_long64 *)(buf->data + 8) = 0;
    *(u_long64 *)(buf->data + 16) = 0x1000000000008001UL;
    *(u_long64 *)(buf->data + 24) = 0xEEEEEEEEUL;
    *(u32 *)(buf->data + 32) = effect[0xC2];
    *(u32 *)(buf->data + 36) = effect[0xC3];
    *(u_long64 *)(buf->data + 40) = 0x42;
    func_002DA610(0, 0);
    sceDmaSend(g_OpDmaGif, DMA_SCRATCHPAD_CHAIN(buf));
    func_002DA610(0, 0);
    p = (u8 *)&buf->point_tag;
    ((u_long64 *)p)[0] = 0x2024400000000001UL;
    ((u_long64 *)p)[1] = 0x41;
    ((u_long64 *)p)[2] = 0x2025400000000001UL;
    ((u_long64 *)p)[3] = 0x41;
    __asm__ volatile("sq       $0, 0x1020(%0)\n"
                     "sq       $0, 0x1030(%0)"
                     :
                     : "r"(buf)
                     : "memory");
    buf->cur.p = buf->start.p = buf->data + 16;
    arc = list->arcs;
    vertex_count = 0;
    for (arc_index = 0; arc_index < list->count; arc++, arc_index++) {
        int sweep;
        if (arc->fade_in) {
            buf->alpha = (8 - arc->fade_in) * 16;
            if (!paused)
                arc->fade_in--;
        } else {
            if (!arc->lifetime)
                goto next; /* DEBT(GOTO): plain continue in structured loop */
            if (arc->lifetime < 16)
                buf->alpha = arc->lifetime * 8;
            else
                buf->alpha = 128;
            if (!paused)
                arc->lifetime--;
        }
        if (!paused)
            arc->phase += arc->phase_step;
        arc->phase &= 0xfff;
        sweep = arc->sweep;
        diff = sweep / 16;
        if (!diff) {
            buf->segments = 0;
        } else {
            if (diff >= 64)
                diff = 32;
            buf->segments = diff;
            buf->angle_step = sweep / diff;
            buf->alpha_step = -(128 / diff);
        }
#ifdef ARC_MARKERS
        /* The empty retail timing marker preserves the sine table in $a0. */
        __asm__ volatile(".set noreorder\n\t"
                         "lui      $4, %%hi(D_004F4610)\n\t"
                         "addiu    $4, $4, %%lo(D_004F4610)\n\t"
                         "nop\n\t"
                         ".set reorder"
                         : : : "$4");
        func_002B37A0();
        DRAW_ARC_VERTICES_A0(arc, buf, vertex_count);
#else
        DRAW_ARC_VERTICES(arc, buf, D_004F4610, vertex_count);
#endif
#ifdef ARC_MARKERS
        {
            /* DEBT(REG): The empty timing marker func_002B37A0 preserves $a0 across
             * the call in the original, so the compiler skips $a0 for this comparison. */
            register int below __asm__("$5") = vertex_count < 32;
            if (!below) {
                func_002B37A8();
                FLUSH_ARCS(1);
                func_002B37B0();
                vertex_count = 0;
            }
        }
#else
        if (vertex_count >= 32) {
            FLUSH_ARCS(1);
            vertex_count = 0;
        }
#endif
    next: ;
    }
    if (vertex_count) {
#ifdef ARC_MARKERS
        func_002B37A8();
#endif
        FLUSH_ARCS(0);
#ifdef ARC_MARKERS
        func_002B37B0();
#endif
    }
    D_006F2E60[1] += buf->total_vertices;
    D_006F2E60[4] += buf->total_vertices;
    d2_wait();
    func_002B39C0(0x1200);
}
