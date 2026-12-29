#include "shared/particle/animated/animated_particle.h"

#include "shared/battle/resident_api.h"
extern float g_tail_red_scale;
extern float g_tail_red_life_frames;
extern float g_tail_red_speed;
extern float g_tail_red_spread;
extern char g_msg_per_overflow[];

extern int effect_debug_log(char *, ...);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);

void yu_yevon_tail_genko_spawn_red(void *pool, void *animation, float *origin)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(pool, animation);
    if (p == 0) {
        effect_debug_log(g_msg_per_overflow);
        return;
    }
    p->flags = 2;
    p->life = p->remaining = (int)g_tail_red_life_frames;
    p->pos[0] = origin[0] + g_tail_red_spread * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->pos[1] = origin[1] + g_tail_red_spread * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->pos[2] = origin[2] + g_tail_red_spread * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[0] = g_tail_red_speed * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[1] = g_tail_red_speed * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[2] = g_tail_red_speed * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->anim.rotation = TkDegtoRad(((float)(rand() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = g_tail_red_scale * 0.899999976f + (g_tail_red_scale * 0.100000001f) * ((float)(rand() & 0x7FFF) / 32767.0f);
    p->anim.r = 0xFF;
    p->anim.g = 0x20;
    p->anim.b = 0x20;
}
