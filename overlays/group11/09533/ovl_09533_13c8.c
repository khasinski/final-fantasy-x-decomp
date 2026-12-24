#include "common.h"

#include "ovl_resident.h"
#include "externs.h"

void ss_liki_spawn_bubble_particle(AnimatedParticlePool *pool, ShapeAnimation *animation, float *pos, float *dir)
{
    float v[4];
    AnimatedParticle *p = anim_particle_pool_alloc(pool, animation);
    if (p == 0) {
        effect_debug_log(g_msg_per_overflow);
        return;
    }
    sceVu0ScaleVectorXYZ(v, dir, (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) + 1.902639031f);
    p->remaining = 16;
    p->pos[0] = pos[0] + (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 1.5;
    p->pos[1] = pos[1] + (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 1.5;
    p->pos[2] = pos[2] + (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 1.5;
    p->velocity[0] = v[0];
    p->velocity[1] = v[1];
    p->velocity[2] = v[2];
    p->anim.scale = ((float)(rand() & 0x7FFF) / 32767.0f) * 0.00625f + 0.001;
    p->anim.r = 0x80;
    p->anim.g = 0x80;
    p->anim.b = 0x80;
    p->anim.alpha = 1.0f;
}
