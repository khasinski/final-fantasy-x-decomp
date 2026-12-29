#include "shared/particle/animated/animated_particle.h"

void *particle_anim_draw_zbias(ParticleAnimation *, ShapeDrawParams *, void *, float);
void anim_particle_spawn(AnimatedParticle *, ShapeAnimation *);
void anim_particle_reset(AnimatedParticle *);
int particle_anim_step(AnimatedParticle *);

void anim_particle_set_alpha(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

#define SHARED_FN anim_particle_pool_init
#define SHARED_S1 anim_particle_reset
#include "shared/animated_particle_pool_init.inc.c"
#undef SHARED_FN
#undef SHARED_S1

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

#define SHARED_FN anim_particle_pool_alloc
#define SHARED_S1 anim_particle_spawn
#include "shared/animated_particle_pool_alloc.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN anim_particle_pool_draw
#define SHARED_S1 particle_anim_draw_zbias
#include "shared/animated_particle_pool_draw.inc.c"
#undef SHARED_FN
#undef SHARED_S1
