#include "shared/particle/animated/animated_particle.h"

void *particle_anim_draw_zbias(ParticleAnimation *, ShapeDrawParams *, void *, float);
void anim_particle_spawn(AnimatedParticle *, ShapeAnimation *);
void anim_particle_reset(AnimatedParticle *);
int particle_anim_step(AnimatedParticle *);

void anim_particle_set_alpha(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

#include "animated_particle_pool_init.inc.c"

void anim_particle_pool_update(AnimatedParticlePool *p)
{
    int i;
    AnimatedParticle *q;
    q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            if (particle_anim_step(q) == 0) {
                anim_particle_reset(q);
            } else {
                ApplyParticleForces(p, q);
            }
        }
    }
}

#include "animated_particle_pool_alloc.inc.c"

#include "animated_particle_pool_draw.inc.c"
