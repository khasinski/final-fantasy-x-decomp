#include "animated_particle.h"

void *particle_anim_draw_zbias(ParticleAnimation *, ShapeDrawParams *, void *, float);
void anim_particle_spawn(AnimatedParticle *, ShapeAnimation *);
void anim_particle_reset(AnimatedParticle *);
int func_01B04030(AnimatedParticle *);

void func_01B04230(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

#define SHARED_FN func_01B04238
#define SHARED_S1 anim_particle_reset
#include "shared/func_01B023E0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

void func_01B042B8(AnimatedParticlePool *p)
{
    int i;
    AnimatedParticle *q;
    q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            if (func_01B04030(q) == 0) {
                anim_particle_reset(q);
            } else {
                ApplyParticleForces(p, q);
            }
        }
    }
}

#define SHARED_FN func_01B04400
#define SHARED_S1 anim_particle_spawn
#include "shared/func_01B02590_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B04460
#define SHARED_S1 particle_anim_draw_zbias
#include "shared/func_01B025F0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1
