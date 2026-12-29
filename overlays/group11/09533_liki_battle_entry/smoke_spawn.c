#include "common.h"

#include "shared/math/random_unit.h"
#include "shared/battle/resident_api.h"
#include "particle_resources.h"

void ss_liki_spawn_smoke_particle(AnimatedParticlePool *pool, ShapeAnimation *animation, float *pos, float *dir)
{
    float v[4];
    float s;
    AnimatedParticle *p = anim_particle_pool_alloc(pool, animation);
    if (p == 0) {
        effect_debug_log(g_msg_per_overflow);
        return;
    }
    sceVu0ScaleVectorXYZ(v, dir, RANDOM_SIGNED() * 0.1f + 0.1f);
    p->remaining = 24;
    p->life = 24;
    p->flags = 12;
    p->pos[0] = pos[0] + RANDOM_SIGNED();
    p->pos[1] = pos[1] + RANDOM_SIGNED();
    p->pos[2] = pos[2] + RANDOM_SIGNED();
    p->velocity[0] = v[0];
    p->velocity[1] = v[1];
    p->velocity[2] = v[2];
    p->anim.rotation = TkDegtoRad(RANDOM_UNIT() * 360.0f);
    p->color0[0] = 0x81;
    p->color0[1] = 0x86;
    p->color0[2] = 0x8D;
    p->color0[3] = 0x08;
    p->color1[0] = 0x71;
    p->color1[1] = 0x84;
    p->color1[2] = 0xA7;
    p->color1[3] = 0;
    s = (RANDOM_UNIT() * 0.03125f + 0.0625f) * 1.4f;
    p->scale0 = s;
    p->scale1 = s * 2.0f;
}
