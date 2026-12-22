/* Shared arc renderer. A point or line-strip GIF packet is emitted for each active arc. */
#include "common.h"
#include "ffx/dma_channel.h"
#include "vu0.h"
#include "vu0_overlay.h"

typedef unsigned long u_long64;


static inline void d2_wait(void)
{
wait:
    if (*(volatile u32 *)0x1000A000 & 0x100) { /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
        goto wait; /* DEBT(GOTO): DMA polling loop; while loop likely original */
    }
}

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
extern u32 g_OpDrawStats[];
extern float eff_sin_t[]; /* eff_sin_t */
extern void *op_spr_alloc(s32 size);
extern void op_spr_free(s32 size);
extern u32 func_002DA610(s32, s32);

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
    OVL_GIF_DMA_KICK(p); \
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
    ArcBuffer *buf = op_spr_alloc(0x1200);
    int vertex_count;
    u32 arc_index;
    Arc *arc;
    u8 *p;
    s32 diff;
    OVL_LOAD_ROWS4(16, 17, 18, 19, matrix);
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
    OVL_ZERO_2(buf, 0x1020, 0x1030);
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
        OVL_ADDRESS_A0(eff_sin_t);
        func_002B37A0();
        OVL_PUT_ARC_SINE_A0(arc, buf, eff_sin_t, vertex_count);
#else
        OVL_PUT_ARC(arc, buf, eff_sin_t, vertex_count);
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
    g_OpDrawStats[1] += buf->total_vertices;
    g_OpDrawStats[4] += buf->total_vertices;
    d2_wait();
    op_spr_free(0x1200);
}
