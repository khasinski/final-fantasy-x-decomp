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
s32 Sg_GetCurExecFrames(void);

void opp_main(u16 id)
{
    ScriptThread *th = op_spr_alloc(0x400);
    OpusPool *r;
    /* DEBT(REG): Keep the slot base live across callbacks. */
    register ScriptSub *base __asm__("$21");
    float *m;
    s16 *seq;
    s32 i;
    ScriptSub *sub;
    u32 c;
    float *src;
    float *p4010;

    {
        /* DEBT(ORDER): address halves written apart to keep the original instruction order */
        u8 *z;
        u8 *tab;
        sptr x = id << 2;
        MIPS_HI(tab, D_0054D5E8); /* DEBT(FAKE) */
        z = &th->yieldTicks;
        MIPS_LO(tab, tab, D_0054D5E8);
        x += (sptr)tab;
        r = *(OpusPool **)x;
        base = r->slots.subs;
        MMI_SQ_ZERO(0, z);
    }
    if ((g_OpRuntimeState.pauseMasks[0] & g_OpRuntimeState.pauseMasks[1]) || Sg_GetCurExecFrames() == 0) {
        th->updatesPaused = 1;
    } else {
        th->updatesPaused = 0;
    }
    if (MsBattleChrStart()) {
        th->inBattle = 1;
    }
    OPP_COPY_MATRIX(th->localMatrix, g_OpCameraMatrix);
    MIPS_HI(src, g_OpScreenMatrix); /* DEBT(FAKE) */
    m = th->m2C0[0];
    MIPS_LO(src, src, g_OpScreenMatrix);
    OPP_COPY_MATRIX(m, src);
    {
        s32 h = th->listCursor;
        seq = r->slots.draw_list;
        i = seq[h];
    }
    if (i >= 0) {
        p4010 = src;
        do {
            s32 n;
            th->slotIndex = i;
            sub = &base[i];
            th->sub = sub;
            if (sub->matrixFlags & OPUS_ALT_MATRIX) {
                OPP_COPY_MATRIX(m, g_OpViewScreenMatrix);
            }
            c = sub->drawSelector;
            if (c & OPUS_POOL_DRAW) {
                OpusCallbacks *callbacks = r->callbacks;
                /* DEBT(REG): Load the draw table in the indirect call register. */
                register OpusDrawHandler *tb __asm__("$2");
                c &= 0x7F;
                tb = callbacks->draw;
                tb[c](th, r);
            } else {
                g_OppDrawHandlerTable[c](th, r);
            }
            n = (u16)th->listCursor + 1;
            th->listCursor = n;
            if (sub->matrixFlags & OPUS_ALT_MATRIX) {
                OPP_COPY_MATRIX(m, p4010);
            }
            i = seq[(s16)n];
        } while (i >= 0);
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
    float f0;
    s32 c;
    float rot;
    register u8 *m80 __asm__("$19"); /* DEBT(REG): Keep the scale matrix in s3 across local transform calls. */
    u8 *m80b;
    register u8 *p __asm__("$16"); /* DEBT(REG): Reuse s0 for the two output matrices. */
    uptr r3;
    u8 *m2C0;

    dst->color.word = sub->data.draw.color.word;
    {
        s32 h = sub->data.draw.playback.anim.scale;
        t = (s8 *)sub->a8.ub;
        c = t[0];
        f0 = (float)h;
        h = sub->data.draw.playback.anim.rotation;
        rot = (float)h;
    }
    switch (c) {
    case 1:
        f0 = sub->params[0].w;
        break;
    case 2:
        OPP_CLAMP_ALPHA(sub, 0, dst, r3)
        break;
    }
    switch (t[1]) {
    case 1:
        f0 = sub->params[1].w;
        break;
    case 2:
        OPP_CLAMP_ALPHA(sub, 1, dst, r3)
        break;
    }
    m80 = (u8 *)thread->m80;
    {
        u32 c0 = sub->data.draw.flags;
        u32 offsets = sub->data.draw.textureOffsets.packed;
        dst->flags = c0;
        thread->result.words[2] = offsets;
    }
    m80b = m80;
    op_unit_m_scale(m80, f0 * 0.000244140625f);
    if (t[2] != 0) {
        op_rot_m(m80, m80, sub->params[0].xyz);
    } else if (rot != 0.0f) {
        op_rot_m_z((Vec4 *)m80, (Vec4 *)m80, rot);
    }
    OPP_COPY_SUB_POS_TO_M40(thread, sub);
    {
        void *l = opus_local_get(thread, sub);
        __asm__("" :  : "r"(l)); /* DEBT(ORDER): Prepare the local transform before the destination vector. */
        op_apply_m_w1((Vec4 *)thread->m80[3], l, (Vec4 *)thread->m40);
    }
    __asm__(""); /* DEBT(ORDER): Finish the transform before preparing the projection matrix. */
    p = (u8 *)thread->mC0;
    if (sub->data.draw.flags & 0x100) {
        float k = 0.0625f;
        float x = thread->m80[3][0];
        float y = thread->m80[3][1];
        float z = thread->m80[3][2];
        thread->m80[3][0] = x + sub->params[0].xyz[0] * k;
        thread->m80[3][1] = y + sub->params[0].xyz[1] * k;
        thread->m80[3][2] = z + sub->params[0].xyz[2] * k;
    }
    m2C0 = (u8 *)thread->m2C0;
    {
        u8 *a2 = m80b;
        __asm__("" : "+r"(a2)); /* DEBT(ORDER): Set the third matrix argument before the other two. */
        op_mul_m(p, m2C0, a2);
    }
    {
        r3 = (uptr)b->packetCursor;
        dst->matrix = p;
        dst->packet = (void *)r3;
    }
    p = thread->scratch.bytes;
    if (sub->data.draw.params.half[1] != 0) {
        {
            u8 *a1 = m80;
            __asm__ volatile("" : "+r"(a1)); /* DEBT(ORDER): Set the copy source before storing the secondary matrix pointer. */
            dst->secondMatrix = p;
            op_m_copy(p, a1);
        }
        thread->scratch.matrix[3][2] += (float)sub->data.draw.params.half[1] * 0.0625f;
        op_mul_m(p, m2C0, p);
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
                if ((((n - 1) & 0xFFFF) + a->frames)->flags & 0x80) {
                    sub->data.draw.playback.anim.index = 0;
                zero:
                    n = 0;
                } else {
                    if (sub->data.draw.flags & 0x8000) {
                        sub->data.draw.playback.anim.index = 0;
                        goto zero; /* DEBT(GOTO): rotated loop; structured loop likely original */
                    }
                    opus_draw_off(&b->slots, thread->slotIndex);
                    --thread->listCursor;
                    sub->flags.events |= 0x8000;
                    return;
                }
            }
            e = n + a->frames;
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
    OPP_TRAIL_COLOR_NEXT(w, buffer, reg4, md, c); \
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
    register u32 idx __asm__("$21"); /* DEBT(REG): Keep the ring index in s5 across draws. */
    s32 s7;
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
        u32 d;
        OpFifoPoint *base;
        OpFifoPoint *q;

        d = res->capacity;
        s7 = idx - 1;
        goto top; /* DEBT(GOTO): rotated loop; structured loop likely original */
    next:
        d = res->capacity;
        goto top; /* DEBT(GOTO): rotated loop; structured loop likely original */
    skip:
        s7 = a0 - 1;
    top:
        a0 = s7 & 0xFFFF;
        {
            u32 r = a0 % d;
            base = ACD_V(OpFifoPoint *, sp.base);
            q = &base[r];
        }
        f2 = q->point.distance.value;
        if (!(t <= f2)) {
            goto other_path; /* DEBT(GOTO): rotated loop; structured loop likely original */
        }
        {
            u32 kk = sp.k;
            long z;
            r2 = idx % d;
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
                    __asm__ volatile("" : "+r"(s7), "+r"(a0) : "f"(f0)); /* DEBT(ORDER): Materialize the previous index before masking it. */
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
                goto next; /* DEBT(GOTO): rotated loop; structured loop likely original */
            }
        }
        goto done; /* DEBT(GOTO): rotated loop; structured loop likely original */
    other_path:
        {
            u32 j1;
            r2 = sp.j;
            idx = a0;
            j1 = r2 + 1;
            r2 = res->count;
            ACD_SEQ();
            j1 &= 0xFFFF;
            sp.j = j1;
            if (j1 < r2) {
                goto skip; /* DEBT(GOTO): rotated loop; structured loop likely original */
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


typedef struct {
    u8 *b;
    ScriptSub *other;
    u8 *dst;
    u8 *pkt;
    void *l;
    s32 j;
    u8 *m40;
    s32 n;
    s32 s7;
} YodSpill;

/* The trail update reuses the first two rows of the thread matrix. */
typedef struct OppTrailStep {
    Vec4 offset;
    u32 hits;                   /* points clamped to the height limit */
} OppTrailStep;

#define TRAIL_STEP(th) ((OppTrailStep *)(th)->m40)
/* DEBT(FAKE): read of a spill slot (reload at this use) */
#define YOD_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define YOD_SEQ() __asm__("")
/* DEBT(FAKE): empty asm statement that makes the compiler forget the spill-slot contents (forces the reload) */
#define YOD_MEM() __asm__("" : : : "memory")
void opp_anm_yodare(ScriptThread *th_, OpusPool *b_)
{
    YodSpill sp;
    register ScriptThread *th __asm__("$17") = th_; /* DEBT(REG): Keep the thread base in s1 across calls. */
    ScriptSub *sub;
    OpPointFifo *res;
    OpFifoPoint *s3;
    OpFifoPoint *base;
    u8 *m100;
    OppTrailDrawState *w;
    register sptr n0 __asm__("$20"); /* DEBT(REG): Keep the initial segment count and projection matrix in s4. */
    u32 idx;
    s32 i; /* not pinned: $30 liveness is not tracked for explicit register variables */
    float lim;
    float t;
    float dt;
    float f3;
    u32 a2;
    u32 a1;
    u16 *events;
    u8 *rv;
    float big;
    register uptr r2 __asm__("$2");
    register uptr r3 __asm__("$3");
    OpFifoPoint *pp3;
    register u8 *p4 __asm__("$4");
    register u32 r5 __asm__("$5");
    register ScriptSub *o6 __asm__("$6");

    sub = TRAIL_SLOT(th);
    sp.b = (u8 *)b_;
    {
        r5 = sub->flags.drawOffMask;
        r3 = sub->characterId;
        MIPS_HI(p4, owu_chr_drawoff_back);
        MIPS_LO(p4, p4, owu_chr_drawoff_back);
        if (*(u8 *)(r3 + (uptr)p4) & r5) {
            return;
        }
    }
    YOD_MEM();
    {
        s32 id = sub->a8.h;
        ScriptSub *a1v;
        a1v = sub;
        sp.other = opus_no_get((OpusPool *)sp.b, a1v, id); /* DEBT(CAST): a typed pool spill moves the store ahead of the s5 save. */
    }
    {
        s32 h = (s16)sub->a8.operands[1];
        __asm__(""); /* DEBT(ORDER): Load the height before the threshold constant. */
        big = 10000.0f;
        __asm__(""); /* DEBT(ORDER): Materialize the threshold before converting the height. */
        lim = (float)h;
    }
    res = sub->work.fifo;
    if (big <= lim) {
        lim = 65536.0f;
    } else {
        float g = MsGetChrGround(sub->characterId);
        float pr = lim * 0.0625f;
        lim = g + pr;
    }
    {
        u32 c = res->capacity;
        float f1;
        float f2;
        float f0;
        r3 = (uptr)th->m40;
        sp.m40 = (u8 *)r3;
        YOD_SEQ();
        p4 = (u8 *)r3;
        YOD_SEQ();
        f1 = (float)(s32)c;
        f2 = 0.0625f;
        YOD_SEQ();
        f0 = sub->params[1].w;
        o6 = sp.other;
        s3 = &res->points[2 * c - 1];
        f0 /= f1;
        idx = res->head;
        base = res->points;
        t = 0.0f;
        dt = f0 * f2;
        op_xyz_scale((float *)p4, (Vec4 *)o6->params[1].xyz, 0.00390625f);
    }
    TRAIL_STEP(th)->hits = 0;
    YOD_SEQ();
    a2 = res->capacity;
    {
        r2 = idx % a2;
        __asm__("" :  : "r"(r2)); /* DEBT(ORDER): Keep the remainder separate from the shifted byte offset. */
        r5 = r2 * sizeof(OpFifoPoint);
        pp3 = TRAIL_POINT_AT(base, r5);
        s3->quad = pp3->quad;
    }
    YOD_MEM();
    {
        float y = s3->point.y;
        s3->point.distance.value = t;
        if (lim <= y) {
            s3->point.y = lim;
            TRAIL_STEP(th)->hits += 1;
            YOD_SEQ();
            a2 = res->capacity;
        }
    }
    YOD_MEM();
    i = 1;
    s3--;
    t = dt + t;
    if (i < (s32)a2) {
        {
            ScriptSub *o = sp.other;
            events = &sub->flags.events;
            a1 = res->capacity;
            f3 = o->params[0].xyz[0];
        }
        do {
            OPP_TRAIL_FOLLOW(s3, th, dt, t, lim, TRAIL_STEP(th)->hits);
            OPP_TRAIL_NEXT_INDEX(i);
            t += dt;
            OPP_TRAIL_NEXT_POINT(s3);
        } while (i < (s32)a2);
    } else {
        r3 = (uptr)sp.other;
        events = &sub->flags.events;
        a1 = res->capacity;
        f3 = ((ScriptSub *)r3)->params[0].xyz[0];
    }
    {
        u32 v;
        OPP_TRAIL_GET_HITS(v, th, TRAIL_STEP(th)->hits);
        if (v == a1) {
            r3 = (s16)*events;
            r3 |= 1;
            *events = r3;
        }
    }
    {
        s32 c1;
        c1 = (s32)f3;
        if (c1 <= 0) {
            return;
        }
        p4 = (u8 *)(sptr)(s32)sp.other->params[1].w;
        {
            s32 nv = c1 - (s32)(sptr)p4;
            sp.n = nv;
            n0 = nv;
            if (nv <= 0) {
                return;
            }
        }
        {
            ScriptSub *o;
            float zero;

            o = YOD_V(ScriptSub *, sp.other);
            s3 = &base[a2];
            w = (OppTrailDrawState *)(th->scratch.bytes + 0x40);
            zero = 0.0f;
            lim = s3->point.distance.value;
            dt = (o->params[0].xyz[1] / f3) * 0.0625f;
            t = dt * f3;
            if (zero < dt) {
                if (lim < t) {
                    dt = lim / f3;
                }
            } else {
                dt = zero;
            }
            o6 = sp.other;
            w->phase = sub->data.draw.playback.yodare.phase;
            w->scaleStep = (sub->params[0].w - o6->params[0].w) / f3;
            w->scale = sub->params[0].w - w->scaleStep * (float)(s32)(sptr)p4;
            {
                INIT_TRAIL_COLOR(w, sub, o6, c1, (s32)(sptr)p4, r3);
            }
        }
    }
    sp.dst = (u8 *)th;
    t = 0.0f;
    {
        void *l;
        u32 c80;
        u8 *m80;
        u32 c4;
        l = opus_local_get(th, sub);
        i = 0;
        sp.l = l;
        YOD_SEQ();
        {
            u8 *m40 = sp.m40;
            sp.j = 0;
            op_m_copy(m40, l);
        }
        c80 = 0x80;
        th->result.shape.field18 = 0;
        m80 = (u8 *)th->m80;
        *(u8 **)&th->result.shape.matrix = m80;
        th->result.shape.flags = c80;
        c4 = res->capacity;
        th->result.words[2] = 0;
        a2 = c4 & 0xFFFF;
        th->result.words[3] = 0;
        r2 = a2 * sizeof(*s3);
        c4 -= 1;
        s3 = TRAIL_POINT_AT(base, r2);
        idx = c4 & 0xFFFF;
        r2 = (uptr)sp.b;
        r2 = (uptr)((OpusPool *)r2)->packetCursor;
        sp.pkt = (u8 *)r2;
    }
    if (n0 > 0) {
        u32 a0;
        OpFifoPoint *q;

        r3 = idx - 1;
        sp.s7 = r3;
        goto top; /* DEBT(GOTO): rotated loop; structured loop likely original */
        /* DEBT(FAKE): an empty loop construct in front of the label gives it the 8-byte loop alignment of the
         * original (which was a real loop statement) */
        do {
        } while (0);
        for (;;) {
        next:
            a2 = res->capacity;
            goto top; /* DEBT(GOTO): rotated loop; structured loop likely original */
        skip:
            a0 -= 1;
            sp.s7 = a0;
        top:
            {
                u32 sv = YOD_V(s32, sp.s7);
                a0 = sv & 0xFFFF;
                r2 = a0 % a2;
                r2 *= sizeof(OpFifoPoint);
                q = TRAIL_POINT_AT(s3, r2);
            }
            lim = q->point.distance.value;
            if (!(t <= lim)) {
                goto other_path; /* DEBT(GOTO): rotated loop; structured loop likely original */
            }
            {
                u32 kk;
                kk = 0x70003F00;
                r3 = idx % a2;
                __asm__("" :  : "r"(r3)); /* DEBT(ORDER): Keep the remainder separate from the shifted byte offset. */
                r5 = r3 * sizeof(OpFifoPoint);
                pp3 = TRAIL_POINT_AT(s3, r5);
                OPP_TRAIL_LOAD_A(pp3);
                __asm__("" :  : "r"(kk)); /* DEBT(FAKE): preserve the dead scratchpad address load in v0 */
                OPP_TRAIL_LOAD_B(q);
                OPP_TRAIL_LOAD_T(t);
                    OPP_TRAIL_LERP_LOADED(th);
            }
            m100 = th->scratch.bytes;
            n0 = (sptr)th->m2C0;
            op_unit_m_scale(m100, w->scale * 0.000244140625f);
            op_apply_m_w1((Vec4 *)th->scratch.matrix[3], sp.l, (Vec4 *)th->mC0[3]);
            {
                u8 *m80a = (u8 *)th;
                m80a += 0x80;
                op_mul_m(m80a, (u8 *)n0, m100);
            }
            if (sub->data.draw.params.half[1] != 0) {
                th->result.shape.secondMatrix = m100;
                lim = (float)sub->data.draw.params.half[1];
                th->scratch.matrix[3][2] += lim * 0.0625f;
                op_mul_m(m100, (u8 *)n0, m100);
            } else {
                th->result.shape.secondMatrix = 0;
            }
            th->result.shape.packet = sp.pkt;
            YOD_SEQ();
            {
                DRAW_TRAIL_SEGMENT(rv, w, sub, sp.dst, th, r3, p4);
            }
            i += 1;
            {
                register float f2 __asm__("$f2"); /* DEBT(REG): Keep the phase step in f2 before conversion. */
                float f0;
                float f1;
                register float f3t __asm__("$f3"); /* DEBT(REG): Transfer the converted phase step through f3. */
                s32 sh;
                u32 e;
                o6 = sp.other;
                t += dt;
                f2 = o6->params[0].xyz[2];
                YOD_SEQ();
                sp.pkt = rv;
                MIPS_CVT_W_S(f3t, f2); /* DEBT(REG) */
                /* DEBT(FAKE): Explicit MIPS_MFC1 after cvt.w.s keeps trunc/mfc1 ahead of surrounding loads (C cast changes codegen). */
                MIPS_MFC1(sh, f3t);
                r2 = sp.n;
                f0 = w->scale;
                f1 = w->scaleStep;
                p4 = (u8 *)(sptr)(i < (s32)r2);
                e = w->phase;
                r2 = sh << 1;
                f0 -= f1;
                e -= r2;
                w->phase = e;
                w->scale = f0;
                if (p4) {
                    continue;
                }
            }
            goto done; /* DEBT(GOTO): rotated loop; structured loop likely original */
        other_path:
            {
                u32 j1;
                r2 = sp.j;
                idx = a0;
                j1 = r2 + 1;
                r2 = res->count;
                YOD_SEQ();
                j1 &= 0xFFFF;
                sp.j = j1;
                if (j1 < r2) {
                    goto skip; /* DEBT(GOTO): rotated loop; structured loop likely original */
                }
            }
            break;
        }
    }
done:
    sub->data.draw.flags &= 0x4000;
    if (sub->data.draw.flags == 0) {
        ScriptSub *o = sp.other;
        o->data.draw.playback.yodare.phase += 0x200;
    }
    {
        o6 = (ScriptSub *)sp.pkt;
        p4 = sp.b;
        ((OpusPool *)p4)->packetCursor = (u8 *)o6;
    }
}


void *op_flash_ot(u8 *p, u32 col, u8 a2, u8 a3);

void opp_flash(ScriptThread *o, OpusPool *b)
{
    ScriptSub *t = o->sub;
    register int rgba __asm__("$6"); /* DEBT(REG): rgba in $6 holds the packed color returned by the vector calculation. */

    OPP_PACK_COLOR(rgba, t);
    b->packetCursor = op_flash_ot(b->packetCursor, rgba, t->a8.ub[0], t->a8.ub[1]);
}

void op_unit_m(float *m);
void op_packet_add_ot_model(OpChain10 *pkt, int qwc, int prio, int unused);

/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define DTT_SEQ() __asm__("")

void opp_dtt(ScriptThread *th, OpusPool *b)
{
    ScriptSub *sub = th->sub;
    u16 *tp;
    GsEnvPacket *g;
    KeHazeArg *w;
    Vec4 *m80;
    Vec4 *m40;
    u8 *pkt;
    float one;
    float k;
    u32 c;
    s32 fl;
    u_long128 q;

    if (owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) {
        return;
    }
    tp = sub->a8.p;
    g = &g_GsEnvInitPacket;
    w = (KeHazeArg *)th->scratch.bytes;
    MMI_SQ_ZERO(0, w);
    one = 1.0f;
    {
        register float *dst __asm__("$5") = w->color; /* DEBT(REG): Prepare the floating-point color destination in a1. */
        register u32 *src __asm__("$4") = &sub->data.draw.color.word; /* DEBT(REG): Prepare the packed color source in a0. */
        w->pos[3] = one;
        OPP_UNPACK_COLOR(dst, src, c);
    }
    k = 0.0625f;
    m80 = (Vec4 *)th->m80;
    op_unit_m_scale(m80, k);
    *(u_long128 *)th->m40 = *(u_long128 *)sub->pos;
    DTT_SEQ();
    {
        void *l = opus_local_get(th, sub);
        m40 = (Vec4 *)th->m40;
        op_apply_m_w1((Vec4 *)th->m80[3], l, m40);
    }
    q = *(u_long128 *)th->m80[3];
    w->pos[3] = one;
    *(u_long128 *)w->pos = q;
    op_unit_m(th->result.values[0]);
    op_rot_m(th, th, sub->params[0].xyz);
    MMI_SQ_ZERO(0x40, th);
    th->m40[0][2] = sub->params[1].w * k;
    op_apply_m_w1(m40, &th->result.vectors[0], m40);
    MMI_SQ_ZERO(0xB0, th);
    op_apply_m_w1(&th->result.vectors[0], m80, m40);
    {
        u8 *v0p;
        u64 v0q;
        u32 dim;
        u32 t0;
        float f1;
        float f2;
        float f4;

        v0p = (u8 *)th->m2C0;
        dim = tp[1];
        w->tbl = v0p;
        w->mtx = v0p;
        DTT_SEQ();
        f2 = (float)(s32)dim * k;
        f4 = 0.00390625f;
        {
            float ox = th->result.vectors[0].x;
            DTT_SEQ();
            dim = tp[2];
            w->offset[0] = ox;
        }
        f1 = (float)(s32)dim;
        DTT_SEQ();
        v0q = g->frame.ad.data;
        {
            float oy = th->result.vectors[0].y;
            v0q &= 0x1FF;
            t0 = tp[0];
            DTT_SEQ();
            w->offset[1] = oy;
        }
        f1 *= k;
        fl = (s32)v0q;
        w->offset[2] = th->result.vectors[0].z;
        w->offset[3] = 0.0f;
        w->width = f2 * sub->params[0].w * f4;
        w->height = f1 * sub->params[0].w * f4;
        if (t0 != 0) {
            if (fl == 0) {
                fl = 0xD00;
            } else {
                fl = 0;
            }
        } else {
            if (fl != 0) {
                fl = 0xD00;
            }
        }
    }
    {
        u64 bits = 0x24020000;
        u64 hi = 0x200000000ULL;
        bits = fl | bits;
        pkt = b->packetCursor;
        {
            KeHazeArg *wa = w;
            u8 *e;
            u64 q50;
            u64 q40;
            __asm__ volatile("" : "+r"(wa)); /* DEBT(ORDER): Prepare the haze argument before finishing TEX0. */
            bits |= hi;
            e = pkt + 0x10;
            w->tex0 = bits;
            w->out = e;
            q50 = g->scissor.ad.data;
            w->scissor = q50;
            q40 = g->xyoffset.ad.data;
            w->xyoffset = q40;
            KeHaze_InitDrawRegs(wa);
        }
    }
    if (KeHaze_MkGifPk(w)) {
        u8 *e = w->out;
        b->packetCursor = e;
        op_packet_add_ot_model((OpChain10 *)pkt, (s32)(e - pkt) >> 4, w->depth / 0x3000, 0);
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
