#include "animated_particle.h"
#include "shared/battle/resident_api.h"


int particle_anim_step(AnimatedParticle *particle)
{
    if (!(particle->flags & 1)) {
        if (--particle->remaining <= 0) {
            return 0;
        }
    }
    if (particle->flags & 2) {
        particle->anim.alpha = (float)particle->remaining / (float)particle->life;
    }
    if (particle->flags & 4) {
        float t = 1.0f - (float)particle->remaining / (float)particle->life;
        particle->anim.alpha = ((float)particle->color0[3] + (float)(particle->color1[3] - particle->color0[3]) * t) / 127.0f;
        particle->anim.r = (int)((float)particle->color0[0] + (float)(particle->color1[0] - particle->color0[0]) * t);
        particle->anim.g = (int)((float)particle->color0[1] + (float)(particle->color1[1] - particle->color0[1]) * t);
        particle->anim.b = (int)((float)particle->color0[2] + (float)(particle->color1[2] - particle->color0[2]) * t);
        if (particle->anim.alpha < 0.0f) {
            particle->anim.alpha = 0.0f;
        }
        if (particle->anim.alpha > 1.0f) {
            particle->anim.alpha = 1.0f;
        }
    }
    if (particle->flags & 8) {
        particle->anim.scale = particle->scale0 + (particle->scale1 - particle->scale0) * (1.0f - (float)particle->remaining / (float)particle->life);
    }
    sceVu0AddVector(particle->pos, particle->pos, particle->velocity);
    return 1;
}
