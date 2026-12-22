/* tu_309 0x289808-0x28b480: low; ~ppp (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/haze.h"
#include "vu0.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_light.h"
#include "ffx/particle_work_ext.h"
#include "ffx/particle_entry.h"
#include "../particle_tail.h"

void KeShpRibbon_Step(ScriptWork *base, TailKey *arg, T6_PrEnt *ctx)
{
    TailWork *w;

    if (g_pppUpdatePaused != 0) {
        return;
    }
    w = SLOT_WORK(TailWork, base, ctx, 0);
    tailRecordPoint(base, w);
    tailStepColors(&w->colors, TAIL_COLOR_FIRST);
    if (base->frameTime == arg->frame) {
        tailApplyDelta(w, arg);
    }
}

void KeShpRibbon_Draw(ScriptWork *base, TailKey *ev, T6_PrEnt *ctx)
{
    TailDrawWork wk;
    T6_ColMgr *mng = ppvMng;
    TailWork *w;
    TailBuf *buf;
    Vec4 *pts;
    ShapeAnimation *anm;
    DISC_WORD(ShapeAnimation) *ref;
    OpShapePacket *shape;
    int n;
    int idx0;
    int idx;
    int old;
    int div;
    int frames;
    u32 time;
    u32 seed;
    float t;
    float dt;
    float step;
    float dstep;
    float acc;
    float seg;
    float rest;
    float r;
    /* The nested function captures buf, base and mng at 0x120..0x128.
     * VU0_TAIL_LOAD_RING replaces the initial scratch values loaded by
     * VU0_TAIL_SETUP before the renderer uses them. */
    inline void setup(void)
    {
        TAIL_COPY_MATRIX(buf->view, g_pppWorldViewMatrix);
        TAIL_COPY_MATRIX(buf->proj, g_pppScreenMatrix);
        buf->out[0].w = 0.0f;
        buf->out[1].w = 0.0f;
        VU0_TAIL_SETUP(buf, base->m10, mng->pose.scale);
    }

    if (g_pppUpdatePaused != 0) {
        return;
    }
    if (ev->animation == 0xFFFF) {
        return;
    }
    acc = 1.0f / 524288.0f;
    w = SLOT_WORK(TailWork, base, ctx, 0);
    buf = op_spr_alloc(sizeof(*buf));
    step = SLOT_WORK(s16, base, ctx, 1)[3] * (1.0f / 16384.0f);
    wk.color.x = ((s16)w->colors.start[0] * ppvMng->scale[0]) * acc;
    wk.color.y = ((s16)w->colors.start[1] * ppvMng->scale[1]) * acc;
    wk.color.z = ((s16)w->colors.start[2] * ppvMng->scale[2]) * acc;
    wk.color.w = ((s16)w->colors.start[3] * ppvMng->scale[3]) * acc * step;
    wk.current.x = ((s16)w->colors.end[0] * ppvMng->scale[0]) * acc;
    wk.current.y = ((s16)w->colors.end[1] * ppvMng->scale[1]) * acc;
    wk.current.z = ((s16)w->colors.end[2] * ppvMng->scale[2]) * acc;
    wk.current.w = ((s16)w->colors.end[3] * ppvMng->scale[3]) * acc * step;
    n = ev->count - 1;
    seg = n;
    sceVu0SubVector(&wk.previous, &wk.color, &wk.current);
    sceVu0DivVector(&wk.colorStep, &wk.previous, seg);
    /* DEBT(ORDER): the table slot's address in a variable puts the x18 store before the load */
    ref = &g_PppCurrentHeapMgr->tbl[ev->animation];
    wk.shape.draw.field18 = 0;
    anm = DISC_PTR(ShapeAnimation, *ref);
    wk.shape.draw.matrix = buf->out;
    wk.shape.draw.flags = 0x80;
    wk.shape.draw.params.depthBias = 0;
    wk.shape.draw.params.otIndex = 0;
    wk.shape.draw.params.p1 = 0;
    wk.shape.draw.params.p0 = 0;
    wk.shape.draw.secondMatrix = 0;
    sceVu0CopyMatrix(wk.basis, base->m10);
    sceVu0UnitMatrix(wk.projected);
    t = ev->startScale;
    step = ev->spacing;
    dt = (t - ev->endScale) / seg;
    dstep = step * (dt / t);
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->index;
    idx0 = idx;
    pts = w->points;
    sceVu0CopyVector(&wk.current, &pts[idx]);
    idx++;
    sceVu0CopyVector(&wk.previous, &wk.current);
    rest = step;
    if (idx0 == TAIL_POINTS - 1) {
        idx = 0;
    }
    sceVu0CopyVector(&wk.next, &pts[idx]);
    sceVu0SubVector(&wk.delta, &wk.next, &wk.previous);
    acc = KeVu0VecLen(&wk.delta);
    seg = acc;
    time = w->time;
    div = anm->frames[0].duration;
    frames = anm->packetCount;
    seed = w->seed;
    setup();
    VU0_TAIL_LOAD_RING(&wk.current, &wk.previous, &wk.delta, &wk.next);
    if (ev->drawFirst == 0) {
        goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    for (;;) {
        seed = (seed * 0x80D + 7) & 0xFFFF;
        r = (float)seed / 65535.0f;
        shape = shapePacketAt(anm, anm->frames[((time + seed) / div) % frames].offset);
        VU0_KE_FTOI0_SB4(&wk.shape.draw.color.channel[0], &wk.color);
        r = 1.0f - r * ev->scaleVariation;
        wk.tmp.x = t * r;
        VU0_TAIL_AXES_POS(&wk.tmp);
        if (ev->randomRoll != 0) {
            wk.tmp.x = eff_sin_t[seed >> 4];
            wk.tmp.y = eff_sin_t[((seed + 0x4000) >> 4) & 0xFFF];
            VU0_TAIL_ROLL_AXES(&wk.tmp);
        }
        /* the original never builds the third column (vf4) but still projects and stores it: see VU0_TAIL_PROJECT */
        VU0_TAIL_PROJECT();
        wk.shape.draw.packet = g_pppPacketPtr;
        VU0_TAIL_STORE(buf);
        g_pppPacketPtr = op_shape_draw(shape, &wk.shape.draw);
        VU0_TAIL_LOAD_STATE(buf);
    skip:
        if (n == 0) {
            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        VU0_KE_SUB_XYZW(&wk.color, &wk.color, &wk.colorStep);
        step -= dstep;
        t -= dt;
        if (step <= 0.0f) {
            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        for (;;) {
            if (step <= acc) {
                wk.tmp.x = rest / seg;
                VU0_TAIL_LERP(&wk.tmp);
                rest += step;
                acc -= step;
                break;
            }
            /* DEBT(ORDER): the old index in a variable of its own gives the original's move/xori/addiu order */
            old = idx;
            idx++;
            if (old == TAIL_POINTS - 1) {
                idx = 0;
            }
            if (idx == idx0) {
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            VU0_TAIL_NEXT(&pts[idx]);
            rest -= seg;
            VU0_TAIL_SEG_LENGTH(&wk.tmp);
            seg = wk.tmp.x;
            acc += seg;
        }
        n--;
    }
done:
    op_spr_free(sizeof(*buf));
    if (g_pppUpdatePaused == 0) {
        w->time += ev->rate;
    }
}


void KeShpRibbon_Con(ScriptWork *base, T6_PrEnt *ctx)
{
    TailStorage *w = SLOT_WORK(TailStorage, base, ctx, 0);

    tailReset(w, 1);
}

void KeShpRibbon_Con2(ScriptWork *base, T6_PrEnt *ctx) {
    TailStorage *w = SLOT_WORK(TailStorage, base, ctx, 0);

    tailReset(w, 0);
}

void pppKeShpTailPht(ScriptWork *base, TailHazeKey *arg, T6_PrEnt *ctx)
{
    TailHazeWork *w;
    Vec4 tmp;
    s32 i;

    if (g_pppUpdatePaused != 0) {
        return;
    }
    w = SLOT_WORK(TailHazeWork, base, ctx, 0);
    if (base->frameTime == 0) {
        Vec4 *p = w->points;
        sceVu0CopyVector(&tmp, &base->position.vector);
        tmp.w = 1.0f;
        for (i = TAIL_HAZE_POINTS; i > 0; i--, p++) {
            sceVu0CopyVector(p, &tmp);
        }
    }
    if (w->index == 0) {
        w->index = TAIL_HAZE_POINTS;
    }
    w->index--;
    KeVu0CopyVecXYZ(&w->points[w->index], &base->position.vector);
    tailStepColors(&w->colors, TAIL_ACCELERATION_FIRST);
    w->offset.velocity += w->offset.acceleration;
    w->offset.value += w->offset.velocity;

    if (base->frameTime == arg->frame) {
        w->colors.start[0] += arg->delta.start[0];
        w->colors.start[1] += arg->delta.start[1];
        w->colors.start[2] += arg->delta.start[2];
        w->colors.start[3] += arg->delta.start[3];
        w->colors.startVelocity[0] += arg->delta.startVelocity[0];
        w->colors.startVelocity[1] += arg->delta.startVelocity[1];
        w->colors.startVelocity[2] += arg->delta.startVelocity[2];
        w->colors.startVelocity[3] += arg->delta.startVelocity[3];
        w->colors.startAcceleration[0] += arg->delta.startAcceleration[0];
        w->colors.startAcceleration[1] += arg->delta.startAcceleration[1];
        w->colors.startAcceleration[2] += arg->delta.startAcceleration[2];
        w->colors.startAcceleration[3] += arg->delta.startAcceleration[3];
        w->colors.end[0] += arg->delta.end[0];
        w->colors.end[1] += arg->delta.end[1];
        w->colors.end[2] += arg->delta.end[2];
        w->colors.end[3] += arg->delta.end[3];
        w->colors.endVelocity[0] += arg->delta.endVelocity[0];
        w->offset.value += arg->offset.value;
        w->colors.endVelocity[1] += arg->delta.endVelocity[1];
        w->offset.velocity += arg->offset.velocity;
        w->colors.endVelocity[2] += arg->delta.endVelocity[2];
        w->colors.endVelocity[3] += arg->delta.endVelocity[3];
        w->offset.acceleration += arg->offset.acceleration;
        w->colors.endAcceleration[0] += arg->delta.endAcceleration[0];
        w->colors.endAcceleration[1] += arg->delta.endAcceleration[1];
        w->colors.endAcceleration[2] += arg->delta.endAcceleration[2];
        w->colors.endAcceleration[3] += arg->delta.endAcceleration[3];
    }
}


void sceVu0ApplyMatrix(void *, void *, void *);
void op_packet_add_ot_model(void *, u32, int, int);

static inline void hazeSelectFrame(KeHazeArg *haze, SgDBuffDc *dbuf, s32 index)
{
    SgDrawPackets *draw = (SgDrawPackets *)((u8 *)dbuf + SG_DRAW_OFFSET(index & 1));
    u64 frame = draw->frame.data;
    u64 base = ((frame & 0xFF) << 5) | (10ULL << 30);
    u64 format = (((frame >> 24) & 0x3F) << 20) | (((frame >> 16) & 0x3F) << 14);

    haze->tex0 = (base | format) | (10ULL << 26);
    haze->scissor = draw->scissor.data;
    haze->xyoffset = draw->xyoffset.data;
}

static inline void hazeSetFlags(KeHazeArg *a, s32 flags)
{
    __builtin_memcpy(&a->offset[3], &flags, sizeof(flags));
}

/* The trail drawer of KeShpRibbon_Draw with a refraction ("Pht") quad drawn behind every copy: draws the shape n times
 * along the ring of recorded positions with fading colour and scale, each copy optionally rolled by a random angle. */
void pppKeShpTailPhtDraw(ScriptWork *base, TailHazeKey *ev, T6_PrEnt *ctx)
{
    /* DEBT(FAKE): the work data is one struct, so that each member address is a single frame-pointer sum (see
     * KeShpTrailGrad_Draw in particle_288570.c). */
    struct {
        Vec4 m0[4];
        Vec4 m1[4];
        Vec4 rot[4];
        Vec4 cur;
        Vec4 prev;
        Vec4 diff;
        Vec4 next;
        Vec4 col;
        Vec4 dcol;
        KeHazeArg ctx;
        ShapeDrawParams draw;
        u8 padDraw[16];
        float sx;
        float sy;
    } wk;
    s32 dbIdx;
    Vec4 *pts;
    ShapeAnimation *anm;
    int idx0;
    u32 time;
    int div;
    T6_ColMgr *mng = ppvMng;
    ParticleModelMatrix *w2 = SLOT_WORK(ParticleModelMatrix, base, ctx, 2);
    u16 *c;
    u16 *q;         /* second colour of the work area (w->colors.end) */
    float al;
    TailHazeWork *w;
    DISC_WORD(ShapeAnimation) *ref;
    OpShapePacket *shape;
    SgDBuffDc *dbuf;
    u8 *p;
    int n;
    int idx;
    int old;
    int frames;
    u32 seed;
    float t;
    float dt;
    float step;
    float dstep;
    float acc;
    float seg;
    float rest;
    float r;
    float sn;
    float cs;

    if (ev->animation == 0xFFFF) {
        return;
    }
    c = SLOT_WORK(u16, base, ctx, 1);
    w = SLOT_WORK(TailHazeWork, base, ctx, 0);
    wk.ctx.color[0] = (s16)c[0] >> 7;
    wk.ctx.color[1] = (s16)c[1] >> 7;
    wk.ctx.color[2] = (s16)c[2] >> 7;
    al = (s16)c[3] >> 7;
    step = al * (1.0f / 128.0f);
    wk.col.x = (s16)w->colors.start[0] >> 7;
    wk.col.y = (s16)w->colors.start[1] >> 7;
    wk.col.z = (s16)w->colors.start[2] >> 7;
    wk.col.w = ((s16)w->colors.start[3] >> 7) * step;
    q = w->colors.end;
    wk.cur.x = (s16)q[0] >> 7;
    wk.cur.y = (s16)q[1] >> 7;
    wk.cur.z = (s16)q[2] >> 7;
    wk.cur.w = ((s16)q[3] >> 7) * step;
    wk.ctx.color[3] = al;
    n = ev->count - 1;
    seg = n;
    sceVu0SubVector(&wk.prev, &wk.col, &wk.cur);
    sceVu0DivVector(&wk.dcol, &wk.prev, seg);
    ref = &g_PppCurrentHeapMgr->tbl[ev->animation];
    wk.draw.field18 = 0;
    wk.draw.flags = 0x80;
    anm = DISC_PTR(ShapeAnimation, *ref);
    wk.draw.params.depthBias = 0;
    wk.draw.params.otIndex = 0;
    wk.draw.params.p1 = 0;
    wk.draw.params.p0 = 0;
    wk.draw.matrix = wk.m1;
    wk.draw.secondMatrix = 0;
    sceVu0CopyMatrix(wk.m0, base->m10);
    sceVu0UnitMatrix(wk.m1);
    wk.ctx.mtx = g_pppScreenMatrix;
    wk.ctx.tbl = g_pppScreenMatrix;
    wk.sx = ev->width * mng->pose.scale[0];
    wk.sy = ev->height * mng->pose.scale[1];
    dbuf = Sg_GetDBuffDC(&dbIdx);
    wk.ctx.offset[0] = wk.ctx.offset[2] = wk.ctx.offset[3] = 0.0f;
    wk.ctx.offset[1] = -w->offset.value;
    hazeSelectFrame(&wk.ctx, dbuf, dbIdx + ev->bufferOffset);
    sceVu0ApplyMatrix(wk.ctx.offset, w2, wk.ctx.offset);
    hazeSetFlags(&wk.ctx, ev->flags);
    t = ev->startScale;
    step = ev->spacing;
    dt = (t - ev->endScale) / seg;
    dstep = step * (dt / t);
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->index;
    idx0 = idx;
    pts = w->points;
    sceVu0CopyVector(&wk.cur, &pts[idx]);
    idx++;
    sceVu0CopyVector(&wk.prev, &wk.cur);
    rest = step;
    if (idx0 == TAIL_HAZE_POINTS - 1) {
        idx = 0;
    }
    sceVu0CopyVector(&wk.next, &pts[idx]);
    sceVu0SubVector(&wk.diff, &wk.next, &wk.prev);
    acc = KeVu0VecLen(&wk.diff);
    seg = acc;
    div = anm->frames[0].duration;
    time = w->time;
    frames = anm->packetCount;
    /* roll matrix: the z/w part is constant, the 2x2 rotation is filled in per copy.
     * DEBT(FAKE): the two 1.0 stores go through a block-scope pointer, as in the original (register-relative stores,
     * and the address temporary is created here, after those of the vectors above). */
    {
        Vec4 *rot = wk.rot;

        wk.rot[0].z = 0.0f;
        wk.rot[0].w = 0.0f;
        wk.rot[1].z = 0.0f;
        wk.rot[1].w = 0.0f;
        wk.rot[2].x = 0.0f;
        wk.rot[2].y = 0.0f;
        rot[2].z = 1.0f;
        wk.rot[2].w = 0.0f;
        wk.rot[3].x = 0.0f;
        wk.rot[3].y = 0.0f;
        wk.rot[3].z = 0.0f;
        rot[3].w = 1.0f;
    }
    seed = w->seed;
    if (ev->drawFirst == 0) {
        goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    for (;;) {
        seed = (seed * 0x80D + 7) & 0xFFFF;
        r = (float)seed / 65535.0f;
        shape = shapePacketAt(anm, anm->frames[((time + seed) / div) % frames].offset);
        VU0_KE_FTOI0_SB4(&wk.draw.color.channel[0], &wk.col);
        r = 1.0f - r * ev->scaleVariation;
        VU0_KE_SCALE_XYZ(&wk.m1[0], &wk.m0[0], t * mng->pose.scale[0] * r);
        VU0_KE_SCALE_XYZ(&wk.m1[1], &wk.m0[1], t * mng->pose.scale[1] * r);
        VU0_KE_APPLY_MATRIX(&wk.m1[3], g_pppWorldViewMatrix, &wk.cur);
        *(u_long128 *)wk.ctx.pos = *(u_long128 *)&wk.m1[3];
        if (ev->randomRoll != 0) {
            sn = eff_sin_t[seed >> 4];
            cs = eff_sin_t[((seed + 0x4000) >> 4) & 0xFFF];
            wk.rot[0].y = sn;
            wk.rot[1].x = -sn;
            wk.rot[0].x = cs;
            wk.rot[1].y = cs;
            VU0_MUL_MATRIX(wk.m1, wk.m1, wk.rot);
        }
        VU0_MUL_MATRIX(wk.m1, g_pppScreenMatrix, wk.m1);
        wk.draw.packet = g_pppPacketPtr;
        p = op_shape_draw(shape, &wk.draw);
        wk.ctx.out = p + 0x10;
        wk.ctx.color[3] = wk.col.w;
        g_pppPacketPtr = p;
        wk.ctx.width = wk.sx * t * r;
        wk.ctx.height = wk.sy * t * r;
        KeHaze_InitDrawRegs(&wk.ctx);
        if (KeHaze_MkGifPk(&wk.ctx) != 0) {
            op_packet_add_ot_model(g_pppPacketPtr, (u32)(wk.ctx.out - (u8 *)g_pppPacketPtr) >> 4, wk.ctx.depth / 0x3000, 0);
            g_pppPacketPtr = wk.ctx.out;
        }
    skip:
        if (n == 0) {
            goto done; /* DEBT(FAKE): a break here makes the compiler rotate the loop */ /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        VU0_KE_SUB_XYZW(&wk.col, &wk.col, &wk.dcol);
        step -= dstep;
        t -= dt;
        if (step <= 0.0f) {
            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        for (;;) {
            if (step <= acc) {
                VU0_KE_SCALE_XYZW(&wk.cur, &wk.diff, rest / seg);
                VU0_KE_ADD_XYZW(&wk.cur, &wk.prev, &wk.cur);
                rest += step;
                acc -= step;
                break;
            }
            /* DEBT(ORDER): the old index in a variable of its own gives the original's move/xori/addiu order */
            old = idx;
            idx++;
            if (old == TAIL_HAZE_POINTS - 1) {
                idx = 0;
            }
            if (idx == idx0) {
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            VU0_KE_COPY_XYZW(&wk.prev, &wk.next);
            VU0_KE_COPY_XYZW(&wk.next, (Vec4 *)((idx << 4) + (uptr)pts)); /* DEBT(CAST): index-first sum */
            VU0_KE_SUB_XYZW(&wk.diff, &wk.next, &wk.prev);
            rest -= seg;
            seg = VU0_KE_LENGTH_XYZ(&wk.diff);
            acc += seg;
        }
        n--;
    }
done:
    w->time += ev->rate;
}

void pppKeShpTailPhtCon(ScriptWork *base, T6_PrEnt *ctx)
{
    TailStorage *w = SLOT_WORK(TailStorage, base, ctx, 0);

    w->haze.index = 0;
    w->haze.unk1F0 = 0;
    w->haze.time = 0;
    w->haze.seed = func_002EFD78();
    tailClearColors(w);
    w->haze.offset.value = w->haze.offset.velocity = w->haze.offset.acceleration = 0.0f;
}

void pppKeShpTailPhtCon2(ScriptWork *base, T6_PrEnt *ctx)
{
    TailStorage *w = SLOT_WORK(TailStorage, base, ctx, 0);

    w->haze.index = 0;
    w->haze.unk1F0 = 0;
    w->haze.time = 0;
    tailClearColors(w);
    w->haze.offset.value = w->haze.offset.velocity = w->haze.offset.acceleration = 0.0f;
}

void func_0028B100(void) {
}

void func_0028B108(void) {
}

void func_0028B110(char *base, T6_PrEnt *ctx) {
    Wkb0b1h2h4b6 *w = SLOT_WORK(Wkb0b1h2h4b6, base, ctx, 0);

    w->h2 = 0;
    w->h4 = 0;
    w->b1 = 0;
    w->b0 = 0x1F;
    w->b6 = 0;
}

void KeHaze_Step(void) {
}

typedef union HazeOffsetWork {
    ParticleFadeWork motion;
    struct {
        u64 valueAndVelocity;
        u32 acceleration;
    } reset;
} HazeOffsetWork;

typedef struct HazeKey {
    s32 frame;
    ParticleFadeWork offset;
    float width, height;
    u8 bufferOffset, flags;
} HazeKey;

void KeHaze_Draw(ScriptWork *base, HazeKey *arg, T6_PrEnt *ctx)
{
    KeHazeArg sp;
    s32 dbIdx;
    T6_ColMgr *mng = ppvMng;
    ParticleModelMatrix *w2 = SLOT_WORK(ParticleModelMatrix, base, ctx, 2);
    ParticleFadeWork *offset = &SLOT_WORK(HazeOffsetWork, base, ctx, 0)->motion;
    ParticleColor16 *color;
    SgDBuffDc *dbuf;

    if (g_pppUpdatePaused == 0) {
        offset->velocity += offset->acceleration;
        offset->value += offset->velocity;
        if (base->frameTime == arg->frame) {
            offset->value += arg->offset.value;
            offset->velocity += arg->offset.velocity;
            offset->acceleration += arg->offset.acceleration;
        }
    }
    color = SLOT_WORK(ParticleColor16, base, ctx, 1);
    {
        T6_ColMgr *m = ppvMng;
        sp.color[0] = (float)((s16)color->channel[0] * m->scale[0]) * (1.0f / 524288.0f);
        sp.color[1] = (float)((s16)color->channel[1] * m->scale[1]) * (1.0f / 524288.0f);
        sp.color[2] = (float)((s16)color->channel[2] * m->scale[2]) * (1.0f / 524288.0f);
        sp.color[3] = (float)((s16)color->channel[3] * m->scale[3]) * (1.0f / 524288.0f);
    }
    if (arg->flags & 2) {
        Vec4 *w3 = SLOT_WORK(Vec4, base, ctx, 3);
        sp.pos[2] = 512.0f;
        sp.pos[0] = w3->x;
        sp.pos[1] = w3->y;
        sp.pos[3] = 1.0f;
        sp.mtx = g_pppScreenMatrix;
    } else {
        *(u_long128 *)sp.pos = *(u_long128 *)&w2->x;
        sp.mtx = g_pppScreenMatrix;
    }
    sp.tbl = g_pppScreenMatrix;
    sp.out = (u8 *)g_pppPacketPtr + 0x10;
    sp.width = arg->width * mng->pose.scale[0];
    sp.height = arg->height * mng->pose.scale[1];
    dbuf = Sg_GetDBuffDC(&dbIdx);
    sp.offset[0] = sp.offset[2] = sp.offset[3] = 0.0f;
    sp.offset[1] = -offset->value;
    hazeSelectFrame(&sp, dbuf, dbIdx + arg->bufferOffset);
    sceVu0ApplyMatrix(sp.offset, w2, sp.offset);
    hazeSetFlags(&sp, arg->flags);
    KeHaze_InitDrawRegs(&sp);
    if (KeHaze_MkGifPk(&sp) != 0) {
        if (arg->flags & 2) {
            op_packet_add_wot((OpChain10 *)g_pppPacketPtr, (u32)(sp.out - (u8 *)g_pppPacketPtr) >> 4, 4, 0);
        } else {
            op_packet_add_ot_model(g_pppPacketPtr, (u32)(sp.out - (u8 *)g_pppPacketPtr) >> 4, sp.depth / 0x3000, 0);
        }
        g_pppPacketPtr = sp.out;
    }
}

void KeHaze_Con(ScriptWork *base, T6_PrEnt *ctx) {
    HazeOffsetWork *w = SLOT_WORK(HazeOffsetWork, base, ctx, 0);

    w->reset.valueAndVelocity = 0;
    w->reset.acceleration = 0;
}
