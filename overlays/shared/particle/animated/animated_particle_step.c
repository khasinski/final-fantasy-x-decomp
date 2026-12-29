#include "animated_particle.h"
#include "shared/battle/resident_api.h"


int particle_anim_step(AnimatedParticle *p)
{
    if (!(p->flags & 1)) {
        if (--p->remaining <= 0) {
            return 0;
        }
    }
    if (p->flags & 2) {
        p->anim.alpha = (float)p->remaining / (float)p->life;
    }
    if (p->flags & 4) {
        float t = 1.0f - (float)p->remaining / (float)p->life;
        p->anim.alpha = ((float)p->color0[3] + (float)(p->color1[3] - p->color0[3]) * t) / 127.0f;
        p->anim.r = (int)((float)p->color0[0] + (float)(p->color1[0] - p->color0[0]) * t);
        p->anim.g = (int)((float)p->color0[1] + (float)(p->color1[1] - p->color0[1]) * t);
        p->anim.b = (int)((float)p->color0[2] + (float)(p->color1[2] - p->color0[2]) * t);
        if (p->anim.alpha < 0.0f) {
            p->anim.alpha = 0.0f;
        }
        if (p->anim.alpha > 1.0f) {
            p->anim.alpha = 1.0f;
        }
    }
    if (p->flags & 8) {
        p->anim.scale = p->scale0 + (p->scale1 - p->scale0) * (1.0f - (float)p->remaining / (float)p->life);
    }
    sceVu0AddVector(p->pos, p->pos, p->velocity);
    return 1;
}
