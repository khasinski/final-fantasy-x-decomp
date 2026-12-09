/* Shared arc renderer. A point or line-strip GIF packet is emitted for each active arc. */
#include "common.h"
#include "vu0.h"

typedef unsigned long u_long64;

typedef struct DmaChanRegs {
    u8 pad0000[0x2000];
    u32 chcr;
    u8 pad2004[0x1C];
    u32 qwc;
    u8 pad2024[0xC];
    u32 tadr;
} DmaChanRegs;

static inline void d2_wait(void)
{
wait:
    /* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
    if (*(volatile u32 *)0x1000A000 & 0x100) {
        goto wait;
    }
}

static inline void d2_kick_kseg(void *tag, u8 *kseg)
{
    /* DEBT(REG): Keep tadr in $5 for the update dma->tadr = tadr. */
    register u32 tadr __asm__("$5") = (u8 *)tag - kseg;
    /* DEBT(REG): Keep dma in $2 for the assignment from (volatile DmaChanRegs *)0x10008000. */
    register volatile DmaChanRegs *dma __asm__("$2");
    /* DEBT(REG): preserve the DMA kick register setup shared by the overlay renderers. */
    u32 dummy;
    u32 chcr;
    /* DEBT(ORDER): Keep tadr live across this point. */
    __asm__ volatile("" : "+r"(tadr));
    dma = (volatile DmaChanRegs *)0x10008000;
    /* DEBT(ORDER): Keep dma live across this point. */
    __asm__ volatile("" : "+r"(dma));
    dummy = 4;
    chcr = 0x105;
    /* DEBT(ORDER): Keep dummy, chcr live across this point. */
    __asm__ volatile("" : "+r"(dummy), "+r"(chcr));
    dma->qwc = 0;
    dma->tadr = tadr;
    dma->chcr = chcr;
}

static inline void d2_kick(void *tag) { d2_kick_kseg(tag, (u8 *)0x80000000); }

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

typedef struct {
    u8 data[0x1000];
    s32 alpha, alpha_step, pad1008, pad100C, angle_step, segments;
    u8 pad1018[8];
    u32 pad1020, total_vertices, pad1028, pad102C;
    u32 buffer_index;
    u8 pad1034[12];
    u8 *start, *cur, *last;
    u8 pad104C[0xB4];
    u_long128 point_tag, strip_tag;
} ArcBuffer;

extern void func_002B37A0(void);
extern void func_002B37A8(void);
extern void func_002B37B0(void);
extern u32 D_003F395C;
extern u32 D_006F2E60[];
extern float D_004F4610[]; /* eff_sin_t */
extern void *func_002B3888(s32 size);
extern void func_002B39C0(s32 size);
extern u32 func_002DA610(s32, s32);
extern void func_002DBA28(u32, u32);

/* Load the sine and cosine of a 12-bit angle into the X/Z lanes. */
static inline void load_angle(long angle, float *table)
{
    /* DEBT(REG): Keep shifted in $2 for the value (unsigned long)angle << 2. */
    register unsigned long shifted __asm__("$2") = (unsigned long)angle << 2;
    /* DEBT(REG): Keep x in $2 for the assignment from 0x3ffc. */
    register s32 x __asm__("$2");
    /* DEBT(REG): Keep z in $3 for the assignment from (x + 4096) & 0x3ffc. */
    register s32 z __asm__("$3");
    /* DEBT(REG): Keep packed in $3 for the VU0_QMTC2 operands. */
    register u_long128 packed __asm__("$3");
    /* DEBT(REG): Keep sines in $4 for the MIPS_ADD operands. */
    register float *sines __asm__("$4") = table;
    /* DEBT(FAKE): The empty template supplies x through the constrained inputs shifted. */
    __asm__("" : "=r"(x) : "0"(shifted));
    x &= 0x3ffc;
    z = (x + 4096) & 0x3ffc;
    /* DEBT(FAKE): MIPS_ADD explicitly selects the instruction for x, x, sines. */
    MIPS_ADD(x, x, sines);
    /* DEBT(FAKE): MIPS_ADD explicitly selects the instruction for z, z, sines. */
    MIPS_ADD(z, z, sines);
    x = *(u32 *)x;
    z = *(u32 *)z;
    __asm__ volatile("ppacw %0, %1, %2" : "=r"(packed) : "r"(z), "r"(x));
    VU0_QMTC2(30, packed);
}

static inline void scale_arc(void)
{
    VU0_OP("vmul.xz $vf31, $vf30, $vf31");
    VU0_OP("vmulw.xz $vf31, $vf31, $vf31w");
}

/* Project the arc vertex and expand its packed color to GS register lanes. */
static inline void write_vertex(u8 *out_arg, Arc *arc_arg, ArcBuffer *buf)
{
    /* DEBT(REG): Keep out in $9 for the VU0_SQC2 operands. */
    register u8 *out __asm__("$9") = out_arg;
    /* DEBT(REG): Keep arc in ARC_REG for the MMI_OP2Z operands. */
    register Arc *arc __asm__(ARC_REG) = arc_arg;
    /* DEBT(REG): Keep col in $2 for the MMI_OP2Z operands. */
    register u_long128 col __asm__("$2");
    /* DEBT(ORDER): Require out, arc at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(out), "r"(arc));
    VU0_OP("vmulax.xyzw ACC, $vf16, $vf31x");
    VU0_OP("vmadday.xyzw ACC, $vf17, $vf31y");
    VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf31z");
    VU0_OP("vmaddw.xyzw $vf31, $vf19, $vf0w");
    VU0_OP("vdiv Q, $vf0w, $vf31w");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf31, $vf31, Q");
    VU0_OP("vftoi4.xyz $vf31, $vf31");
    VU0_SQC2(31, 16, out);
    *(s32 *)(out + 28) = 0;
    MMI_OP2Z("pextlb", col, arc->color);
    MMI_OP2Z("pextlh", col, col);
    *(u_long128 *)out = col;
    {
        /* DEBT(REG): Keep alpha in $2 for the assignment to out[12]. */
        register int alpha __asm__("$2") = *(s8 *)&buf->alpha;
        /* DEBT(ORDER): Keep alpha live across this point. */
        __asm__("" : "+r"(alpha));
        out[12] = alpha;
    }
}

/* Finalize the GIF packet and submit its DMA chain. Full buffers alternate between scratch pages. */
static inline void flush(ArcBuffer *buf, int vertex_count, int swap_buffers)
{
    /* DEBT(REG): Keep start in $7 for the assignment from buf->last. */
    register u8 *start __asm__("$7");
    /* DEBT(REG): Keep cur in $2 for the update cur = buf->cur. */
    register u8 *cur __asm__("$2");
    /* DEBT(REG): Keep diff in $6 for the assignment from cur - start. */
    register s32 diff __asm__("$6");
    /* DEBT(REG): Keep buffer_index in $6 for the update buffer_index = buf->buffer_index. */
    register u32 buffer_index __asm__("$6");
    /* DEBT(REG): Keep total in TOTAL_REG for the assignment from buf->total_vertices. */
    register u32 total __asm__(TOTAL_REG);
    start = buf->last;
    *(u32 *)start |= 0x8000;
    /* DEBT(ORDER): Prevent memory operations from moving across this point. */
    __asm__ volatile("" : : : "memory");
    start = buf->start;
    cur = buf->cur;
    diff = cur - start;
    /* DEBT(ORDER): Keep diff live across this point. */
    __asm__ volatile("" : "+r"(diff));
    start -= 16;
    MMI_SQ_ZERO(0, start);
    {
        s32 neg1;
        s32 qwc;
        /* DEBT(REG): Keep hi in $4 for the assignment from 0x70000000. */
        register u32 hi __asm__("$4");
        /* DEBT(REG): Keep tag in $6 for the assignment from (qwc >> 4) + hi. */
        register u32 tag __asm__("$6");
        /* DEBT(REG): only the mid-buffer path holds the comparison value in v0. */
        if (swap_buffers) {
            /* DEBT(REG): Keep loop_neg1 in $2 for the assignment to neg1. */
            register s32 loop_neg1 __asm__("$2") = -1;
            /* DEBT(ORDER): Keep loop_neg1 live across this point. */
            __asm__ volatile("" : "+r"(loop_neg1));
            neg1 = loop_neg1;
        } else {
            neg1 = -1;
            /* DEBT(ORDER): Keep neg1 live across this point. */
            __asm__ volatile("" : "+r"(neg1));
        }
        qwc = diff + 15;
        /* DEBT(ORDER): Keep qwc live across this point. */
        __asm__ volatile("" : "+r"(qwc));
        hi = 0x70000000;
        if (diff > neg1)
            qwc = diff;
        tag = (qwc >> 4) + hi;
        *(u32 *)start = tag;
    }
    if (swap_buffers)
        buffer_index = buf->buffer_index;
    total = buf->total_vertices;
    d2_wait();
    d2_kick(start);
    if (swap_buffers) {
        /* DEBT(REG): Keep new_total in $3 for the assignment from total + vertex_count. */
        register int new_total __asm__("$3");
        /* DEBT(ORDER): Keep buffer_index, total live across this point. */
        __asm__ volatile("" : "+r"(buffer_index), "+r"(total));
        buffer_index = (buffer_index + 1) & 1;
        new_total = total + vertex_count;
        buf->total_vertices = new_total;
        buf->buffer_index = buffer_index;
        buf->start = buf->cur = buf->data + (buffer_index << 11);
    } else {
        /* DEBT(REG): Keep new_total in $6 for the assignment from total + vertex_count. */
        register int new_total __asm__("$6");
        /* DEBT(ORDER): Keep total live across this point. */
        __asm__ volatile("" : "+r"(total));
        new_total = total + vertex_count;
        buf->total_vertices = new_total;
    }
}

void DRAW_ARCS(ArcList *list, u8 *effect, float *matrix, int paused)
{
    ArcBuffer *buf = func_002B3888(0x1200);
    /* DEBT(REG): the VU loop carries its arc, packet cursor, and counts in these registers. */
    /* DEBT(REG): Keep arc_index in ARC_INDEX_REG for the assignment from 0. */
    register u32 arc_index __asm__(ARC_INDEX_REG);
    /* DEBT(REG): Keep vertex_count in VERTEX_COUNT_REG for the assignment from 0. */
    register int vertex_count __asm__(VERTEX_COUNT_REG);
    /* DEBT(REG): Keep arc in ARC_REG for the assignment from list->arcs. */
    register Arc *arc __asm__(ARC_REG);
    VU0_LQC2(16, 0, matrix);
    VU0_LQC2(17, 16, matrix);
    VU0_LQC2(18, 32, matrix);
    VU0_LQC2(19, 48, matrix);
    *(u_long64 *)buf->data = 0x70000002;
    *(u_long64 *)(buf->data + 8) = 0;
    *(u_long64 *)(buf->data + 16) = 0x1000000000008001UL;
    *(u_long64 *)(buf->data + 24) = 0xEEEEEEEEUL;
    *(u32 *)(buf->data + 32) = effect[0xC2];
    *(u32 *)(buf->data + 36) = effect[0xC3];
    *(u_long64 *)(buf->data + 40) = 0x42;
    func_002DA610(0, 0);
    func_002DBA28(D_003F395C, (u32)buf | 0x80000000);
    func_002DA610(0, 0);
    {
        /* DEBT(REG): Keep point in $3 for the value 0x2024400000000001UL. */
        register u_long64 point __asm__("$3") = 0x2024400000000001UL;
        /* DEBT(REG): Keep line in $2 for the assignment from 0x2025400000000001UL. */
        register u_long64 line __asm__("$2");
        /* DEBT(REG): Keep reglist in $4 for the assignment from 0x41. */
        register u_long64 reglist __asm__("$4");
        /* DEBT(REG): Keep tags in $7 for the assignment from reglist. */
        register u_long64 *tags __asm__("$7") = (u_long64 *)&buf->point_tag;
        /* DEBT(ORDER): Keep point, tags live across this point. */
        __asm__ volatile("" : "+r"(point), "+r"(tags));
        *(u_long64 *)&buf->point_tag = point;
        reglist = 0x41;
        /* DEBT(ORDER): Keep reglist live across this point. */
        __asm__ volatile("" : "+r"(reglist));
        line = 0x2025400000000001UL;
        /* DEBT(ORDER): Keep line live across this point. */
        __asm__ volatile("" : "+r"(line));
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile u_long64 *)tags)[3]. */
        ((volatile u_long64 *)tags)[3] = reglist;
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile u_long64 *)tags)[2]. */
        ((volatile u_long64 *)tags)[2] = line;
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile u_long64 *)tags)[1]. */
        ((volatile u_long64 *)tags)[1] = reglist;
    }
    MMI_SQ_ZERO(0x1020, buf);
    MMI_SQ_ZERO(0x1030, buf);
    buf->cur = buf->start = buf->data + 16;
    arc = list->arcs;
    arc_index = 0;
    /* DEBT(ORDER): Keep arc, arc_index live across this point. */
    __asm__ volatile("" : "+r"(arc), "+r"(arc_index));
    vertex_count = 0;
    if (list->count) {
        do {
            /* DEBT(REG): Keep angle in $10 for the assignment from arc->phase. */
            register long angle __asm__("$10");
            /* DEBT(REG): Keep segments in $8 for the assignment from 0. */
            register int segments __asm__("$8");
            /* DEBT(REG): Keep subdivision in $6 for the assignment from rounded >> 4. */
            register int subdivision __asm__("$6");
            /* DEBT(REG): Keep sweep in $5 for the update sweep = arc->sweep. */
            register int sweep __asm__("$5");
            /* DEBT(REG): Keep sines in $4 for the assignment from D_004F4610. */
            register float *sines __asm__("$4");
            /* DEBT(REG): Keep out in $9 for the assignment from buf->cur. */
            register u8 *out __asm__("$9");
            if (arc->fade_in) {
                buf->alpha = (8 - arc->fade_in) * 16;
                if (!paused)
                    arc->fade_in--;
            } else {
                if (!arc->lifetime)
                    goto next;
                if (arc->lifetime < 16)
                    buf->alpha = arc->lifetime * 8;
                else {
                    int full = 128;
                    /* DEBT(ORDER): Keep full live across this point. */
                    __asm__("" : "+r"(full));
                    buf->alpha = full;
                }
                if (!paused)
                    arc->lifetime--;
            }
            if (!paused)
                arc->phase += arc->phase_step;
            {
                /* DEBT(REG): Keep phase in $4 for the assignment from 0xfff. */
                register int phase __asm__("$4") = (u16)arc->phase;
                /* DEBT(REG): Keep rounded in $3 for the assignment from sweep + 15. */
                register int rounded __asm__("$3");
                int negative = -1;
                sweep = arc->sweep;
                /* DEBT(ORDER): Keep negative live across this point. */
                __asm__("" : "+r"(negative));
                {
                    /* DEBT(REG): Keep nonnegative in $2 for the test (nonnegative). */
                    register int nonnegative __asm__("$2") = sweep > negative;
                    rounded = sweep + 15;
                    /* DEBT(ORDER): Keep rounded live across this point with nonnegative available. */
                    __asm__("" : "+r"(rounded) : "r"(nonnegative));
                    if (nonnegative)
                        rounded = sweep;
                }
                phase &= 0xfff;
                arc->phase = phase;
                subdivision = rounded >> 4;
            }
            if (!subdivision) {
                /* DEBT(ORDER): Keep subdivision live across this point. */
                __asm__("" : "+r"(subdivision));
                buf->segments = 0;
            } else {
                if (subdivision >= 64)
                    subdivision = 32;
                {
                    /* DEBT(REG): Keep step in $2 for the assignment from sweep / subdivision. */
                    register int step __asm__("$2");
                    int delta;
                    buf->segments = subdivision;
                    step = sweep / subdivision;
                    delta = 128 / subdivision;
                    /* DEBT(ORDER): Require step, delta at this point to constrain instruction scheduling. */
                    __asm__("" : : "r"(step), "r"(delta));
                    buf->angle_step = step;
                    /* DEBT(ORDER): Keep delta live across this point with buf->angle_step available. */
                    __asm__("" : "+r"(delta) : "m"(buf->angle_step));
                    buf->alpha_step = -delta;
                }
            }
            sines = D_004F4610;
            /* DEBT(ORDER): Keep sines live across this point. The memory clobber also constrains loads and stores. */
            __asm__ volatile("" : "+r"(sines) : : "memory");
#ifdef ARC_MARKERS
            /* The empty retail marker preserves the sine table in a0. */
            VU0_OP_NR("nop");
            func_002B37A0();
            /* DEBT(FAKE): The empty template supplies sines without an instruction defining the output. */
            __asm__("" : "=r"(sines));
#endif
            out = buf->cur;
            buf->last = out;
            /* DEBT(ORDER): Keep out live across this point. The memory clobber also constrains loads and stores. */
            __asm__ volatile("" : "+r"(out) : : "memory");
            segments = buf->segments;
            angle = arc->phase;

            if (segments) {
                *(u_long128 *)out = buf->strip_tag;
                out[0] = segments;
                out += 16;
                {
                    /* DEBT(REG): Keep angle_step in $7 for the update angle_step = buf->angle_step. */
                    register int angle_step __asm__("$7");
                    VU0_LQC2(28, 0, arc);
                    angle_step = buf->angle_step;
                    /* DEBT(ORDER): Keep angle_step live across this point. */
                    __asm__("" : "+r"(angle_step));
                    do {
                        int alpha;
                        /* DEBT(ORDER): Keep angle live across this point with angle_step available. */
                        __asm__ volatile("" : "+r"(angle) : "r"(angle_step));
                        load_angle(angle, sines);
                        VU0_OP("vmove.xyzw $vf31, $vf28");
                        scale_arc();
                        write_vertex(out, arc, buf);
                        out += 32;
                        /* DEBT(ORDER): Keep out live across this point. */
                        __asm__ volatile("" : "+r"(out));
                        vertex_count++;
                        /* DEBT(FAKE): MIPS_ADD explicitly selects the instruction for angle, angle, angle_step. */
                        MIPS_ADD(angle, angle, angle_step);
                        {
                            /* DEBT(REG): Keep strength in $2 for the MIPS_ADD operands. */
                            register int strength __asm__("$2") = buf->alpha,
                                                  /* DEBT(REG): Keep delta in $3 for the MIPS_ADD operands. */
                                                  delta __asm__("$3") = buf->alpha_step;
                            /* DEBT(FAKE): MIPS_ADD explicitly selects the instruction for alpha, strength, delta. */
                            MIPS_ADD(alpha, strength, delta);
                        }
                        if (alpha < 0) {
                            alpha = 0;
                            /* DEBT(ORDER): Keep alpha live across this point. */
                            __asm__("" : "+r"(alpha));
                        }
                        /* DEBT(ORDER): Keep alpha live across this point. */
                        __asm__ volatile("" : "+r"(alpha));
                        buf->alpha = alpha;
                        /* DEBT(ORDER): Keep segments live across this point. The memory clobber also constrains loads and stores. */
                        __asm__ volatile("" : "+r"(segments) : : "memory");
                    } while (--segments);
                }
                /* DEBT(ORDER): Keep out live across this point. */
                __asm__ volatile("" : "+r"(out));
            } else {
                /* DEBT(ORDER): Keep segments, angle live across this point. */
                __asm__ volatile("" : "+r"(segments), "+r"(angle));
                VU0_LQC2(31, 0, arc);
                load_angle(angle, sines);
                scale_arc();
                *(u_long128 *)out = buf->point_tag;
                /* DEBT(ORDER): Keep out live across this point. */
                __asm__ volatile("" : "+r"(out));
                out += 16;
                write_vertex(out, arc, buf);
                out += 32;
                /* DEBT(ORDER): Keep out live across this point. */
                __asm__ volatile("" : "+r"(out));
                vertex_count++;
            }
            /* DEBT(ORDER): Prevent memory operations from moving across this point. */
            __asm__ volatile("" : : : "memory");
            /* DEBT(ORDER): Keep arc_index live across this point. */
            __asm__("" : "+r"(arc_index));
            buf->cur = out;
            /* DEBT(ORDER): Prevent memory operations from moving across this point. */
            __asm__ volatile("" : : : "memory");
            {
                /* DEBT(REG): Keep below_batch_size in $5 for the test (!below_batch_size). */
                register int below_batch_size __asm__("$5") = vertex_count < 32;
                if (!below_batch_size) {
#ifdef ARC_MARKERS
                    func_002B37A8();
#endif
                    flush(buf, vertex_count, 1);
                    vertex_count = 0;
#ifdef ARC_MARKERS
                    func_002B37B0();
#endif
                }
            }
        next:
            {
                /* DEBT(REG): Keep next_arc in NEXT_ARC_REG for the assignment to arc. */
                register Arc *next_arc __asm__(NEXT_ARC_REG) = arc + 1;
                /* DEBT(REG): Keep next_index in NEXT_INDEX_REG for the assignment from arc_index + 1. */
                register u32 next_index __asm__(NEXT_INDEX_REG);

                next_index = arc_index + 1;
                /* DEBT(ORDER): Keep next_arc, next_index live across this point. */
                __asm__ volatile("" : "+r"(next_arc), "+r"(next_index));
                arc_index = next_index;
                arc = next_arc;
            }
        } while (arc_index < list->count);
    }
    if (vertex_count) {
#ifdef ARC_MARKERS
        func_002B37A8();
#endif
        flush(buf, vertex_count, 0);
#ifdef ARC_MARKERS
        func_002B37B0();
#endif
    }
    D_006F2E60[1] += buf->total_vertices;
    D_006F2E60[4] += buf->total_vertices;
    d2_wait();
    func_002B39C0(0x1200);
}
