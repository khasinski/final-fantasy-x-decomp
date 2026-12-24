#include "model_particle_scene.h"
#include "ovl_resident.h"
#include "vu0.h"

extern u8 g_particle_mgr[];
extern ParticleModel g_front_flame_model;
extern ParticleScene9351 *g_scene_work;

extern void particle_mgr_start(void *, void *, int, float, int, int, int);
extern void effect_camera_free(void);
extern void effect_screen_fade_gray_start(ParticleTransition *, int, int, float, float);

void hellfire_camera_free(void)
{
    effect_camera_free();
}

void hellfire_darken_focus_start(void)
{
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(&g_scene_work->transitions[0], 30, 0, 1.0f, 0.5f);
}

void hellfire_ifrit_leap_init(void)
{
    ParticleScene9351 *s = g_scene_work;

    s->velocity[0] = 0;
    s->velocity[1] = -6.0f;
    s->velocity[2] = 0;
    s->velocity[3] = 0;
    s->acceleration[0] = 0;
    s->acceleration[1] = 0.1f;
    s->acceleration[2] = 0;
    s->acceleration[3] = 0;
}

void hellfire_ifrit_leap_update(void)
{
    ParticleScene9351 *s = g_scene_work;

    s->velocity[1] += s->acceleration[1];
    s->transform[3][1] += s->velocity[1];
}

void hellfire_ifrit_dive_init(void)
{
    ParticleScene9351 *s = g_scene_work;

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

void hellfire_front_flame_start(void)
{
    ParticleScene9351 *s = g_scene_work;
    ParticleModel *o = &g_front_flame_model;

    particle_mgr_start(g_particle_mgr, o, 7, 0.12f, 0, 0, 0);
    MMI_COPY_VEC_A3(o->position, s->front);
    o->heading = s->heading;
    o->position[1] -= 1.0f;
}
