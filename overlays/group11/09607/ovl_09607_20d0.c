#include "model_particle_scene.h"
#include "ovl_resident.h"
#include "vu0.h"

extern u8 D_01B0BB70[];
extern ParticleScene9607 *D_01B0BC98;

extern s32 particle_mgr_start(void *, ParticleModel *, int, int, int, ParticleModelUpdate, float);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);

void hellfire_darken_focus_start(void)
{
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(D_01B0BC98->effect, 0x1E, 0, 1.0f, 0.5f);
}

void hellfire_ifrit_leap_init(void)
{
    ParticleScene9607 *w = D_01B0BC98;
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
    ParticleScene9607 *w = D_01B0BC98;
    w->sourceVelocity[1] += w->sourceAcceleration[1];
    w->source[1] += w->sourceVelocity[1];
}

void hellfire_ifrit_dive_init(void)
{
    ParticleScene9607 *w = D_01B0BC98;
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
    ParticleScene9607 *w = D_01B0BC98;
    particle_mgr_start(D_01B0BB70, &w->startModel, 0, 0, 0, 0, 0.12f);
    MMI_COPY_VEC_A3(w->startModel.position, w->start);
    w->startModel.heading = w->heading;
    w->startModel.position[1] -= 1.0f;
}
