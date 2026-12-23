#ifndef PARTICLE_TRAIL_H
#define PARTICLE_TRAIL_H

#include "common.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_light.h"
#include "ke_vector.h"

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
