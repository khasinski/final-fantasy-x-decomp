#include "shared/particle/animated/animated_particle.h"
#include "shared/battle/resident_api.h"

int particle_anim_step(AnimatedParticle *t0)
{
    u32 flags = t0->flags;

    if (!(flags & 1)) {
        t0->remaining--;
        if (t0->remaining <= 0) {
            return 0;
        }
    }
    if (flags & 2) {
        t0->anim.alpha = (float)t0->remaining / (float)t0->life;
    }
    if (flags & 4) {
        float t = 1.0f - (float)t0->remaining / (float)t0->life;
        t0->anim.r = (int)((float)t0->color0[0] + (float)(t0->color1[0] - t0->color0[0]) * t);
        t0->anim.g = (int)((float)t0->color0[1] + (float)(t0->color1[1] - t0->color0[1]) * t);
        t0->anim.b = (int)((float)t0->color0[2] + (float)(t0->color1[2] - t0->color0[2]) * t);
        t0->anim.alpha = ((float)t0->color0[3] + (float)(t0->color1[3] - t0->color0[3]) * t) / 127.0f;
        if (t0->anim.alpha < 0.0f) {
            t0->anim.alpha = 0.0f;
        }
        if (t0->anim.alpha > 1.0f) {
            t0->anim.alpha = 1.0f;
        }
    }
    if (flags & 8) {
        float ds = t0->scale1 - t0->scale0;
        t0->anim.scale = t0->scale0 + ds * (1.0f - (float)t0->remaining / (float)t0->life);
    }
    sceVu0AddVector(t0->pos, t0->pos, t0->velocity);
    return 1;
}
