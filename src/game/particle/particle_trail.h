#ifndef PARTICLE_TRAIL_H
#define PARTICLE_TRAIL_H

#include "common.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_light.h"

/* The two matrices hold the source basis and the projected copy.
 * The point vectors also serve as scratch space during color setup. */
/* DEBT(FAKE): these four renderers require one stack object so each
 * vector and draw parameter is addressed directly from the frame. */
typedef struct ParticleTrailDrawWork {
    Vec4 basis[4], projected[4];
    Vec4 current, previous, delta, next;
    Vec4 color, colorStep;
    ShapeDrawWork shape;
} ParticleTrailDrawWork;

static inline void particleTrailReset(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleTrail *w = SLOT_WORK(ParticleTrail, base, ctx, 0);

    w->count = 31;
    w->frame = 0;
    w->cur = 0;
    w->time = 0;
}

static inline void particleTrailRecord(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleTrail *w;
    Vec4 *p;
    int n;
    Vec4 v;

    if (g_pppUpdatePaused == 0) {
        w = SLOT_WORK(ParticleTrail, base, ctx, 0);
        if (base->frameTime == 0) {
            p = w->points;
            sceVu0CopyVector(&v, &base->position.vector);
            v.w = 1.0f;
            for (n = w->count; n > 0; n--) {
                sceVu0CopyVector(p, &v);
                p++;
            }
        }
        if (w->cur == 0) {
            w->cur = w->count;
        }
        w->cur--;
        KeVu0CopyVecXYZ(&w->points[w->cur], &base->position.vector);
    }
}

static inline void particleScaleRow(Vec4 *dst, Vec4 *src, float f)
{
    VU0_KE_SCALE_XYZ(dst, src, f);
}

static inline Vec4 *particleTrailPoint(Vec4 *points, int index)
{
    /* DEBT(CAST): EE adds the scaled index before the ring base. */
    return (Vec4 *)(index * sizeof(Vec4) + (uptr)points);
}

static inline void particleTrailAdvanceFrame(ParticleTrail *w, const u16 *rate,
                                             const ShapeFrame *ent, const ShapeAnimation *anm)
{
    u16 old;

    if (g_pppUpdatePaused == 0) {
        w->time += *rate;
        if (w->time >= ent->duration) {
            w->time -= ent->duration;
            old = w->frame;
            w->frame = old + 1;
            if (w->frame >= anm->packetCount) {
                if (ent->flags & 0x80) {
                    w->frame = 0;
                    w->time = 0;
                } else {
                    w->frame = old;
                    w->time = 0;
                }
            }
        }
    }
}

#endif
