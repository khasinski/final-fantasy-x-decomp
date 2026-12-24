#include "animated_particle.h"

#include "ovl_resident.h"
extern float D_518;
extern float D_520;
extern float D_528;
extern float D_530;
extern char D_STR[];
extern int func_DBG(char *, ...);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);

void yu_yevon_tail_genko_spawn_white(void *a0, void *a1, float *a2)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(a0, a1);
    if (p == 0) {
        func_DBG(D_STR);
        return;
    }
    p->flags = 2;
    p->life = p->remaining = (int)D_528;
    p->pos[0] = a2[0] + D_518 * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->pos[1] = a2[1] + D_518 * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->pos[2] = a2[2] + D_518 * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[0] = D_530 * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[1] = D_530 * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[2] = D_530 * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->anim.rotation = TkDegtoRad(((float)(rand() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = D_520 * 0.899999976f + (D_520 * 0.100000001f) * ((float)(rand() & 0x7FFF) / 32767.0f);
}
