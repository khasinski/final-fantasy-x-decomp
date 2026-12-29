#include "shared/particle/model_particle_scene.h"
#include "shared/battle/resident_api.h"
#include "vu0.h"

extern u8 g_particle_mgr[];
extern ParticleScene9607 *g_scene_work;

extern s32 particle_mgr_start(void *, ParticleModel *, int, float, int, int, ParticleModelUpdate);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);

void hellfire_darken_focus_start(void)
{
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(g_scene_work->effect, 1.0f, 0.5f, 0x1E, 0);
}

void hellfire_ifrit_leap_init(void)
{
    ParticleScene9607 *w = g_scene_work;
    w->sourceVelocity[0] = 0.0f;
    w->sourceVelocity[1] = -6.0f;
    w->sourceVelocity[2] = 0.0f;
    w->sourceVelocity[3] = 0.0f;
    w->sourceAcceleration[0] = 0.0f;
    w->sourceAcceleration[1] = 0.1f;
    w->sourceAcceleration[2] = 0.0f;
    w->sourceAcceleration[3] = 0.0f;
}

void hellfire_ifrit_leap_update(void)
{
    ParticleScene9607 *w = g_scene_work;
    w->sourceVelocity[1] += w->sourceAcceleration[1];
    w->source[1] += w->sourceVelocity[1];
}

void hellfire_ifrit_dive_init(void)
{
    ParticleScene9607 *w = g_scene_work;
    w->source[1] = w->start[1] - 60.0f;
    w->sourceVelocity[1] = -2.0f;
    w->sourceAcceleration[1] = 0.06666660f;
    w->sourceVelocity[2] = 0.0f;
    w->sourceVelocity[3] = 0.0f;
    w->sourceAcceleration[0] = 0.0f;
    w->sourceAcceleration[2] = 0.0f;
    w->sourceAcceleration[3] = 0.0f;
    w->sourceVelocity[0] = 0.0f;
}

void hellfire_front_flame_start(void)
{
    ParticleScene9607 *w = g_scene_work;
    particle_mgr_start(g_particle_mgr, &w->startModel, 0, 0.12f, 0, 0, 0);
    MMI_COPY_VEC_A3(w->startModel.position, w->start);
    w->startModel.heading = w->heading;
    w->startModel.position[1] -= 1.0f;
}
