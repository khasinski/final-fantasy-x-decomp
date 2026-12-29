/* tu_312 0x28fdd8-0x291120: low; unk_28FDD8 (config/tu_map.tsv) */
/* Two shape trails for particle objects. The object position is recorded every frame in a ring of points, and copies
 * of an animated 2D shape are drawn along that path, fading from a start to an end color and size; the distance
 * between them changes with the size. Tail2X takes both colors from the key. Tail3X changes the colors over time with
 * speed and acceleration and gives each copy a random animation frame, random size and, if set, a random roll. */
#include "common.h"
#include "vu0.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_light.h"
#include "ffx/particle_work_ext.h"
#include "ffx/particle_entry.h"
#include "particle_trail.h"
#include "particle_tail.h"

void pppKeShpTail2X(ScriptWork *base, PropertyEvent *ev, T6_PrEnt *ctx)
{
    particleTrailRecord(base, ctx);
}

/* Draws the shape n times along the ring of recorded positions (see KeShpTrail_Draw and KeShpTrailGrad_Draw in
 * keShapeTrail.c), with 8-bit colours faded by the alpha of slot 1, an optional first copy and draw flags. */
void pppKeShpTail2XDraw(ScriptWork *base, ParticleGradientKey *ev, T6_PrEnt *ctx)
{
    enum { extended = 1 };
#define TRAIL_GRADIENT 1
#include "particle_trail_draw.inc"
#undef TRAIL_GRADIENT
}


void pppKeShpTail2XCon(ScriptWork *base, T6_PrEnt *ctx)
{
    particleTrailReset(base, ctx);
}

void pppKeShpTail3X(ScriptWork *base, TailKey *ev, T6_PrEnt *ctx)
{
    TailWork *w;

    if (g_pppUpdatePaused != 0) {
        return;
    }
    w = SLOT_WORK(TailWork, base, ctx, 0);
    tailRecordPoint(base, w);
    tailStepColors(&w->colors, TAIL_ACCELERATION_FIRST);
    if (base->frameTime == ev->frame) {
        tailApplyDelta(w, ev);
    }
}

void pppKeShpTail3XDraw(ScriptWork *base, TailMatrixKey *ev, T6_PrEnt *ctx)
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
    int last;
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
        VU0_TAIL_SETUP(buf, base->matrix, mng->pose.scale);
    }

    if (ev->tail.animation == 0xFFFF) {
        return;
    }
    w = SLOT_WORK(TailWork, base, ctx, 0);
    buf = op_spr_alloc(sizeof(*buf));
    step = SLOT_WORK(s16, base, ctx, 1)[3] * (1.0f / 16384.0f);
    wk.color.x = (((s16)w->colors.start[0] * ppvMng->scale[0]) >> 19);
    wk.color.y = (((s16)w->colors.start[1] * ppvMng->scale[1]) >> 19);
    wk.color.z = (((s16)w->colors.start[2] * ppvMng->scale[2]) >> 19);
    wk.color.w = (((s16)w->colors.start[3] * ppvMng->scale[3]) >> 19) * step;
    wk.current.x = (((s16)w->colors.end[0] * ppvMng->scale[0]) >> 19);
    wk.current.y = (((s16)w->colors.end[1] * ppvMng->scale[1]) >> 19);
    wk.current.z = (((s16)w->colors.end[2] * ppvMng->scale[2]) >> 19);
    wk.current.w = (((s16)w->colors.end[3] * ppvMng->scale[3]) >> 19) * step;
    n = ev->tail.count - 1;
    seg = n;
    sceVu0SubVector(&wk.previous, &wk.color, &wk.current);
    sceVu0DivVector(&wk.colorStep, &wk.previous, seg);
    ref = &g_PppCurrentHeapMgr->tbl[ev->tail.animation];
    wk.shape.draw.matrix = buf->out;
    wk.shape.draw.flags = 0x80;
    wk.shape.draw.params.depthBias = 0;
    wk.shape.draw.params.otIndex = 0;
    wk.shape.draw.params.p1 = 0;
    wk.shape.draw.params.p0 = 0;
    wk.shape.draw.field18 = 0;
    if (ev->enable800 != 0) {
        wk.shape.draw.flags = 0x880;
    }
    if (ev->enable400 != 0) {
        wk.shape.draw.flags |= 0x400;
    }
    if (ev->useSlot3 != 0) {
        wk.shape.draw.secondMatrix = SLOT_WORK(void, base, ctx, 3);
    } else {
        wk.shape.draw.secondMatrix = 0;
    }
    anm = DISC_PTR(ShapeAnimation, *ref);
    sceVu0CopyMatrix(wk.basis, base->matrix);
    sceVu0UnitMatrix(wk.projected);
    t = ev->tail.startScale;
    step = ev->tail.spacing;
    dt = (t - ev->tail.endScale) / seg;
    dstep = step * (dt / t);
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->index;
    idx0 = idx;
    pts = w->points;
    last = TAIL_POINTS - 1;
    sceVu0CopyVector(&wk.current, &pts[idx]);
    idx++;
    sceVu0CopyVector(&wk.previous, &wk.current);
    rest = step;
    if (idx0 == last) {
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
    if (ev->tail.drawFirst == 0) {
        goto skip; /* DEBT(GOTO): enters the loop behind the first draw (best form without it 175 off) */
    }
    while (1) {
        seed = (seed * 0x80D + 7) & 0xFFFF;
        r = (float)seed / 65535.0f;
        shape = shapePacketAt(anm, anm->frames[((time + seed) / div) % frames].offset);
        keVecToBytes(SHAPE_RGBA(wk.shape.draw), &wk.color);
        r = 1.0f - r * ev->tail.scaleVariation;
        wk.tmp.x = t * r;
        VU0_TAIL_AXES_POS(&wk.tmp);
        if (ev->tail.randomRoll != 0) {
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
            break;
        }
        keVecSub(&wk.color, &wk.color, &wk.colorStep);
        step -= dstep;
        t -= dt;
        if (step <= 0.0f) {
            break;
        }
        for (;;) {
            if (step <= acc) {
                wk.tmp.x = rest / seg;
                VU0_TAIL_LERP(&wk.tmp);
                rest += step;
                acc -= step;
                break;
            }
            if (idx++ == last) {
                idx = 0;
            }
            if (idx == idx0) {
                goto done; /* DEBT(GOTO): leaves both loops when the ring wraps (best form without it 40 off) */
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
        w->time += ev->tail.rate;
    }
}


void pppKeShpTail3XCon(ScriptWork *base, T6_PrEnt *ctx)
{
    TailStorage *w = SLOT_WORK(TailStorage, base, ctx, 0);

    tailReset(w, 1);
}

void pppKeShpTail3XCon2(ScriptWork *base, T6_PrEnt *ctx) {
    TailStorage *w = SLOT_WORK(TailStorage, base, ctx, 0);

    tailReset(w, 0);
}
