#include "common.h"
#include "shared/particle/animated/animated_particle.h"
#include "shared/math/random_unit.h"

#include "shared/battle/resident_api.h"

extern AnimatedParticle *anim_particle_pool_alloc(AnimatedParticlePool *pool, ShapeAnimation *anim);

void mega_death_wisp_spawn(AnimatedParticlePool *pool, ShapeAnimation *anim, float *origin)
{
    AnimatedParticle *p = anim_particle_pool_alloc(pool, anim);
    float f;

    if (p == 0) {
        return;
    }
    p->remaining = 0x10;
    p->pos[0] = origin[0];
    p->pos[1] = origin[1];
    p->pos[2] = origin[2];

    p->velocity[0] = RANDOM_SIGNED() * 0.75f;
    p->velocity[1] = RANDOM_SIGNED() * 0.75f;
    p->velocity[2] = RANDOM_SIGNED() * 0.75f;

    f = TkDegtoRad(RANDOM_UNIT() * 360.0f);
    p->anim.rotation = f;
    p->anim.scale = 0.1875f;
    p->anim.r = 24;
    p->anim.g = 7;
    p->anim.b = 6;
    p->anim.alpha = 1.0f;
}
