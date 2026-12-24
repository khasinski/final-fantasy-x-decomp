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
    OpusPool *r = g_OpusPools[id];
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
            r->callbacks->draw[c & 0x7F](th, r);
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
    s32 value;
    float scale;
    float rot;
    uptr r3;

    dst->color.word = sub->data.draw.color.word;
    value = sub->data.draw.playback.anim.scale;
    scale = value;
    value = sub->data.draw.playback.anim.rotation;
    rot = value;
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
            s32 n;
            ShapeFrame *e;
            sub->data.draw.playback.anim.index++;
            n = sub->data.draw.playback.anim.index;
            if (n >= a->frameCount) {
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
            sub->data.draw.playback.anim.current = e;
            n = e->offset;
            sub->data.draw.playback.anim.packet = (OpShapePacket *)(n + (sptr)a);
            value = (u16)e->duration;
            sub->data.draw.playback.anim.delay = value;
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
#define INIT_TRAIL_COLOR(w, start, end, count, first, reg3) { \
    u32 firstColor; \
    firstColor = (start)->data.draw.color.word; \
    (reg3) = (end)->data.draw.color.word; \
    (w)->color.packed = firstColor; \
    OPP_TRAIL_COLOR_RAMP(w, firstColor, reg3, count, first); \
}

/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define TRAIL_SEQ() __asm__("")
/* DEBT(ORDER): empty asm statement that keeps the memory accesses around it in order */
#define TRAIL_MEM() __asm__("" : : : "memory")
void opp_anm_sippo(ScriptThread *th, OpusPool *pool)
{
    ScriptSub *sub = th->sub;
    ScriptSub *other;
    /* pool and the variables from draw to left live on the stack, in the order of their declarations */
    ShapeDrawParams *draw;
    OpFifoPoint *points;
    void *local;
    int i;
    u16 passed;
    u32 scratchpad;
    int left;
    OpPointFifo *fifo;
    OpFifoPoint *next;
    OppTrailDrawState *state;
    void *model;
    void *packet;
    void *matrix;
    float value; /* distance of a point, depth offset, phase step */
    float distance;
    float step;
    float total;
    u32 index;
    u32 previous;
    u32 color;
    u32 stored;
    u32 oldest;
    int count;
    int first;
    int more;
    register u32 capacity __asm__("$5"); /* DEBT(REG): Keep the capacity of the ring in a1. */
    register uptr work __asm__("$3");    /* DEBT(REG): Keep the address of a point and the packed end colour in v1. */
    register uptr a0 __asm__("$4");      /* DEBT(REG): Keep the remainder, then the ring, in a0. */
    register uptr r2 __asm__("$2");      /* DEBT(REG): Keep a byte offset and the parameter word in v0. */

    if (owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) {
        return;
    }
    fifo = sub->work.fifo;
    points = fifo->points;
    scratchpad = 0x70003F00;
    other = &pool->slots.subs[fifo->parameter];
    stored = fifo->count;
    if (stored == 0) {
        return;
    }
    total = sub->params[0].xyz[0];
    count = (int)total;
    if (count <= 0) {
        return;
    }
    first = (int)sub->params[1].w;
    if (count - first <= 0) {
        return;
    }
    state = (OppTrailDrawState *)(th->scratch.bytes + 0x40);
    step = sub->params[0].xyz[1] * 0.00390625f;
    oldest = (u16)(fifo->head - stored + 1);
    a0 = oldest % fifo->capacity;
    __asm__("" : "+r"(a0)); /* DEBT(ORDER): Keep the remainder separate from the byte offset. */
    r2 = a0 * sizeof(OpFifoPoint);
    a0 = (uptr)points;
    work = a0 + r2;
    __asm__("" : "+r"(work)); /* DEBT(ORDER): Compute the point address before loading its distance. */
    value = ((OpFifoPoint *)work)->point.distance.value;
    distance = step * total;
    if (step > 0.0f) {
        if (value < distance) {
            step = value / total;
        }
    } else {
        step = 0.0f;
    }
    state->phase = sub->data.draw.playback.yodare.phase;
    state->scaleStep = (other->params[0].w - sub->params[0].w) / total;
    state->scale = other->params[0].w - state->scaleStep * first;
    INIT_TRAIL_COLOR(state, other, sub, count, first, work);

    draw = &th->result.shape;
    distance = 0.0f;
    local = opus_local_get(th, sub);
    i = 0;
    passed = 0;
    op_m_copy(th->m40, local);
    *(s32 *)&draw->params.p0 = 0;
    TRAIL_SEQ();
    draw->flags = 0x80;
    TRAIL_SEQ();
    matrix = th->m80;
    r2 = sub->data.draw.params.word;
    TRAIL_SEQ();
    draw->field18 = 0;
    draw->matrix = matrix;
    *(u32 *)&draw->params.otIndex = r2;
    index = fifo->head;
    packet = pool->packetCursor;
    left = count - first;
    if (left > 0) {
        for (capacity = fifo->capacity;; capacity = fifo->capacity) {
        search:
            previous = (u16)(index - 1);
            next = &points[previous % capacity];
            value = next->point.distance.value;
            if (distance <= value) {
                long z;
                r2 = index % capacity;
                work = (uptr)points;
                r2 *= sizeof(OpFifoPoint);
                __asm__("" : : "r"(scratchpad)); /* DEBT(FAKE): preserve the dead scratchpad address load in a0 */
                work += r2;
                OPP_TRAIL_LERP(th, work, next, distance, z);
                op_unit_m_scale(th->scratch.matrix, state->scale * 0.000244140625f);
                op_apply_m_w1((Vec4 *)th->scratch.matrix[3], local, (Vec4 *)th->mC0[3]);
                op_mul_m(th->m80, th->m2C0, th->scratch.matrix);
                if (sub->data.draw.params.half[1] != 0) {
                    draw->secondMatrix = th->scratch.matrix;
                    value = sub->data.draw.params.half[1];
                    th->scratch.matrix[3][2] += value * 0.0625f;
                    op_mul_m(th->scratch.matrix, th->m2C0, th->scratch.matrix);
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
                packet = op_shape_draw(model, draw);
                distance += step;
                i++;
                {
                    register float scaleStep __asm__("$f1"); /* DEBT(REG): Keep the step in $f1, so that scale stays in $f0. */
                    register float f3t __asm__("$f3"); /* DEBT(REG): Transfer the converted phase step through f3. */
                    float scale;
                    int phaseStep;
                    u32 phase;

                    value = sub->params[0].xyz[2];
                    scale = state->scale;
                    MIPS_CVT_W_S(f3t, value); /* DEBT(REG) */
                    /* DEBT(FAKE): Explicit MIPS_MFC1 after cvt.w.s keeps trunc/mfc1 ahead of the scaleStep load (C cast reorders lwc1). */
                    MIPS_MFC1(phaseStep, f3t);
                    scaleStep = state->scaleStep;
                    phase = state->phase;
                    scale -= scaleStep;
                    TRAIL_SEQ();
                    phase -= phaseStep << 1;
                    more = i < left;
                    TRAIL_SEQ();
                    state->phase = phase;
                    state->scale = scale;
                }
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
        sub->data.draw.playback.yodare.phase += 0x200;
    }
    pool->packetCursor = packet;
}


/* A cell of the thread matrix whose second row counts the points that were clamped to the height limit. */
typedef union {
    float value;
    u32 count;
} TrailCell;

#define TRAIL_HITS(th) (((TrailCell *)(th)->m40[1])->count)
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
    float total; /* length of the trail in segments, then the phase step as an integer */
    u32 index;
    u32 previous;
    u32 color;
    u32 work;  /* the event flags, the packed end colour, the remainder of an index */
    u32 hits;
    int count; /* also the capacity that the hits are compared with, an offset, the phase step */
    int first;
    int i;
    int more;
    u32 capacity;
    u16 *events;
    void *model;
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
    TRAIL_MEM();
    point->point.distance.value = distance;
    if (value <= point->point.y) {
        point->point.y = value;
        TRAIL_HITS(th)++;
        capacity = fifo->capacity;
    }
    i = 1;
    TRAIL_MEM();
    point--;
    distance += step;
    if (i < (int)capacity) {
        events = &sub->flags.events;
        count = fifo->capacity;
        total = other->params[0].xyz[0];
        do {
            OPP_TRAIL_FOLLOW(point, th, step, distance, value, TRAIL_HITS(th));
            OPP_TRAIL_NEXT_INDEX(i);
            distance += step;
            OPP_TRAIL_NEXT_POINT(point);
        } while (i < (int)capacity);
    } else {
        events = &sub->flags.events;
        count = fifo->capacity;
        total = other->params[0].xyz[0];
    }
    OPP_TRAIL_GET_HITS(hits, th, TRAIL_HITS(th));
    if (hits == count) {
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
                count = work * sizeof(OpFifoPoint);
                current = TRAIL_POINT_AT(point, count);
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
                packet = op_shape_draw(model, draw);
                i++;
                {
                    register float f2 __asm__("$f2"); /* DEBT(REG): Keep the phase step in f2 before conversion. */

                    distance += step;
                    f2 = other->params[0].xyz[2];
                    MIPS_CVT_W_S(total, f2); /* DEBT(REG) */
                    /* DEBT(FAKE): Explicit MIPS_MFC1 after cvt.w.s keeps trunc/mfc1 ahead of surrounding loads (C cast changes codegen). */
                    MIPS_MFC1(count, total);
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
    TRAIL_SEQ(); /* DEBT(ORDER): Read cosine before reloading the radius. */
    f0 = e->position.parts.xyz[0];
    f0 = f1 * f0;
    th->mC0[0][2] = f0;
    f1 = e->position.parts.xyz[1];
    th->mC0[0][1] = f1;
    TRAIL_SEQ(); /* DEBT(ORDER): Store height before loading the conversion constant. */
    k = 0x3D800000;
    OPP_ANM_LOAD_POLAR(k, th);
}

void opp_anmm(ScriptThread *th_, OpusPool *pool)
{
    ScriptThread *th = th_;
    ScriptSub *sub;
    OppAnimList *list;
    ShapeDrawParams *draw;
    AnimWork *e;
    ScriptSub *slot;
    ShapeAnimation *an;
    void *local;
    u8 *packet;
    u8 *pc;
    Chr *chr;
    s32 i;
    s32 count;
    OpShapePacket *model;
    register u32 id __asm__("$8"); /* DEBT(REG): character id of case 5; case 4 loads a constant that nothing reads into it */
    void *m80;
    u32 word;
    register s32 paused __asm__("$12"); /* DEBT(REG): the update flag in t4 across the matrix block */

    /* DEBT(ORDER): three empty statements (no instruction): e is "set" here and "read" in front of its real assignment,
     * so the prologue saves $s4 directly after $s5. */
    __asm__("" : "=r"(e));
    __asm__("" : "+r"(th)); /* DEBT(REG): keep the thread in s5, apart from the argument */
    sub = th->sub;
    list = sub->a8.animations;
    th->yieldTicks = 0;
    __asm__("" : : "r"(e)); /* DEBT(ORDER): second half of the statement above */
    e = list->entries;
    local = opus_local_get(th_, sub);
    __asm__("" : : "r"(local)); /* DEBT(ORDER): move the local transform before the destination of the copy */
    op_m_copy(th->m40, local);
    draw = &th->result.shape;
    th->result.words[2] = 0;
    TRAIL_SEQ(); /* DEBT(ORDER): clear the draw parameter before the flags */
    draw->flags = 0x80;
    TRAIL_SEQ(); /* DEBT(ORDER): store the flags before the matrix address */
    m80 = th->m80;
    word = list->drawParams.word;
    i = 0;
    TRAIL_SEQ(); /* DEBT(ORDER): clear the counter before the stores */
    draw->field18 = 0;
    draw->secondMatrix = *(void **)&draw->matrix = m80;
    th->result.words[3] = word;
    packet = pool->packetCursor;
    count = list->count;
    if (count != 0) {
        do {
            pc = e->pc;
            if (pc == 0) {
                continue;
            }
            slot = &pool->slots.subs[e->subIndex];
            if (th->updatesPaused != 0) {
                th->result.shape.color.word = e->position.parts.color.word;
                OPP_ANM_LOAD(16, e, position);
            } else {
                if (--e->control.state.commandDelay == 0) {
                    /* a do-while would align the loop to 8 bytes, which the original does not */
                again:
                    th->flags = *(u16 *)pc;
                    pc = g_OppAnimHandlerTable[th->flags & 0xFF](th, pool, pc, e);
                    if (th->yieldTicks == 0) {
                        goto again; /* DEBT(GOTO): loop without alignment */
                    }
                    e->control.state.commandDelay = th->yieldTicks;
                    e->pc = pc;
                    th->yieldTicks = 0;
                    if (pc == 0) {
                        continue;
                    }
                }
                OPP_ANM_LOAD(16, e, position);
                OPP_ANM_LOAD(17, e, velocity);
                OPP_ANM_LOAD(18, e, acceleration);
                OPP_ANM_INTEGRATE(e, th);
            }
            switch (e->finishMode) {
            case 0:
                OPP_ANM_SCALE(0x3D800000);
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
                chr = owu_chr_hd[slot->characterId];
                Ch_ElemGetPos(chr, (s32)e->finishArgs[0], 0, (Vec4 *)th->mC0[0]);
                Ch_ElemGetPos(chr, (s32)e->finishArgs[1], 0, (Vec4 *)th->mC0[1]);
                id = 0x70000000;
                __asm__("" : : "r"(id)); /* DEBT(FAKE): keep the unused constant */
                OPP_ANM_SCALE_VF27(0x3D800000);
                OPP_ANM_LOAD(29, e, finishArgs);
                OPP_ANM_ADD_LERP(th);
                break;
            case 5: {
                float len;
                void *root;
                void *bone;
                float *pos;

                OPP_ANM_SAVE(th);
                id = slot->characterId;
                root = th->scratch.matrix;
                bone = th->scratch.bytes + 0x40;
                pos = th->mC0[0];
                chr = owu_chr_hd[id];
                len = Ch_GetDataScale(chr);
                opus_chara_root_m_get(root, chr);
                opus_get_bone_matrix(bone, chr, (s32)e->finishArgs[0]);
                op_mul_m(root, root, bone);
                op_xyz_scale(pos, pos, 10.0f / len);
                op_apply_m_w1(pos, root, pos);
                OPP_ANM_RELOAD(th);
                break;
            }
            }
            OPP_ANM_MATRIX(e, th, eff_sin_t);
            paused = th->updatesPaused;
            if (paused == 0) {
                an = e->animation;
                if (an == 0) {
                    continue;
                }
                if (--e->control.state.frameDelay == 0) {
                    s32 frame;
                    ShapeFrame *f;

                    e->control.state.frame++;
                    frame = e->control.state.frame;
                    if (frame >= an->frameCount) {
                        frame = (u8)(an->frameCount - 1);
                        f = &an->frames[frame];
                        if (f->flags & 0x80) {
                            e->control.state.frame = 0;
                        zero:
                            frame = 0;
                        } else {
                            if (e->control.state.flags & 0x80) {
                                e->control.state.frame = 0;
                                goto zero; /* DEBT(GOTO): the two tests share only the second assignment */
                            }
                            __asm__("" : "+r"(paused)); /* DEBT(FAKE): keeps the known zero from being stored below */
                            e->pc = 0;
                            continue;
                        }
                    }
                    f = &an->frames[frame];
                    e->control.state.frameDelay = f->duration / 512;
                }
            }
            if (owu_chr_drawoff_back[slot->characterId] & slot->flags.drawOffMask) {
                continue;
            }
            an = e->animation;
            if (an == 0) {
                continue;
            }
            model = (OpShapePacket *)((e->control.state.frame + an->frames)->offset + (sptr)an);
            th->result.shape.packet = packet;
            packet = op_shape_draw(model, &th->result.shape);
        } while (i++, e++, i < list->count);
    }
    pool->packetCursor = packet;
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
