/* tu_323 0x2ac750-0x2ae320: low; ~opp (config/tu_map.tsv) */
#include "common.h"
#include "ffx/haze.h"
#include "ffx/gs_env.h"
#include "opp_vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_vector.h"
#include "ffx/op_sif_ext.h"
#include "opp_anim.h"

VU0_CHECK_OFFSET(ScriptSub, params[0].w, 0x3C);
VU0_CHECK_OFFSET(ScriptSub, params[1], 0x40);
VU0_CHECK_OFFSET(ScriptSub, pos, 0x90);
VU0_CHECK_OFFSET(ScriptThread, result.shape.color, 4);
VU0_CHECK_OFFSET(ScriptThread, m40, 0x40);
VU0_CHECK_OFFSET(ScriptThread, m80, 0x80);
VU0_CHECK_OFFSET(ScriptThread, mC0, 0xC0);
VU0_CHECK_OFFSET(ScriptThread, m2C0, 0x2C0);
VU0_CHECK_OFFSET(AnimWork, scale, 0xC);
VU0_CHECK_OFFSET(AnimWork, position, 0x10);
VU0_CHECK_OFFSET(AnimWork, velocity, 0x20);
VU0_CHECK_OFFSET(AnimWork, acceleration.parts.angle, 0x3C);

extern float g_OpCameraMatrix[];
extern float g_OpScreenMatrix[];

void opp_main(u16 id)
{
    ScriptThread *th = op_spr_alloc(0x400);
    OpusPool *r = D_0054D5E8[id];
    ScriptSub *base = r->slots.subs;
    s16 *seq;
    s32 i;
    s32 cursor;
    ScriptSub *sub;
    u32 c;

    MMI_SQ_ZERO(0, &th->yieldTicks);
    if ((g_OpRuntimeState.pauseMasks[0] & g_OpRuntimeState.pauseMasks[1]) || Sg_GetCurExecFrames() == 0) {
        th->updatesPaused = 1;
    } else {
        th->updatesPaused = 0;
    }
    if (MsBattleChrStart()) {
        th->inBattle = 1;
    }
    OPP_COPY_MATRIX(th->localMatrix, g_OpCameraMatrix);
    OPP_COPY_MATRIX(th->m2C0, g_OpScreenMatrix);
    seq = r->slots.draw_list;
    for (i = seq[th->listCursor]; i >= 0; i = seq[(s16)cursor]) {
        th->slotIndex = i;
        sub = &base[i];
        th->sub = sub;
        if (sub->matrixFlags & OPUS_ALT_MATRIX) {
            OPP_COPY_MATRIX(th->m2C0, g_OpViewScreenMatrix);
        }
        c = sub->drawSelector;
        if (c & OPUS_POOL_DRAW) {
            /* DEBT(REG): Load the draw table in the indirect call register. */
            register OpusDrawHandler *draw __asm__("$2") = r->callbacks->draw;
            draw[c & 0x7F](th, r);
        } else {
            g_OppDrawHandlerTable[c](th, r);
        }
        cursor = (u16)th->listCursor + 1;
        th->listCursor = cursor;
        if (sub->matrixFlags & OPUS_ALT_MATRIX) {
            OPP_COPY_MATRIX(th->m2C0, g_OpScreenMatrix);
        }
    }
    op_spr_free(0x400);
}


void op_rot_m(void *a, void *b, void *c);
void op_rot_m_z(Vec4 *dst, const Vec4 *src, float angle);
float MsGetChrGround(int id);
void op_apply_m_w1(Vec4 *dst, const Vec4 *matrix, const Vec4 *src);
void op_mul_m(void *a, void *b, void *c);
void op_xyz_scale(float *dst, const Vec4 *src, float scale);

void opp_anm(ScriptThread *thread, OpusPool *b)
{
    ScriptSub *sub = thread->sub;
    ShapeDrawParams *dst = &thread->result.shape;
    s8 *t;
    s32 h;
    float scale;
    float rot;
    uptr r3;

    dst->color.word = sub->data.draw.color.word;
    h = sub->data.draw.playback.anim.scale;
    scale = h;
    h = sub->data.draw.playback.anim.rotation;
    rot = h;
    t = (s8 *)sub->a8.ub;
    switch (t[0]) {
    case 1:
        scale = sub->params[0].w;
        break;
    case 2:
        OPP_CLAMP_ALPHA(sub, 0, dst, r3)
        break;
    }
    switch (t[1]) {
    case 1:
        scale = sub->params[1].w;
        break;
    case 2:
        OPP_CLAMP_ALPHA(sub, 1, dst, r3)
        break;
    }
    {
        u32 flags = sub->data.draw.flags;
        u32 offsets = sub->data.draw.textureOffsets.packed;
        dst->flags = flags;
        thread->result.words[2] = offsets;
    }
    op_unit_m_scale(thread->m80, scale * 0.000244140625f);
    if (t[2] != 0) {
        op_rot_m(thread->m80, thread->m80, sub->params[0].xyz);
    } else if (rot != 0.0f) {
        op_rot_m_z((Vec4 *)thread->m80, (Vec4 *)thread->m80, rot);
    }
    OPP_COPY_SUB_POS_TO_M40(thread, sub);
    {
        void *local = opus_local_get(thread, sub);
        op_apply_m_w1((Vec4 *)thread->m80[3], local, (Vec4 *)thread->m40);
    }
    if (sub->data.draw.flags & 0x100) {
        thread->m80[3][0] += sub->params[0].xyz[0] * 0.0625f;
        thread->m80[3][1] += sub->params[0].xyz[1] * 0.0625f;
        thread->m80[3][2] += sub->params[0].xyz[2] * 0.0625f;
    }
    op_mul_m(thread->mC0, thread->m2C0, thread->m80);
    dst->matrix = thread->mC0;
    dst->packet = b->packetCursor;
    if (sub->data.draw.params.half[1] != 0) {
        dst->secondMatrix = thread->scratch.matrix;
        op_m_copy(thread->scratch.matrix, thread->m80);
        thread->scratch.matrix[3][2] += (float)sub->data.draw.params.half[1] * 0.0625f;
        op_mul_m(thread->scratch.matrix, thread->m2C0, thread->scratch.matrix);
    } else {
        dst->secondMatrix = 0;
    }
    dst->params.otIndex = sub->data.draw.params.half[0];
    if (thread->updatesPaused == 0) {
        ShapeAnimation *a = sub->data.draw.playback.anim.animation;
        sub->data.draw.playback.anim.delay -= sub->data.draw.playback.anim.tick;
        if ((s16)sub->data.draw.playback.anim.delay == 0) {
            u32 n;
            ShapeFrame *e;
            sub->data.draw.playback.anim.index++;
            n = sub->data.draw.playback.anim.index;
            if ((s32)n >= a->frameCount) {
                if ((a->frames + (u16)(n - 1))->flags & 0x80) {
                reset:
                    sub->data.draw.playback.anim.index = 0;
                    n = 0;
                } else {
                    if (sub->data.draw.flags & 0x8000) {
                        goto reset; /* DEBT(GOTO): both restarts share this block */
                    }
                    opus_draw_off(&b->slots, thread->slotIndex);
                    --thread->listCursor;
                    sub->flags.events |= 0x8000;
                    return;
                }
            }
            e = &a->frames[n];
            __asm__("" : "+r"(e)); /* DEBT(ORDER): Compute the frame address before storing it in the slot. */
            sub->data.draw.playback.anim.current = e;
            sub->data.draw.playback.anim.packet = (OpShapePacket *)(e->offset + (sptr)a);
            e = (ShapeFrame *)(uptr)(u16)e->duration; /* DEBT(TYPE): the frame pointer variable is reused to hold the frame duration so it stays in v0 */
            sub->data.draw.playback.anim.delay = (u32)(uptr)e;
        }
    }
    if (!(owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask)) {
        b->packetCursor = op_shape_draw(sub->data.draw.playback.anim.packet, dst);
    }
}


/* Keep byte offsets separate where the index calculation is interleaved with VU setup. */
#define TRAIL_POINT_AT(base, offset) ((OpFifoPoint *)((u8 *)(base) + (offset)))

typedef struct {
    float scale;
    float scaleStep;
    u32 phase;
    u32 pad0C;
    union {
        u32 packed;
        float channels[4];
    } color;
    float colorStep[4];
} OppTrailDrawState;

/* DEBT(CAST): A byte pointer load keeps the pool spill after the slot lookup. */
#define TRAIL_SLOT(th) ((ScriptSub *)*(u8 **)((u8 *)(th) + offsetof(ScriptThread, sub)))

/* The two callbacks keep the draw state in different saved registers.
 * Expand the VU blocks in place to preserve those operands. */
#define DRAW_TRAIL_SEGMENT(outPacket, w, sub, buffer, th, reg3, reg4) { \
    OpShapePacket *md; \
    u32 c; \
    { \
        u32 fr = (w)->phase; \
        u32 dv = (sub)->data.draw.playback.yodare.count; \
        u32 r; \
        fr >>= 8; \
        r = fr % dv; \
        (reg3) = (uptr)(sub)->data.draw.playback.yodare.packets; \
        md = ((OpShapePacket **)(reg3))[r]; \
    } \
    __asm__(""); /* DEBT(ORDER): Select the frame before reloading the draw buffer. */ \
    (reg4) = (__typeof__(reg4))(*(u8**)&(buffer)); /* DEBT(ORDER): Reload the saved draw pointer at the color transfer. */ \
    OPP_TRAIL_COLOR_NEXT(w, buffer, reg4, c); \
    (outPacket) = op_shape_draw(md, &(th)->result.shape); \
}

#define INIT_TRAIL_COLOR(w, start, end, count, first, reg3) { \
    u32 firstColor; \
    firstColor = (start)->data.draw.color.word; \
    (reg3) = (end)->data.draw.color.word; \
    (w)->color.packed = firstColor; \
    OPP_TRAIL_COLOR_RAMP(w, firstColor, reg3, count, first); \
}

/* DEBT(FAKE): values the original keeps in stack slots (spilled by its register allocator) and reloads at each use.
 * Not volatile: the epilogue sharing of the early returns depends on plain memory accesses. */
typedef struct {
    u8 *b;
    u8 *dst;
    OpFifoPoint *base;
    void *l;
    s32 i;
    s32 j;
    u32 k;
    s32 n;
} AcdSpill;
/* DEBT(FAKE): empty asm statement that makes the compiler forget the spill-slot contents (forces the reload) */
#define ACD_MEM() __asm__("" : : : "memory")
/* DEBT(FAKE): read of a spill slot (reload at this use) */
#define ACD_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define ACD_SEQ() __asm__("")
/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for assembler delay-slot control, explicit nop padding. */
void opp_anm_sippo(ScriptThread *th_, OpusPool *b_)
{
    AcdSpill sp;
    register ScriptThread *th __asm__("$17") = th_; /* DEBT(REG): Keep the thread in s1 across matrix and draw calls. */
    ScriptSub *sub;
    OpPointFifo *res;
    register OppTrailDrawState *w __asm__("$19"); /* DEBT(REG): Keep the scale and color state in s3 throughout the loop. */
    register sptr n0 __asm__("$16"); /* DEBT(REG): Keep the initial sample count and segment matrix in s0. */
    register u8 *m2C0 __asm__("$18"); /* DEBT(REG): Hold the projection matrix in s2 across calls. */
    u32 idx;
    u8 *pkt; /* not pinned: $30 (frame pointer) liveness is not tracked for explicit register variables */
    float t;
    float dt;
    ScriptSub *other;
    s32 a2;
    register sptr a1 __asm__("$5"); /* DEBT(REG): Pass the starting sample through a1 to VU0. */
    float f3;
    u32 cnt;
    u8 *rv;
    register u32 r2 __asm__("$2");
    register uptr r3 __asm__("$3");
    register uptr a0 __asm__("$4");
    float f0;
    float f2;

    sub = TRAIL_SLOT(th);
    sp.b = (u8 *)b_;
    {
        a1 = sub->flags.drawOffMask;
        r3 = sub->characterId;
        MIPS_HI(a0, owu_chr_drawoff_back);
        MIPS_LO(a0, a0, owu_chr_drawoff_back);
        if (*(u8 *)(r3 + a0) & a1) {
            return;
        }
    }
    res = sub->work.fifo;
    {
        u32 k;
        ScriptSub *o;
        u32 h;
        k = 0x70000000;
        sp.k = k;
        ACD_MEM();
        a0 = (uptr)sp.b;
        a1 = (sptr)res->points;
        k |= 0x3F00;
        o = ((OpusPool *)a0)->slots.subs;
        sp.base = (OpFifoPoint *)a1;
        sp.k = k;
        h = res->parameter;
        ACD_SEQ();
        cnt = res->count;
        ACD_SEQ();
        other = o + h;
    }
    if (cnt == 0) {
        return;
    }
    f3 = sub->params[0].xyz[0];
    a2 = (s32)f3;
    if (a2 <= 0) {
        return;
    }
    a1 = (s32)sub->params[1].w;
    {
        s32 nv = a2 - a1;
        sp.n = nv;
        n0 = nv;
        if (nv <= 0) {
            return;
        }
    }
    {
        u32 x;
        float s;
        register float zero __asm__("$f4"); /* DEBT(REG): Keep zero in f4 for the sample step test. */

        x = res->head;
        w = (OppTrailDrawState *)(th->scratch.bytes + 0x40);
        r3 = res->capacity;
        x -= cnt;
        s = sub->params[0].xyz[1];
        x = (x + 1) & 0xFFFF;
        a0 = x % r3;
        __asm__("" : "+r"(a0)); /* DEBT(ORDER): Keep the division remainder separate from the byte offset. */
        dt = s * 0.00390625f;
        zero = 0.0f;
        t = dt * f3;
        x = a0 << 4;
        MIPS_LOAD_WORD(a0, sp.base); /* DEBT(FAKE): reload of the spilled base pointer */
        r3 = (uptr)TRAIL_POINT_AT((OpFifoPoint *)a0, x);
        __asm__("" : "+r"(r3)); /* DEBT(ORDER): Compute the point address before loading its distance. */
        f2 = ((OpFifoPoint *)r3)->point.distance.value;
        if (zero < dt) {
            if (f2 < t) {
                dt = f2 / f3;
            }
        } else {
            dt = zero;
        }
        w->phase = sub->data.draw.playback.yodare.phase;
        w->scaleStep = (other->params[0].w - sub->params[0].w) / f3;
        w->scale = other->params[0].w - w->scaleStep * (float)a1;
    }
    {
        INIT_TRAIL_COLOR(w, other, sub, a2, a1, r3);
    }
    sp.dst = (u8 *)th;
    t = 0.0f;
    {
        void *l;
        u8 *m80;
        l = opus_local_get(th, sub);
        sp.l = l;
        {
            u8 *m40 = (u8 *)th->m40;
            __asm__("" :  : "r"(m40)); /* DEBT(ORDER): Prepare the matrix destination before the copy. */
            sp.i = 0;
            ACD_SEQ();
            sp.j = 0;
            op_m_copy(m40, l);
        }
        th->result.words[2] = 0;
        ACD_SEQ();
        th->result.shape.flags = 0x80;
        ACD_SEQ();
        m80 = (u8 *)th->m80;
        r2 = sub->data.draw.params.word;
        ACD_SEQ();
        th->result.shape.field18 = 0;
        *(u8 **)&th->result.shape.matrix = m80;
        *(u32 *)&th->result.shape.params.otIndex = r2;
        idx = res->head;
        a1 = (sptr)sp.b;
        pkt = ((OpusPool *)a1)->packetCursor;
    }
    if (n0 > 0) {
        u32 prev;
        OpFifoPoint *base;
        OpFifoPoint *q;

        for (a1 = res->capacity;; a1 = res->capacity) {
        search:
            prev = (u16)(idx - 1);
            {
                u32 r = prev % (u32)a1;
                base = ACD_V(OpFifoPoint *, sp.base);
                q = &base[r];
            }
            f2 = q->point.distance.value;
            if (t <= f2) {
                {
                    u32 kk = sp.k;
                    long z;
                    r2 = idx % (u32)a1;
                    r2 *= sizeof(OpFifoPoint);
                    r3 = (uptr)TRAIL_POINT_AT(base, r2);
                    __asm__("" : : "r"(kk)); /* DEBT(FAKE): preserve dead scratchpad address load in a0 */
                    OPP_TRAIL_LERP(th, r3, q, t, z);
                }
                n0 = (sptr)th->scratch.bytes;
                m2C0 = (u8 *)th->m2C0;
                op_unit_m_scale((u8 *)n0, w->scale * 0.000244140625f);
                op_apply_m_w1((Vec4 *)th->scratch.matrix[3], sp.l, (Vec4 *)th->mC0[3]);
                {
                    u8 *m80a = (u8 *)th;
                    m80a += 0x80;
                    op_mul_m(m80a, m2C0, (u8 *)n0); /* keep th->m80 un-CSE'd; direct th->m80 spills to 32(sp) (208B -> 224B frame) */
                }
                {
                    a0 = (u32)n0;
                    if (sub->data.draw.params.half[1] != 0) {
                        th->result.shape.secondMatrix = (u8 *)n0;
                        {
                            u8 *a2m;
                            s32 h;
                            float f1v;
                            f0 = 0.0625f;
                            __asm__ volatile("" : "+r"(a0) : "f"(f0)); /* DEBT(ORDER): Load the depth scale before the matrix arguments. */
                            a1 = (sptr)m2C0;
                            ACD_SEQ();
                            h = sub->data.draw.params.half[1];
                            a2m = (u8 *)a0;
                            f1v = th->scratch.matrix[3][2];
                            f2 = (float)h;
                            th->scratch.matrix[3][2] = f1v + f2 * f0;
                            op_mul_m((u8 *)a0, (u8 *)a1, a2m);
                        }
                    } else {
                        th->result.shape.secondMatrix = 0;
                    }
                }
                th->result.shape.packet = pkt;
                {
                    DRAW_TRAIL_SEGMENT(rv, w, sub, sp.dst, th, r3, a0);
                }
                t += dt;
                {
                    float f0v;
                    register float f1 __asm__("$f1"); /* DEBT(REG): Keep scaleStep in $f1 so f0v stays in $f0. */
                    register float f3t __asm__("$f3"); /* DEBT(REG): Plain (s32)f2 either hoists lwc1 $f1 above trunc.w.s or reuses $f1 with a barrier. */
                    s32 sh;
                    u32 e;
                    a1 = sp.i;
                    pkt = rv;
                    a1 += 1;
                    sp.i = a1;
                    ACD_SEQ();
                    f2 = sub->params[0].xyz[2];
                    f0v = w->scale;
                    MIPS_CVT_W_S(f3t, f2); /* DEBT(REG) */
                    /* DEBT(FAKE): Explicit MIPS_MFC1 after cvt.w.s keeps trunc/mfc1 ahead of w->scaleStep load (C cast reorders lwc1). */
                    MIPS_MFC1(sh, f3t);
                    f1 = w->scaleStep;
                    e = w->phase;
                    f0v -= f1;
                    ACD_SEQ();
                    a2 = sp.n;
                    sh <<= 1;
                    e -= sh;
                    a0 = a1 < a2;
                    ACD_SEQ();
                    w->phase = e;
                    w->scale = f0v;
                    if (a0) {
                        continue;
                    }
                }
                goto done; /* DEBT(GOTO): leaves both the segment and the search */
            }
            {
                u32 j1;
                r2 = sp.j;
                idx = prev;
                j1 = r2 + 1;
                r2 = res->count;
                ACD_SEQ();
                j1 &= 0xFFFF;
                sp.j = j1;
                if (j1 < r2) {
                    goto search; /* DEBT(GOTO): the next older point, same segment */
                }
                break;
            }
        }
    }
done:
    sub->data.draw.flags &= 0x4000;
    if (sub->data.draw.flags == 0) {
        sub->data.draw.playback.yodare.phase += 0x200;
    }
    {
        r3 = (uptr)sp.b;
        ((OpusPool *)r3)->packetCursor = pkt;
    }
}


/* A cell of the thread matrix whose second row counts the points that were clamped to the height limit. */
typedef union {
    float value;
    u32 count;
} TrailCell;

#define TRAIL_HITS(th) (((TrailCell *)(th)->m40[1])->count)
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define YOD_SEQ() __asm__("")
/* DEBT(ORDER): empty asm statement that keeps the memory accesses around it in order */
#define YOD_MEM() __asm__("" : : : "memory")
void opp_anm_yodare(ScriptThread *th, OpusPool *pool)
{
    ScriptSub *sub = th->sub;
    /* pool and the variables from other to left live on the stack, in the order of their declarations */
    ScriptSub *other;
    ShapeDrawParams *draw;
    void *packet;
    void *local;
    u16 passed;
    float *matrix;
    int left;
    OpPointFifo *fifo;
    OpFifoPoint *points;
    OpFifoPoint *point;
    OpFifoPoint *next;
    OpFifoPoint *current;
    OppTrailDrawState *state;
    float value; /* height limit, length of the trail, distance of a point, depth offset */
    float distance;
    float step;
    float total;
    u32 index;
    u32 previous;
    u32 color;
    u32 work;  /* the event flags, the packed end colour, the remainder of an index */
    u32 hits;
    int count;
    int first;
    int i;
    int more;
    u32 capacity;
    register u32 size __asm__("$5"); /* DEBT(REG): Keep the capacity that the hits are compared with in a1. */
    u16 *events;
    void *model;
    void *newPacket;
    register sptr n0 __asm__("$20"); /* DEBT(REG): Keep the segment count, then the projection matrix, in s4. */
    register u32 r2 __asm__("$2"); /* DEBT(REG): Keep a remainder, the reloaded segment count and the phase step in v0. */
    register u32 r5 __asm__("$5"); /* DEBT(REG): Keep the byte offset of a point in a1. */

    if (owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) {
        return;
    }
    other = opus_no_get(pool, sub, sub->a8.h);
    value = (s16)sub->a8.operands[1];
    fifo = sub->work.fifo;
    if (value >= 10000.0f) {
        value = 65536.0f;
    } else {
        value = MsGetChrGround(sub->characterId) + value * 0.0625f;
    }

    /* the second half of the table: the points of the ring, from the newest on, dragged along at a fixed distance */
    step = sub->params[1].w / fifo->capacity * 0.0625f;
    points = fifo->points;
    point = &points[2 * fifo->capacity - 1];
    index = fifo->head;
    distance = 0.0f;
    matrix = th->m40[0];
    op_xyz_scale(matrix, (Vec4 *)other->params[1].xyz, 0.00390625f);
    TRAIL_HITS(th) = 0;
    capacity = fifo->capacity;
    r2 = index % capacity;
    __asm__("" : : "r"(r2)); /* DEBT(ORDER): Keep the remainder separate from the shifted byte offset. */
    r5 = r2 * sizeof(OpFifoPoint);
    current = TRAIL_POINT_AT(points, r5);
    point->quad = current->quad;
    YOD_MEM();
    point->point.distance.value = distance;
    if (value <= point->point.y) {
        point->point.y = value;
        TRAIL_HITS(th)++;
        capacity = fifo->capacity;
    }
    i = 1;
    YOD_MEM();
    point--;
    distance += step;
    if (i < (int)capacity) {
        events = &sub->flags.events;
        size = fifo->capacity;
        total = other->params[0].xyz[0];
        do {
            OPP_TRAIL_FOLLOW(point, th, step, distance, value, TRAIL_HITS(th));
            OPP_TRAIL_NEXT_INDEX(i);
            distance += step;
            OPP_TRAIL_NEXT_POINT(point);
        } while (i < (int)capacity);
    } else {
        events = &sub->flags.events;
        size = fifo->capacity;
        total = other->params[0].xyz[0];
    }
    OPP_TRAIL_GET_HITS(hits, th, TRAIL_HITS(th));
    if (hits == size) {
        work = (s16)*events;
        work |= 1;
        *events = work;
    }

    count = (int)total;
    if (count <= 0) {
        return;
    }
    first = (int)other->params[1].w;
    left = count - first;
    n0 = left;
    if (left <= 0) {
        return;
    }
    point = &points[capacity];
    state = (OppTrailDrawState *)(th->scratch.bytes + 0x40);
    value = point->point.distance.value;
    step = other->params[0].xyz[1] / total * 0.0625f;
    distance = step * total;
    if (step > 0.0f) {
        if (value < distance) {
            step = value / total;
        }
    } else {
        step = 0.0f;
    }
    state->phase = sub->data.draw.playback.yodare.phase;
    state->scaleStep = (sub->params[0].w - other->params[0].w) / total;
    state->scale = sub->params[0].w - state->scaleStep * first;
    INIT_TRAIL_COLOR(state, sub, other, count, first, work);

    draw = &th->result.shape;
    distance = 0.0f;
    local = opus_local_get(th, sub);
    i = 0;
    passed = 0;
    op_m_copy(matrix, local);
    draw->flags = 0x80;
    draw->field18 = 0;
    draw->matrix = th->m80;
    *(s32 *)&draw->params.p0 = 0;
    *(s32 *)&draw->params.otIndex = 0;
    index = (u16)(fifo->capacity - 1);
    capacity = fifo->capacity;
    point = &points[capacity];
    packet = pool->packetCursor;
    if (n0 > 0) {
        for (;; capacity = fifo->capacity) {
        search:
            previous = (u16)(index - 1);
            next = &point[previous % capacity];
            value = next->point.distance.value;
            if (distance <= value) {
                u32 scratchpad = 0x70003F00;

                work = index % capacity;
                __asm__("" : : "r"(work)); /* DEBT(ORDER): Keep the remainder separate from the shifted byte offset. */
                r5 = work * sizeof(OpFifoPoint);
                current = TRAIL_POINT_AT(point, r5);
                OPP_TRAIL_LOAD_A(current);
                __asm__("" : : "r"(scratchpad)); /* DEBT(FAKE): preserve the dead scratchpad address load in v0 */
                OPP_TRAIL_LOAD_B(next);
                OPP_TRAIL_LOAD_T(distance);
                OPP_TRAIL_LERP_LOADED(th);
                n0 = (sptr)th->m2C0;
                op_unit_m_scale(th->scratch.matrix, state->scale * 0.000244140625f);
                op_apply_m_w1((Vec4 *)th->scratch.matrix[3], local, (Vec4 *)th->mC0[3]);
                op_mul_m(th->m80, (void *)n0, th->scratch.matrix);
                if (sub->data.draw.params.half[1] != 0) {
                    draw->secondMatrix = th->scratch.matrix;
                    value = sub->data.draw.params.half[1];
                    th->scratch.matrix[3][2] += value * 0.0625f;
                    op_mul_m(th->scratch.matrix, (void *)n0, th->scratch.matrix);
                } else {
                    draw->secondMatrix = 0;
                }
                draw->packet = packet;
                {
                    u32 frame = (state->phase >> 8) % sub->data.draw.playback.yodare.count;

                    model = sub->data.draw.playback.yodare.packets;
                    model = ((OpShapePacket **)model)[frame];
                }
                OPP_TRAIL_COLOR_NEXT(state, draw, draw, color);
                YOD_SEQ();
                newPacket = op_shape_draw(model, draw);
                YOD_SEQ();
                i++;
                YOD_SEQ();
                {
                    register float f2 __asm__("$f2"); /* DEBT(REG): Keep the phase step in f2 before conversion. */
                    register float f3t __asm__("$f3"); /* DEBT(REG): Transfer the converted phase step through f3. */

                    distance += step;
                    f2 = other->params[0].xyz[2];
                    packet = newPacket;
                    MIPS_CVT_W_S(f3t, f2); /* DEBT(REG) */
                    /* DEBT(FAKE): Explicit MIPS_MFC1 after cvt.w.s keeps trunc/mfc1 ahead of surrounding loads (C cast changes codegen). */
                    MIPS_MFC1(count, f3t);
                }
                r2 = left;
                __asm__("" : "+r"(r2)); /* DEBT(REG): Reload the segment count into v0. */
                more = i < (int)r2;
                state->scale -= state->scaleStep;
                r2 = count << 1;
                state->phase -= r2;
                if (more) {
                    continue;
                }
                goto done; /* DEBT(GOTO): leaves both the segment and the search */
            }
            index = previous;
            passed++;
            if (passed < fifo->count) {
                goto search; /* DEBT(GOTO): the next older point, same segment */
            }
            break;
        }
    }
done:
    sub->data.draw.flags &= 0x4000;
    if (sub->data.draw.flags == 0) {
        other->data.draw.playback.yodare.phase += 0x200;
    }
    pool->packetCursor = packet;
}


void *op_flash_ot(u8 *p, u32 col, u8 a2, u8 a3);

void opp_flash(ScriptThread *o, OpusPool *b)
{
    ScriptSub *t = o->sub;
    register int rgba __asm__("$6"); /* DEBT(REG): rgba in $6 holds the packed color returned by the vector calculation. */

    OPP_PACK_COLOR(rgba, t);
    b->packetCursor = op_flash_ot(b->packetCursor, rgba, t->a8.ub[0], t->a8.ub[1]);
}

void op_packet_add_ot_model(OpChain10 *pkt, int qwc, int prio, int unused);

/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define DTT_SEQ() __asm__("")

void opp_dtt(ScriptThread *th, OpusPool *b)
{
    ScriptSub *sub = th->sub;
    u16 *tp;
    GsEnvPacket *g;
    KeHazeArg *w;
    u8 *pkt;
    u32 c;
    s32 tbp;                    /* texture base: one of the two frame buffers */
    float sx;
    float sy;
    u32 swap;                   /* nonzero samples the other buffer */

    if (owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) {
        return;
    }
    tp = sub->a8.p;
    g = &g_GsEnvInitPacket;
    w = (KeHazeArg *)th->scratch.bytes;
    MMI_SQ_ZERO(0, w);
    {
        register float *dst __asm__("$5") = w->color; /* DEBT(REG): Prepare the floating-point color destination in a1. */
        register u32 *src __asm__("$4") = &sub->data.draw.color.word; /* DEBT(REG): Prepare the packed color source in a0. */
        w->pos[3] = 1.0f;
        OPP_UNPACK_COLOR(dst, src, c);
    }
    op_unit_m_scale(th->m80, 0.0625f);
    OPP_COPY_SUB_POS_TO_M40(th, sub);
    {
        void *local = opus_local_get(th, sub);
        op_apply_m_w1((Vec4 *)th->m80[3], local, (Vec4 *)th->m40);
    }
    *(u_long128 *)w->pos = *(u_long128 *)th->m80[3];
    w->pos[3] = 1.0f;
    op_unit_m(th->result.values[0]);
    op_rot_m(th, th, sub->params[0].xyz);
    MMI_SQ_ZERO(0x40, th);
    th->m40[0][2] = sub->params[1].w * 0.0625f;
    op_apply_m_w1((Vec4 *)th->m40, &th->result.vectors[0], (Vec4 *)th->m40);
    MMI_SQ_ZERO(0xB0, th);
    op_apply_m_w1(&th->result.vectors[0], (Vec4 *)th->m80, (Vec4 *)th->m40);
    {
        u64 frame;
        u32 dim;
        float scale;
        float ox;
        float oy;

        dim = tp[1];
        w->tbl = th->m2C0;
        w->mtx = th->m2C0;
        DTT_SEQ();
        sx = (float)(s32)dim * 0.0625f;
        scale = 0.00390625f;
        ox = th->result.vectors[0].x;
        DTT_SEQ();
        dim = tp[2];
        w->offset[0] = ox;
        sy = (float)(s32)dim;
        DTT_SEQ();
        frame = g->frame.ad.data;
        oy = th->result.vectors[0].y;
        frame &= 0x1FF;
        swap = tp[0];
        DTT_SEQ();
        w->offset[1] = oy;
        sy *= 0.0625f;
        tbp = (s32)frame;
        w->offset[2] = th->result.vectors[0].z;
        w->offset[3] = 0.0f;
        w->width = sx * sub->params[0].w * scale;
        w->height = sy * sub->params[0].w * scale;
    }
    if (swap != 0) {
        if (tbp == 0) {
            tbp = 0xD00;
        } else {
            tbp = 0;
        }
    } else {
        if (tbp != 0) {
            tbp = 0xD00;
        }
    }
    {
        KeHazeArg *arg = w;
        u64 tex0;
        u64 height = 0x200000000ULL; /* TH = 8 */

        tex0 = tbp | 0x24020000ULL;
        pkt = b->packetCursor;
        __asm__ volatile("" : "+r"(arg)); /* DEBT(ORDER): Prepare the haze argument before finishing TEX0. */
        tex0 |= height;
        w->tex0 = tex0;
        w->out = pkt + 0x10;
        w->scissor = g->scissor.ad.data;
        w->xyoffset = g->xyoffset.ad.data;
        KeHaze_InitDrawRegs(arg);
    }
    if (KeHaze_MkGifPk(w)) {
        u8 *end = w->out;
        b->packetCursor = end;
        op_packet_add_ot_model((OpChain10 *)pkt, (s32)(end - pkt) >> 4, w->depth / 0x3000, 0);
    }
}


extern OppAnimHandler g_OppAnimHandlerTable[];
extern float eff_sin_t[];
void opus_chara_root_m_get(void *dst, Chr *chr);
void opus_get_bone_matrix(void *dst, Chr *chr, int id);

typedef struct {
    OpusPool *b;
    u8 *pkt;
    s32 n;
} AmmSpill;
#define AMM_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define AMM_SEQ() __asm__("")

/* Convert radius, height and angle into vf16. Leave 1/16 in vf31.x for
 * the caller to apply after adding the optional finish position. */
static inline void oppPolarPosition(ScriptThread *th, AnimWork *e)
{
    u32 a;
    u32 k;
    float *tb;
    register uptr ix __asm__("$2"); /* DEBT(REG): Keep the sine and cosine addresses in v0 across the two loads. */
    register float f0 __asm__("$f0"); /* DEBT(REG): Use f0 for both radius products stored in the scratch vector. */
    float f1;
    union { float angle; u32 bits; } input;

    input.angle = e->position.parts.xyz[2];
    a = input.bits;
    VU0_FTOI0_INPLACE(a);
    tb = eff_sin_t;
    /* DEBT(FAKE): hides the table address so that only its `lui` half is shared with the reload below */
    __asm__("" : "+r"(tb));
    a &= 0xFFF;
    ix = a * sizeof(*tb);
    f0 = e->position.parts.xyz[0];
    ix += (uptr)tb;
    a += 0x400;
    f1 = *(float *)ix;
    a &= 0xFFF;
    ix = a * sizeof(*tb);
    f0 = f1 * f0;
    ix += (uptr)tb;
    th->mC0[0][0] = f0;
    f1 = *(float *)ix;
    AMM_SEQ(); /* DEBT(ORDER): Read cosine before reloading the radius. */
    f0 = e->position.parts.xyz[0];
    f0 = f1 * f0;
    th->mC0[0][2] = f0;
    f1 = e->position.parts.xyz[1];
    th->mC0[0][1] = f1;
    AMM_SEQ(); /* DEBT(ORDER): Store height before loading the conversion constant. */
    k = 0x3D800000;
    OPP_ANM_LOAD_POLAR(k, th);
}

void opp_anmm(ScriptThread *th_, OpusPool *b_)
{
    AmmSpill sp;
    ScriptThread *th = th_;
    register OppAnimList *hd __asm__("$22"); /* DEBT(REG): retain the list in s6 across dispatch. */
    AnimWork *e;
    ScriptSub *r;
    AnimWork *next; /* not pinned: $30 liveness is not tracked for explicit register variables */
    Vec4 *m100;
    Vec4 *mC0;
    Vec4 *m140;
    Chr *chr;
    s32 n;
    u32 cnt;
    u8 *pc;
    register uptr h4 __asm__("$2"); /* DEBT(REG): Reuse v0 for draw parameters, pool reload, and packet cursor. */
    OpusPool *bb;
    register uptr a1 __asm__("$5");
    register uptr r7 __asm__("$7");
    register u32 t0 __asm__("$8");

    /* DEBT(ORDER): two empty statements (no instruction): the first "sets" e at function entry and the second lists
     * it as an input. This gives the prologue's save of $s4 the same scheduling priority as the save of $s5 and so
     * the original order (sd s5, sd s4, move s5,a0, ...).
     * DEBT(REG): the second one also keeps the argument copy in the pinned register. */
    __asm__("" : "=r"(e));
    __asm__ volatile("" : "+r"(th) : "r"(e));
    sp.b = b_;
    {
        ScriptSub *sub = th->sub;
        hd = sub->a8.animations;
        th->yieldTicks = 0;
        e = hd->entries;
        {
            void *lm = opus_local_get(th_, sub);
            __asm__("" :  : "r"(lm)); /* DEBT(ORDER): Finish the local transform lookup before setting the copy destination. */
            op_m_copy(th->m40, lm);
        }
    }
    {
        ShapeDrawParams *draw = &th->result.shape;
        u8 *m80;
        th->result.words[2] = 0;
        AMM_SEQ(); /* DEBT(ORDER): Clear the draw parameters before setting the flags. */
        draw->flags = 0x80;
        AMM_SEQ(); /* DEBT(ORDER): Set the flags before computing the matrix address. */
        m80 = (u8 *)th->m80;
        h4 = hd->drawParams.word;
        n = 0;
        __asm__(""); /* DEBT(ORDER): Initialize the counter before storing the draw pointers. */
        draw->field18 = 0;
        draw->secondMatrix = m80;
        AMM_SEQ(); /* DEBT(ORDER): Write the secondary matrix pointer first. */
        *(u8 **)&draw->matrix = m80;
        th->result.words[3] = h4;
        h4 = (uptr)sp.b;
        cnt = hd->count;
        h4 = (uptr)((OpusPool *)h4)->packetCursor;
        sp.pkt = (u8 *)h4;
    }
    if (cnt == 0) {
        goto out; /* DEBT(GOTO): rotated loop; structured loop likely original */
    }
    /* DEBT(FAKE): an empty loop construct in front of the label gives it the 8-byte loop alignment of the original */
    do {
    } while (0);
top:
    pc = e->pc;
    {
        bb = sp.b;
        if (pc == 0) {
            goto empty; /* DEBT(GOTO): rotated loop; structured loop likely original */
        }
        {
            u32 h = e->subIndex;
            ScriptSub *slots = bb->slots.subs;
            r = &slots[h];
            if (th->updatesPaused != 0) {
                th->result.shape.color.word = e->position.parts.color.word;
                OPP_ANM_LOAD(16, e, position);
                n += 1;
                next = e + 1;
                sp.n = n;
                goto dispatch; /* DEBT(GOTO): rotated loop; structured loop likely original */
            }
        }
    }
    {
        if (--e->control.state.commandDelay == 0) {
            /* DEBT(FAKE): Split the callback table address so its high half is loaded before saving the iteration count. */
            u8 *tblhi;
            n += 1;
            MIPS_HI(tblhi, g_OppAnimHandlerTable); /* DEBT(FAKE) */
            sp.n = n;
            next = e + 1;
        again:
            {
                u32 op = *(u16 *)pc;
                u32 index;
                OppAnimHandler *slot;
                OpusPool *bb;
                ScriptThread *a0v;
                MIPS_LO(r7, tblhi, g_OppAnimHandlerTable);
                a0v = th;
                index = op & 0xFF;
                th->flags = op;
                index *= sizeof(OppAnimHandler);
                slot = (OppAnimHandler *)(index + r7);
                __asm__ volatile("" : "+r"(a0v)); /* DEBT(ORDER): prepare thread argument and slot address before loading pool. */
                bb = AMM_V(OpusPool *, sp.b);
                pc = (*slot)(a0v, bb, pc, e);
            }
            if (th->yieldTicks == 0) {
                goto again; /* do-while emits .p2align 3 nop before the loop header */ /* DEBT(GOTO): rotated loop; structured loop likely original */
            }
            e->control.state.commandDelay = th->yieldTicks;
            e->pc = pc;
            th->yieldTicks = 0;
            if (pc == 0) {
                goto cont_reload; /* DEBT(GOTO): rotated loop; structured loop likely original */
            }
        } else {
            n += 1;
            next = e + 1;
            sp.n = n;
        }
    }
    OPP_ANM_LOAD(16, e, position);
    OPP_ANM_LOAD(17, e, velocity);
    OPP_ANM_LOAD(18, e, acceleration);
    OPP_ANM_INTEGRATE(e, th);
dispatch:
    switch (e->finishMode) {
    case 0:
        {
            u32 k = 0x3D800000;
            OPP_ANM_SCALE(k);
        }
        break;
    case 2:
        oppPolarPosition(th, e);
        OPP_ANM_LOAD(30, e, finishArgs);
        OPP_ANM_ADD_VF30_SCALE();
        break;
    case 3:
        oppPolarPosition(th, e);
        OPP_ANM_SCALE_KEPT();
        break;
    case 4:
        chr = owu_chr_hd[r->characterId];
        Ch_ElemGetPos(chr, (s32)e->finishArgs[0], 0, (Vec4 *)th->mC0[0]);
        Ch_ElemGetPos(chr, (s32)e->finishArgs[1], 0, (Vec4 *)th->mC0[1]);
        {
            t0 = 0x70000000;
            __asm__("" :  : "r"(t0)); /* DEBT(FAKE): Preserve the unused constant load before the VU interpolation. */
            OPP_ANM_SCALE_VF27(0x3D800000);
            OPP_ANM_LOAD(29, e, finishArgs);
            OPP_ANM_ADD_LERP(th);
        }
        break;
    case 5:
        {
            float len;
            OPP_ANM_SAVE(th);
            t0 = r->characterId;
            m100 = (Vec4 *)th->scratch.matrix;
            m140 = (Vec4 *)(th->scratch.bytes + 0x40);
            mC0 = (Vec4 *)th->mC0[0];
            chr = owu_chr_hd[t0];
            len = Ch_GetDataScale(chr);
            opus_chara_root_m_get(m100, chr);
            opus_get_bone_matrix(m140, chr, (s32)e->finishArgs[0]);
            op_mul_m(m100, m100, m140);
            op_xyz_scale((float *)mC0, mC0, 10.0f / len);
            op_apply_m_w1(mC0, m100, mC0);
            OPP_ANM_RELOAD(th);
        }
        break;
    default:
        break;
    }
    OPP_ANM_MATRIX(e, th, eff_sin_t);
    {
        register s32 f212 __asm__("$12") = th->updatesPaused; /* DEBT(REG): Keep the update flag in t4 across frame selection. */
        ShapeAnimation *an;
        if (f212 == 0) {
            an = e->animation;
            if (an == 0) {
                goto cont_reload; /* DEBT(GOTO): rotated loop; structured loop likely original */
            }
            if (--e->control.state.frameDelay == 0) {
                u32 kb;
                ShapeFrame *q;
                e->control.state.frame++;
                kb = e->control.state.frame;
                if ((s32)kb >= an->frameCount) {
                    kb = (u8)(an->frameCount - 1);
                    q = &an->frames[kb];
                    if (q->flags & 0x80) {
                        e->control.state.frame = 0;
                    zero:
                        kb = 0;
                    } else {
                        if (e->control.state.flags & 0x80) {
                            e->control.state.frame = 0;
                            goto zero; /* DEBT(GOTO): rotated loop; structured loop likely original */
                        }
                        /* DEBT(FAKE): keeps the known-zero register from being reused as the constant 0 below */
                        __asm__("" : "+r"(f212));
                        e->pc = 0;
                        goto cont_reload; /* DEBT(GOTO): rotated loop; structured loop likely original */
                    }
                }
                q = &an->frames[kb];
                e->control.state.frameDelay = q->duration / 512;
            }
        }
        if (owu_chr_drawoff_back[r->characterId] & r->flags.drawOffMask) {
            goto cont_reload; /* DEBT(GOTO): rotated loop; structured loop likely original */
        }
        an = e->animation;
        a1 = (uptr)&th->result.shape;
        if (an == 0) {
            goto cont_reload; /* DEBT(GOTO): rotated loop; structured loop likely original */
        }
        {
            s32 offset;
            OpShapePacket *packet;
            u8 *pk;
            offset = (e->control.state.frame + an->frames)->offset;
            __asm__(""); /* DEBT(ORDER): Load the frame offset before reloading the packet cursor. */
            pk = sp.pkt;
            packet = (OpShapePacket *)(offset + (sptr)an);
            th->result.shape.packet = pk;
            sp.pkt = op_shape_draw(packet, (ShapeDrawParams *)a1);
        }
        goto cont_reload; /* DEBT(GOTO): rotated loop; structured loop likely original */
    }
empty:
    n += 1;
    next = e + 1;
    sp.n = n;
    goto cont; /* DEBT(GOTO): rotated loop; structured loop likely original */
cont_reload:
    cnt = hd->count;
cont:
    n = sp.n;
    e = next;
    if (n < (s32)cnt) {
        goto top; /* DEBT(GOTO): rotated loop; structured loop likely original */
    }
out:
    {
        h4 = (uptr)sp.pkt;
        bb = AMM_V(OpusPool *, sp.b);
        bb->packetCursor = (u8 *)h4;
    }
}



typedef struct OppAnmBlk {
    u8 pad0[0x10];
    s32 tbl_off;
} OppAnmBlk;

u8 *opp_anmm_end(ScriptThread *thread, OpusPool *b, u8 *pc, AnimWork *w) {
    thread->yieldTicks = 0xFF;
    return 0;
}

u8 *opp_anmm_wait(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    o->yieldTicks = o->flags >> 8;
    return pc + sizeof(u16);
}

u8 *opp_anmm_jump(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    OppCmd16 *p = (OppCmd16 *)pc;
    return pc + p->arg;
}

u8 *opp_anmm_wait_random(ScriptThread *o, OpusPool *b, u8 *p, AnimWork *w)
{
    register int v __asm__("$8") = o->flags >> 8; /* DEBT(REG): pass the opcode parameter to vf30 through t0. */
    register int out __asm__("$9"); /* DEBT(REG): receive the converted result in t1. */

    u32 one;
    register u64 seedOffset __asm__("$5"); /* DEBT(REG): seedOffset in $5 holds the constants transferred to the VU random calculation. */

    OPP_RANDOM_BELOW_SPLIT(out, v, one, seedOffset);
    o->yieldTicks = out;
    return p + 2;
}

u8 *opp_anmm_anm(ScriptThread *o, OpusPool *r, u8 *pc, AnimWork *w)
{
    OppCmd16 *p = (OppCmd16 *)pc;
    ScriptSub *sub = &r->slots.subs[w->subIndex];
    OppAnmBlk *blk = r->resources[sub->resourceIndex].animation;

    w->animation = DISC_PTR(ShapeAnimation, ((DISC_WORD(ShapeAnimation) *)(blk->tbl_off + (sptr)blk))[p->arg]);
    w->control.word = 0xFF010000;
    w->control.state.flags = sub->flags.drawOffMask;
    w->scale.word = 0x100;
    w->position.parts.color.word = 0x80808080;
    w->velocity.parts.colorStep.word = 0;
    w->acceleration.parts.angle.word = 0;
    return pc + sizeof(*p);
}

u8 *opp_anmm_f(ScriptThread *o, OpusPool *b, u8 *p, AnimWork *w)
{
    if ((s16)o->flags & 0xF000) {
    } else {
        w->control.state.flags |= 0x80;
    }
    return p + 2;
}
