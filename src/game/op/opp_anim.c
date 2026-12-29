/* tu_323 0x2ac750-0x2ae320: low; ~opp (config/tu_map.tsv) */
/* Draw pass of the effect scripts. It goes through the draw list of a script pool and calls the draw function of each
 * slot. Here are the functions for a shape animation, two kinds of trail (one along the path of a slot, one like a
 * hanging rope that stops at the ground), a color flash, a haze that distorts the picture, and a list of shapes that
 * each run a small script. Called from op_effect_run.c for the resident pool, by overlays for theirs. */
#include "common.h"
#include "ffx/haze.h"
#include "ffx/gs_env.h"
#include "ffx/gs_psm.h"
#include "ffx/gs_values.h"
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
VU0_CHECK_OFFSET(ScriptThread, workMatrix, 0x40);
VU0_CHECK_OFFSET(ScriptThread, modelMatrix, 0x80);
VU0_CHECK_OFFSET(ScriptThread, drawMatrix, 0xC0);
VU0_CHECK_OFFSET(ScriptThread, screenMatrix, 0x2C0);
VU0_CHECK_OFFSET(AnimWork, scale, 0xC);
VU0_CHECK_OFFSET(AnimWork, position, 0x10);
VU0_CHECK_OFFSET(AnimWork, velocity, 0x20);
VU0_CHECK_OFFSET(AnimWork, acceleration.parts.angle, 0x3C);

extern float g_OpCameraMatrix[];
extern float g_OpScreenMatrix[];

enum {
    OPP_ANIM_REPEAT = 0x80,
    OPP_SIXTEENTH_BITS = 0x3D800000, /* float 1/16 transferred directly to vf31 or vf27 */
    OPP_TRAIL_NO_GROUND = 10000
};

/* Temporarily substitute the screen transform for every slot requesting
 * the alternate camera. The list cursor can move during the callback. */
void opp_main(u16 id)
{
    ScriptThread *th = op_spr_alloc(OPUS_THREAD_SIZE);
    OpusPool *pool = g_OpusPools[id];
    ScriptSub *slots = pool->slots.subs;
    s16 *drawList;
    s32 i;
    s32 cursor;
    ScriptSub *sub;
    u32 selector;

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
    OPP_COPY_MATRIX(th->screenMatrix, g_OpScreenMatrix);
    drawList = pool->slots.draw_list;
    for (i = drawList[th->listCursor]; i >= 0; i = drawList[(s16)cursor]) {
        th->slotIndex = i;
        sub = &slots[i];
        th->sub = sub;
        if (sub->matrixFlags & OPUS_ALT_MATRIX) {
            OPP_COPY_MATRIX(th->screenMatrix, g_OpViewScreenMatrix);
        }
        selector = sub->drawSelector;
        if (selector & OPUS_POOL_DRAW) {
            pool->callbacks->draw[selector & 0x7F](th, pool);
        } else {
            g_OppDrawHandlerTable[selector](th, pool);
        }
        cursor = (u16)th->listCursor + 1;
        th->listCursor = cursor;
        if (sub->matrixFlags & OPUS_ALT_MATRIX) {
            OPP_COPY_MATRIX(th->screenMatrix, g_OpScreenMatrix);
        }
    }
    op_spr_free(OPUS_THREAD_SIZE);
}

void op_rot_m(void *dst, void *src, void *angles);
void op_rot_m_z(Vec4 *dst, const Vec4 *src, float angle);
float MsGetChrGround(int id);
void op_apply_m_w1(Vec4 *dst, const Vec4 *matrix, const Vec4 *src);
void op_mul_m(void *product, void *left, void *right);
void op_xyz_scale(float *dst, const Vec4 *src, float scale);

/* Advance the shape timer before drawing. Removing a completed slot
 * shifts its successor into the current position in the draw list. */
void opp_anm(ScriptThread *th, OpusPool *pool)
{
    ScriptSub *sub = th->sub;
    ShapeDrawParams *draw = &th->result.shape;
    s8 *modes;
    s32 value;
    float scale;
    float rot;
    uptr clamped;

    draw->color = sub->data.draw.color.word;
    value = sub->data.draw.playback.anim.scale;
    scale = value;
    value = sub->data.draw.playback.anim.rotation;
    rot = value;
    modes = sub->scratch.drawModes;
    switch (modes[0]) {
    case OPP_SCALE:
        scale = sub->params[0].w;
        break;
    case OPP_ALPHA:
        OPP_CLAMP_ALPHA(sub, 0, draw, clamped)
        break;
    }
    switch (modes[1]) {
    case OPP_SCALE:
        scale = sub->params[1].w;
        break;
    case OPP_ALPHA:
        OPP_CLAMP_ALPHA(sub, 1, draw, clamped)
        break;
    }
    {
        u32 flags = sub->data.draw.flags;
        u32 offsets = sub->data.draw.textureOffsets.packed;
        draw->flags = flags;
        th->result.words[2] = offsets;
    }
    op_unit_m_scale(th->modelMatrix, scale * (1.0f / 4096.0f));
    if (modes[2] != 0) {
        op_rot_m(th->modelMatrix, th->modelMatrix, sub->params[0].xyz);
    } else if (rot != 0.0f) {
        op_rot_m_z((Vec4 *)th->modelMatrix, (Vec4 *)th->modelMatrix, rot);
    }
    OPP_COPY_SUB_POS_TO_M40(th, sub);
    {
        void *local = opus_local_get(th, sub);
        op_apply_m_w1((Vec4 *)th->modelMatrix[3], local, th->workMatrix.vectors);
    }
    if (sub->data.draw.flags & OPP_SHAPE_LOCAL_OFFSET) {
        th->modelMatrix[3][0] += sub->params[0].xyz[0] * 0.0625f;
        th->modelMatrix[3][1] += sub->params[0].xyz[1] * 0.0625f;
        th->modelMatrix[3][2] += sub->params[0].xyz[2] * 0.0625f;
    }
    op_mul_m(th->drawMatrix, th->screenMatrix, th->modelMatrix);
    draw->matrix = th->drawMatrix;
    draw->packet = pool->packetCursor;
    if (sub->data.draw.params.half[1] != 0) {
        draw->secondMatrix = th->scratch.matrix;
        op_m_copy(th->scratch.matrix, th->modelMatrix);
        th->scratch.matrix[3][2] += (float)sub->data.draw.params.half[1] * 0.0625f;
        op_mul_m(th->scratch.matrix, th->screenMatrix, th->scratch.matrix);
    } else {
        draw->secondMatrix = 0;
    }
    draw->params.otIndex = sub->data.draw.params.half[0];
    if (th->updatesPaused == 0) {
        ShapeAnimation *animation = sub->data.draw.playback.anim.animation;
        sub->data.draw.playback.anim.delay -= sub->data.draw.playback.anim.tick;
        if ((s16)sub->data.draw.playback.anim.delay == 0) {
            s32 n;
            ShapeFrame *entry;
            sub->data.draw.playback.anim.index++;
            n = sub->data.draw.playback.anim.index;
            if (n >= animation->frameCount) {
                if ((animation->frames + (u16)(n - 1))->flags & SHAPE_FRAME_LOOP) {
reset:
                    sub->data.draw.playback.anim.index = 0;
                    n = 0;
                } else {
                    if (sub->data.draw.flags & OPP_SHAPE_REPEAT) {
                        goto reset; /* DEBT(GOTO): combining the tests reverses the branch and its delay slot. */
                    }
                    opus_draw_off(&pool->slots, th->slotIndex);
                    --th->listCursor;
                    sub->flags.events |= OPP_SHAPE_ENDED;
                    return;
                }
            }
            entry = &animation->frames[n];
            sub->data.draw.playback.anim.current = entry;
            n = entry->offset;
            sub->data.draw.playback.anim.packet = (OpShapePacket *)(n + (sptr)animation); /* EE adds the offset first. */
            value = (u16)entry->duration;
            sub->data.draw.playback.anim.delay = value;
        }
    }
    if (!(owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask)) {
        pool->packetCursor = op_shape_draw(sub->data.draw.playback.anim.packet, draw);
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

/* Start colour and colour step of a trail. The colour of the end is a variable of the caller. */
#define INIT_TRAIL_COLOR(w, start, end, count, first, endColor) { \
    u32 startColor; \
    u32 from; \
    u32 to; \
    startColor = (start)->data.draw.color.word; \
    (endColor) = (end)->data.draw.color.word; \
    (w)->color.packed = startColor; \
    from = startColor; \
    to = (endColor); \
    OPP_TRAIL_COLOR_RAMP(w, from, to, count, first); \
}

/* DEBT(ORDER): empty asm statement that keeps the memory accesses around it in order */
#define TRAIL_MEM() __asm__("" : : : "memory")
/* Sample the stored path at equal distances. The table address and the
 * chosen shape share a temporary in both trails. A separate typed lookup
 * shortens each inner loop by two instructions. */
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
    float value; /* distance of a point, depth offset */
    float distance;
    float step;
    float total; /* length of the trail in segments */
    float scaleStep; /* change of the scale over the whole trail, then for one segment */
    u32 index;
    u32 previous;
    u32 color;
    u32 stored;
    u32 oldest;
    int count;
    int first; /* first segment that is drawn */
    int phaseStep;
    OpFifoPoint *from; /* the older end of a segment */
    u32 offset;
    u32 endColor; /* packed colour of the oldest end of the trail */

    if (owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) {
        return;
    }
    fifo = sub->work.fifo;
    points = fifo->points;
    scratchpad = OP_SPR_LAST_PAGE;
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
    step = sub->params[0].xyz[1] * (1.0f / 256.0f);
    oldest = (u16)(fifo->head - stored + 1);
    offset = oldest % fifo->capacity * sizeof(OpFifoPoint);
    from = TRAIL_POINT_AT(points, offset);
    value = from->point.distance.value;
    distance = step * total;
    if (step > 0.0f) {
        if (value < distance) {
            step = value / total;
        }
    } else {
        step = 0.0f;
    }
    state->phase = sub->data.draw.playback.yodare.phase;
    scaleStep = other->params[0].w - sub->params[0].w;
    state->scaleStep = scaleStep / total;
    state->scale = other->params[0].w - state->scaleStep * first;
    INIT_TRAIL_COLOR(state, other, sub, count, first, endColor);

    draw = &th->result.shape;
    distance = 0.0f;
    local = opus_local_get(th, sub);
    i = 0;
    passed = 0;
    op_m_copy(th->workMatrix.values, local);
    *(s32 *)&draw->params.p0 = 0;
    draw->flags = OPP_SHAPE_DEFAULT_FLAGS;
    draw->matrix = th->modelMatrix;
    {
        const s32 *params = &sub->data.draw.params.word;

        *(s32 *)&draw->params.otIndex = *params;
    }
    draw->field18 = 0;
    index = fifo->head;
    packet = pool->packetCursor;
    left = count - first;
    if (left > 0) {
        for (;;) {
            previous = (u16)(index - 1);
            next = &points[previous % fifo->capacity];
            value = next->point.distance.value;
            if (distance <= value) {
                long z;
                offset = index % fifo->capacity;
                from = points;
                offset *= sizeof(OpFifoPoint);
                __asm__("" : : "r"(scratchpad)); /* DEBT(FAKE): preserve the dead scratchpad address load in a0 */
                from = TRAIL_POINT_AT(from, offset);
                OPP_TRAIL_LERP(th, from, next, distance, z);
                op_unit_m_scale(th->scratch.matrix, state->scale * (1.0f / 4096.0f));
                op_apply_m_w1((Vec4 *)th->scratch.matrix[3], local, (Vec4 *)th->drawMatrix[3]);
                op_mul_m(th->modelMatrix, th->screenMatrix, th->scratch.matrix);
                if (sub->data.draw.params.half[1] != 0) {
                    draw->secondMatrix = th->scratch.matrix;
                    value = sub->data.draw.params.half[1];
                    th->scratch.matrix[3][2] += value * 0.0625f;
                    op_mul_m(th->scratch.matrix, th->screenMatrix, th->scratch.matrix);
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
                phaseStep = (int)sub->params[0].xyz[2];
                state->phase -= phaseStep << 1;
                state->scale -= state->scaleStep;
                if (i < left) {
                    continue;
                }
                goto done; /* DEBT(GOTO): with a break here gcc puts the second half of the loop first */
            }
            index = previous;
            passed++;
            if (passed >= fifo->count) {
                break;
            }
        }
    }
done:
    sub->data.draw.flags &= OPP_TRAIL_HOLD_PHASE;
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

#define TRAIL_HITS(th) (((TrailCell *)(th)->workMatrix.values[1])->count)
/* Drag the second half of the ring behind its head, clamp to the floor
 * and set event bit zero once every point is on the ground. */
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
    float phaseStep; /* also the first segment as a float */
    float total; /* length of the trail in segments */
    u32 index;
    u32 previous;
    u32 color;
    u32 work;  /* the event flags, the packed end colour, the remainder of an index */
    u32 hits;
    int count; /* also the capacity that the hits are compared with, an offset, the phase step */
    int first;
    int i;
    u32 capacity;
    u16 *events;
    void *model;
    /* DEBT(REG): freeing s4 shrinks the frame from 240 to 224 bytes.
     * Without v0 and a1 the compiler reschedules the ring lookup. */
    register sptr segments EE_ONLY(__asm__("$20"));
    register u32 remainder EE_ONLY(__asm__("$2"));
    register u32 byteOffset EE_ONLY(__asm__("$5"));

    if (owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) {
        return;
    }
    other = opus_no_get(pool, sub, sub->scratch.h);
    value = (s16)sub->scratch.operands[1];
    fifo = sub->work.fifo;
    if (value >= OPP_TRAIL_NO_GROUND) {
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
    matrix = th->workMatrix.values[0];
    op_xyz_scale(matrix, (Vec4 *)other->params[1].xyz, (1.0f / 256.0f));
    TRAIL_HITS(th) = 0;
    capacity = fifo->capacity;
    remainder = index % capacity;
    __asm__("" : : "r"(remainder)); /* DEBT(ORDER): Keep the remainder separate from the shifted byte offset. */
    byteOffset = remainder * sizeof(OpFifoPoint);
    current = TRAIL_POINT_AT(points, byteOffset);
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
    segments = left;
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
    phaseStep = first;
    state->scale = sub->params[0].w - state->scaleStep * phaseStep;
    INIT_TRAIL_COLOR(state, sub, other, count, first, work);

    draw = &th->result.shape;
    distance = 0.0f;
    local = opus_local_get(th, sub);
    i = 0;
    passed = 0;
    op_m_copy(matrix, local);
    draw->flags = OPP_SHAPE_DEFAULT_FLAGS;
    draw->field18 = 0;
    draw->matrix = th->modelMatrix;
    *(s32 *)&draw->params.p0 = 0;
    *(s32 *)&draw->params.otIndex = 0;
    index = (u16)(fifo->capacity - 1);
    capacity = fifo->capacity;
    point = &points[capacity];
    packet = pool->packetCursor;
    if (segments > 0) {
        for (;; capacity = fifo->capacity) {
        search:
            previous = (u16)(index - 1);
            next = &point[previous % capacity];
            value = next->point.distance.value;
            if (distance <= value) {
                u32 scratchpad = OP_SPR_LAST_PAGE;

                work = index % capacity;
                count = work * sizeof(OpFifoPoint);
                current = TRAIL_POINT_AT(point, count);
                OPP_TRAIL_LOAD_A(current);
                __asm__("" : : "r"(scratchpad)); /* DEBT(FAKE): preserve the dead scratchpad address load in v0 */
                OPP_TRAIL_LOAD_B(next);
                OPP_TRAIL_LOAD_T(distance);
                OPP_TRAIL_LERP_LOADED(th);
                segments = (sptr)th->screenMatrix;
                op_unit_m_scale(th->scratch.matrix, state->scale * (1.0f / 4096.0f));
                op_apply_m_w1((Vec4 *)th->scratch.matrix[3], local, (Vec4 *)th->drawMatrix[3]);
                op_mul_m(th->modelMatrix, (void *)segments, th->scratch.matrix);
                if (sub->data.draw.params.half[1] != 0) {
                    draw->secondMatrix = th->scratch.matrix;
                    value = sub->data.draw.params.half[1];
                    th->scratch.matrix[3][2] += value * 0.0625f;
                    op_mul_m(th->scratch.matrix, (void *)segments, th->scratch.matrix);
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
                distance += step;
                phaseStep = other->params[0].xyz[2];
                count = (int)phaseStep;
                state->phase -= count << 1;
                state->scale -= state->scaleStep;
                if (i < left) {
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
    sub->data.draw.flags &= OPP_TRAIL_HOLD_PHASE;
    if (sub->data.draw.flags == 0) {
        other->data.draw.playback.yodare.phase += 0x200;
    }
    pool->packetCursor = packet;
}

void *op_flash_ot(u8 *buffer, u32 color, u8 blend, u8 fix);

void opp_flash(ScriptThread *th, OpusPool *pool)
{
    ScriptSub *sub = th->sub;
    int rgba;

    OPP_PACK_COLOR(rgba, sub);
    pool->packetCursor = op_flash_ot(pool->packetCursor, rgba, sub->scratch.ub[0], sub->scratch.ub[1]);
}

void op_packet_add_ot_model(OpChain10 *pkt, int qwc, int prio, int unused);

typedef struct OppHazeArgs {
    u16 otherBuffer, width, height;
} OppHazeArgs;

/* Project the displacement vector and draw a distorted frame sample. */
void opp_dtt(ScriptThread *th, OpusPool *pool)
{
    ScriptSub *sub = th->sub;
    const OppHazeArgs *args;
    GsEnvPacket *env;
    KeHazeArg *haze;
    u8 *pkt;
    s32 tbp;                    /* texture base: one of the two frame buffers */
    float sx;
    float sy;
    u32 swap;                   /* nonzero samples the other buffer */

    if (owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) {
        return;
    }
    args = (const OppHazeArgs *)sub->scratch.p;
    env = &g_GsEnvInitPacket;
    haze = (KeHazeArg *)th->scratch.bytes;
    MMI_SQ_ZERO(0, haze);
    {
        float *dst = haze->color;
        u32 *src = &sub->data.draw.color.word;

        haze->pos[3] = 1.0f;
        OPP_UNPACK_COLOR(dst, src);
    }
    op_unit_m_scale(th->modelMatrix, 0.0625f);
    OPP_COPY_SUB_POS_TO_M40(th, sub);
    {
        void *local = opus_local_get(th, sub);
        op_apply_m_w1((Vec4 *)th->modelMatrix[3], local, th->workMatrix.vectors);
    }
    *(u_long128 *)haze->pos = *(u_long128 *)th->modelMatrix[3];
    haze->pos[3] = 1.0f;
    op_unit_m(th->result.values[0]);
    op_rot_m(th, th, sub->params[0].xyz);
    MMI_SQ_ZERO(0x40, th);
    th->workMatrix.values[0][2] = sub->params[1].w * 0.0625f;
    op_apply_m_w1(th->workMatrix.vectors, &th->result.vectors[0], th->workMatrix.vectors);
    MMI_SQ_ZERO(0xB0, th);
    op_apply_m_w1(&th->result.vectors[0], (Vec4 *)th->modelMatrix, th->workMatrix.vectors);
    haze->tbl = th->screenMatrix;
    haze->mtx = th->screenMatrix;
    haze->offset[0] = th->result.vectors[0].x;
    haze->offset[1] = th->result.vectors[0].y;
    haze->offset[2] = th->result.vectors[0].z;
    haze->offset[3] = 0.0f;
    sx = (float)args->width * 0.0625f;
    sy = (float)args->height * 0.0625f;
    tbp = gsEnvData(&env->frame) & 0x1FF;
    swap = args->otherBuffer;
    haze->width = sx * sub->params[0].w * (1.0f / 256.0f);
    haze->height = sy * sub->params[0].w * (1.0f / 256.0f);
    if (swap != 0) {
        if (tbp == 0) {
            tbp = OP_FRAME_BLOCKS;
        } else {
            tbp = 0;
        }
    } else {
        if (tbp != 0) {
            tbp = OP_FRAME_BLOCKS;
        }
    }
    pkt = pool->packetCursor;
    /* Sample 512 x 256 texels from the selected frame buffer. */
    haze->tex0 = SCE_GS_SET_TEX0(tbp, 8, SCE_GS_PSMCT32, 9, 8, 0, 0, 0, 0, 0, 0, 0);
    haze->out = pkt + 0x10;
    haze->scissor = gsEnvData(&env->scissor);
    haze->xyoffset = gsEnvData(&env->xyoffset);
    KeHaze_InitDrawRegs(haze);
    if (KeHaze_MkGifPk(haze)) {
        u8 *end = haze->out;
        pool->packetCursor = end;
        op_packet_add_ot_model((OpChain10 *)pkt, (s32)(end - pkt) >> 4, haze->depth / 0x3000, 0);
    }
}

extern OppAnimHandler g_OppAnimHandlerTable[];
extern float eff_sin_t[];
void opus_chara_root_m_get(void *dst, Chr *chr);
void opus_get_bone_matrix(void *dst, Chr *chr, int id);

/* Convert radius, height and angle into vf16. Leave 1/16 in vf31.x for
 * the caller to apply after adding the optional finish position. */
static inline void oppPolarPosition(ScriptThread *th, AnimWork *work)
{
    union { float value; u32 bits; } input;
    u32 angle; /* 4096 steps for one turn */
    float *table;
    float ratio;

    input.value = work->position.parts.xyz[2];
    angle = input.bits;
    VU0_FTOI0_INPLACE(angle);
    table = eff_sin_t;
    /* DEBT(FAKE): hides the table address so that only its `lui` half is shared with the reload below */
    __asm__("" : "+r"(table));
    angle &= 0xFFF;
    ratio = table[angle];
    th->drawMatrix[0][0] = ratio * work->position.parts.xyz[0];
    angle = (angle + 0x400) & 0xFFF;
    ratio = table[angle];
    th->drawMatrix[0][2] = ratio * work->position.parts.xyz[0];
    th->drawMatrix[0][1] = work->position.parts.xyz[1];
    OPP_ANM_LOAD_POLAR(th);
}

/* Run the commands from pc on until one of them yields; returns where to go on, 0 at the end. */
static inline u8 *oppAnmmRunCommand(ScriptThread *th, OpusPool *pool, u8 *pc, AnimWork *work)
{
    th->flags = *(u16 *)pc;
    pc = g_OppAnimHandlerTable[th->flags & 0xFF](th, pool, pc, work);
    if (th->yieldTicks == 0) {
        return oppAnmmRunCommand(th, pool, pc, work);
    }
    return pc;
}

void opp_anmm(ScriptThread *th, OpusPool *pool)
{
    ScriptSub *sub;
    OppAnimList *list;
    ShapeDrawParams *draw;
    AnimWork *work;
    ScriptSub *slot;
    ShapeAnimation *animation;
    void *local;
    u8 *packet;
    u8 *pc;
    Chr *chr;
    s32 i;
    OpShapePacket *model;
    register u32 id EE_ONLY(__asm__("$8")); /* DEBT(REG): without t0 the bone lookup reuses v0. */
    s64 paused; /* 64 bits: a 32-bit zero is stored again below */

    sub = th->sub;
    list = sub->scratch.animations;
    th->yieldTicks = 0;
    work = list->entries;
    local = opus_local_get(th, sub);
    op_m_copy(th->workMatrix.values, local);
    draw = &th->result.shape;
    th->result.words[2] = 0;
    {
        const u32 *params = &list->drawParams.word;

        th->result.words[3] = *params;
    }
    draw->flags = OPP_SHAPE_DEFAULT_FLAGS;
    draw->field18 = 0;
    draw->secondMatrix = *(void **)&draw->matrix = th->modelMatrix;
    packet = pool->packetCursor;
    for (i = 0; i < list->count; i++, work++) {
        pc = work->pc;
        if (pc == 0) {
            continue;
        }
        slot = &pool->slots.subs[work->subIndex];
        if (th->updatesPaused != 0) {
            th->result.shape.color = work->position.parts.color.word;
            OPP_ANM_LOAD(16, work, position);
        } else {
            if (--work->control.state.commandDelay == 0) {
                pc = oppAnmmRunCommand(th, pool, pc, work);
                work->control.state.commandDelay = th->yieldTicks;
                work->pc = pc;
                th->yieldTicks = 0;
                if (pc == 0) {
                    continue;
                }
            }
            OPP_ANM_LOAD(16, work, position);
            OPP_ANM_LOAD(17, work, velocity);
            OPP_ANM_LOAD(18, work, acceleration);
            OPP_ANM_INTEGRATE(work, th);
        }
        switch (work->finishMode) {
        case OPP_FIN_CARTESIAN:
            OPP_ANM_SCALE(OPP_SIXTEENTH_BITS);
            break;
        case OPP_FIN_POLAR_OFFSET:
            oppPolarPosition(th, work);
            OPP_ANM_LOAD(30, work, finishArgs);
            OPP_ANM_ADD_VF30_SCALE();
            break;
        case OPP_FIN_POLAR:
            oppPolarPosition(th, work);
            OPP_ANM_SCALE_KEPT();
            break;
        case OPP_FIN_BONE_LERP:
            chr = (Chr *)owu_chr_hd[slot->characterId];
            Ch_ElemGetPos(chr, (s32)work->finishArgs[0], 0, (Vec4 *)th->drawMatrix[0]);
            Ch_ElemGetPos(chr, (s32)work->finishArgs[1], 0, (Vec4 *)th->drawMatrix[1]);
            id = OP_SPR_BASE;
            __asm__("" : : "r"(id)); /* DEBT(FAKE): keep the unused constant */
            OPP_ANM_SCALE_VF27(OPP_SIXTEENTH_BITS);
            OPP_ANM_LOAD(29, work, finishArgs);
            OPP_ANM_ADD_LERP(th);
            break;
        case OPP_FIN_BONE_LOCAL: {
            float len;
            void *root;
            void *bone;
            Vec4 *pos;

            OPP_ANM_SAVE(th);
            id = slot->characterId;
            root = th->scratch.matrix;
            bone = th->scratch.bytes + 0x40;
            pos = (Vec4 *)th->drawMatrix[0];
            chr = (Chr *)owu_chr_hd[id];
            len = Ch_GetDataScale(chr);
            opus_chara_root_m_get(root, chr);
            opus_get_bone_matrix(bone, chr, (s32)work->finishArgs[0]);
            op_mul_m(root, root, bone);
            op_xyz_scale(&pos->x, pos, 10.0f / len);
            op_apply_m_w1(pos, root, pos);
            OPP_ANM_RELOAD(th);
            break;
        }
        }
        OPP_ANM_MATRIX(work, th, eff_sin_t);
        paused = th->updatesPaused;
        if (paused == 0) {
            animation = work->animation;
            if (animation == 0) {
                continue;
            }
            if (--work->control.state.frameDelay == 0) {
                s32 frame;
                ShapeFrame *entry;

                work->control.state.frame++;
                frame = work->control.state.frame;
                if (frame >= animation->frameCount) {
                    frame = (u8)(animation->frameCount - 1);
                    entry = &animation->frames[frame];
                    if (entry->flags & SHAPE_FRAME_LOOP) {
reset:
                        work->control.state.frame = 0;
                        frame = 0;
                    } else {
                        if (work->control.state.flags & OPP_ANIM_REPEAT) {
                            goto reset; /* DEBT(GOTO): joining the conditions shortens the frame advance. */
                        }
                        work->pc = 0;
                        continue;
                    }
                }
                entry = &animation->frames[frame];
                work->control.state.frameDelay = entry->duration / OPP_FRAME_TICKS;
            }
        }
        if (owu_chr_drawoff_back[slot->characterId] & slot->flags.drawOffMask) {
            continue;
        }
        animation = work->animation;
        if (animation == 0) {
            continue;
        }
        model = (OpShapePacket *)((work->control.state.frame + animation->frames)->offset + (sptr)animation);
        th->result.shape.packet = packet;
        packet = op_shape_draw(model, &th->result.shape);
    }
    pool->packetCursor = packet;
}


typedef struct OppAnmBlk {
    u8 pad00[0x10];
    s32 tableOffset; /* from the start of this block to its table of ShapeAnimation addresses */
} OppAnmBlk;

u8 *opp_anmm_end(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work) {
    th->yieldTicks = 0xFF;
    return 0;
}

u8 *opp_anmm_wait(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    th->yieldTicks = th->flags >> 8;
    return command + sizeof(u16);
}

u8 *opp_anmm_jump(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmd16 *jump = (OppCmd16 *)command;
    return command + jump->arg;
}

u8 *opp_anmm_wait_random(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    s32 random;

    OPP_RANDOM_BELOW_COUNT(random, th->flags >> 8);
    th->yieldTicks = random;
    return command + sizeof(u16);
}

u8 *opp_anmm_anm(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmd16 *select = (OppCmd16 *)command;
    ScriptSub *sub = &pool->slots.subs[work->subIndex];
    OppAnmBlk *resource = pool->resources[sub->resourceIndex].animation;

    work->animation = DISC_PTR(ShapeAnimation, ((DISC_WORD(ShapeAnimation) *)(resource->tableOffset + (sptr)resource))[select->arg]);
    /* Start at frame -1 with one tick left. The first update draws frame zero. */
    work->control.word = 0xFF010000;
    work->control.state.flags = sub->flags.drawOffMask;
    work->scale.word = 0x100;
    work->position.parts.color.word = 0x80808080;
    work->velocity.parts.colorStep.word = 0;
    work->acceleration.parts.angle.word = 0;
    return command + sizeof(*select);
}

u8 *opp_anmm_f(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    if (!((s16)th->flags & OPUS_MODE_MASK)) {
        work->control.state.flags |= OPP_ANIM_REPEAT;
    }
    return command + sizeof(u16);
}

#ifndef FFX_PARTIAL_EE
#include "ffx/opus_commands.h"

OpusDrawHandler g_OppDrawHandlerTable[19] PAL_DATA("opp_draw") = {
    0, opp_anm, opp_md, 0,
    opp_flash, opp_weapon_shadow, opp_gline, opp_blur,
    opp_dbg, opp_anmm, opp_anm_sippo, opp_et_ovl,
    opp_dtt, opp_mdc, opp_mdc_parallel4, opp_mdc_point4,
    opp_md_point4, opp_anm_yodare, opp_mimic
};

OppAnimHandler g_OppAnimHandlerTable[26] PAL_DATA("opp_anim") = {
    opp_anmm_end, opp_anmm_wait, opp_anmm_jump, opp_anmm_wait_random,
    opp_anmm_v, opp_anmm_vran, opp_anmm_vr, opp_anmm_anm,
    opp_anmm_f, opp_anmm_scale, opp_anmm_scale_random, opp_anmm_rgba,
    opp_anmm_fin, opp_anmm_rgba2, opp_anmm_sloop, opp_anmm_jloop,
    opp_anmm_branch_random, opp_anmm_rgba3, opp_anmm_gw_lf, opp_anmm_seq,
    opp_anmm_fin_en_bone5, opp_anmm_fin_en_bone3x, opp_anmm_scale_cscale, opp_anmm_gw_bscale,
    opp_anmm_sword_attribute, opp_anmm_gw_wscale
};
#endif
