#include "common.h"

#include "shared/math/random_unit.h"
#include "shared/battle/resident_api.h"
#include "particle_resources.h"

void ss_liki_spawn_bubble_particle(AnimatedParticlePool *pool, ShapeAnimation *animation, float *pos, float *dir)
{
    float v[4];
    AnimatedParticle *p = anim_particle_pool_alloc(pool, animation);
    if (p == 0) {
        effect_debug_log(g_msg_per_overflow);
        return;
    }
    sceVu0ScaleVectorXYZ(v, dir, RANDOM_SIGNED() + 1.902639031f);
    p->remaining = 16;
    p->pos[0] = pos[0] + RANDOM_SIGNED() * 1.5;
    p->pos[1] = pos[1] + RANDOM_SIGNED() * 1.5;
    p->pos[2] = pos[2] + RANDOM_SIGNED() * 1.5;
    p->velocity[0] = v[0];
    p->velocity[1] = v[1];
    p->velocity[2] = v[2];
    p->anim.scale = RANDOM_UNIT() * 0.00625f + 0.001;
    p->anim.r = 0x80;
    p->anim.g = 0x80;
    p->anim.b = 0x80;
    p->anim.alpha = 1.0f;
}
