#include "common.h"

#include "animated_particle.h"
#include "ovl_resident.h"

extern char g_msg_per_overflow[];

extern int effect_debug_log(char *, ...);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);

AnimatedParticle *geosgano_escape_spawn_tidus_bubble(void *pool, void *tex, float *pos)
{
    AnimatedParticle *p = anim_particle_pool_alloc(pool, tex);
    if (p == 0) {
        effect_debug_log(g_msg_per_overflow);
        return 0;
    }
    p->remaining = 32;
    p->pos[0] = pos[0] + (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 7.5;
    p->pos[1] = pos[1] + (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 7.5;
    p->pos[2] = pos[2] + (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 7.5;
    p->velocity[0] = -0.04906800017f;
    p->velocity[1] = 0.0f;
    p->velocity[2] = 0.9987949729f;
    p->velocity[3] = 0.0f;
    sceVu0ScaleVectorXYZ(p->velocity, p->velocity, 0.5f);
    p->anim.rotation = TkDegtoRad(((float)(rand() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = ((float)(rand() & 0x7FFF) / 32767.0f) * 0.005625 + 0.001;
    p->anim.r = 0x80;
    p->anim.g = 0x80;
    p->anim.b = 0x80;
    return p;
}

AnimatedParticle *geosgano_escape_spawn_tidus_burst_bubble(void *pool, void *tex, float *pos)
{
    AnimatedParticle *p = anim_particle_pool_alloc(pool, tex);
    if (p == 0) {
        effect_debug_log(g_msg_per_overflow);
        return 0;
    }
    p->remaining = 32;
    p->pos[0] = pos[0] + (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 4.549999833106995;
    p->pos[1] = pos[1] + (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 4.549999833106995;
    p->pos[2] = pos[2] + (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 4.549999833106995;
    p->velocity[0] = -0.04906800017f;
    p->velocity[1] = 0.0f;
    p->velocity[2] = 0.9987949729f;
    p->velocity[3] = 0.0f;
    sceVu0ScaleVectorXYZ(p->velocity, p->velocity, 0.5f);
    p->velocity[0] += (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 0.5f;
    p->velocity[1] += (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 0.5f;
    p->velocity[2] += (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 0.5f;
    p->anim.rotation = TkDegtoRad(((float)(rand() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = ((float)(rand() & 0x7FFF) / 32767.0f) * 0.005 + 0.001;
    p->anim.r = 0x80;
    p->anim.g = 0x80;
    p->anim.b = 0x80;
    return p;
}
