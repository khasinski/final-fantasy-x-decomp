#include "model_particle_scene.h"
#include "ovl_resident.h"
#include "vu0.h"

extern u8 D_01B0D6B8[];
extern ParticleModel D_01B0DF50;
extern ParticleScene9351 *D_01B0E828;

extern void particle_mgr_start(void *, void *, int, int, int, int, float);
extern void effect_camera_free(void);
extern void effect_screen_fade_gray_start(ParticleTransition *, int, int, float, float);

void func_01B025E0(void)
{
    effect_camera_free();
}

void func_01B025E8(void)
{
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(&D_01B0E828->transitions[0], 30, 0, 1.0f, 0.5f);
}

void func_01B02638(void)
{
    ParticleScene9351 *s = D_01B0E828;

    s->velocity[0] = 0;
    s->velocity[1] = -6.0f;
    s->velocity[2] = 0;
    s->velocity[3] = 0;
    s->acceleration[0] = 0;
    s->acceleration[1] = 0.1f;
    s->acceleration[2] = 0;
    s->acceleration[3] = 0;
}

void func_01B02678(void)
{
    ParticleScene9351 *s = D_01B0E828;

    s->velocity[1] += s->acceleration[1];
    s->transform[3][1] += s->velocity[1];
}

void func_01B026A0(void)
{
    ParticleScene9351 *s = D_01B0E828;

    s->velocity[1] = -2.0f;
    s->acceleration[1] = 0.066666603f;
    s->transform[3][1] = s->front[1] - 60.0f;
    s->velocity[2] = 0;
    s->velocity[3] = 0;
    s->acceleration[0] = 0;
    s->acceleration[2] = 0;
    s->acceleration[3] = 0;
    s->velocity[0] = 0;
}

void func_01B026F8(void)
{
    ParticleScene9351 *s = D_01B0E828;
    ParticleModel *o = &D_01B0DF50;

    particle_mgr_start(D_01B0D6B8, o, 7, 0, 0, 0, 0.12f);
    MMI_COPY_VEC_A3(o->position, s->front);
    o->heading = s->heading;
    o->position[1] -= 1.0f;
}
