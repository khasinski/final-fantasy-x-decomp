#include "vu0.h"
#include "model_particle_scene.h"

#define COPY_VEC(dst, src) MMI_COPY_VEC_A3(dst, src)

extern u8 g_particle_mgr[];
extern ParticleModel g_ground_burst_models[];
extern ParticleScene9351 *g_scene_work;

extern void effect_color_flash_start(ColorTrack *, s32);
extern void effect_screen_blur_start(BlurTrack *, s32);
extern void effect_screen_shake_start(ParticleShake *, s32);
extern int particle_mgr_start(void *, ParticleModel *, s32, float, s32, s32, s32);

void hellfire_ground_burst_start(void)
{
    ParticleScene9351 *scene = g_scene_work;
    ColorTrack *color = &scene->colors[0];
    ParticleShake *shake = &scene->shakes[0];
    float *ground = scene->ground;
    BlurTrack *blur;
    ParticleModel *model;

    color->start[2] = 0xFF;
    color->start[1] = 0xFF;
    color->start[0] = 0xFF;
    color->start[3] = 0x80;
    color->end[0] = 0xFF;
    color->end[1] = 0xFF;
    color->end[2] = 0xFF;
    color->end[3] = 0;
    color->delay = 0;
    color->blend = 0x48;
    color->fix = 0;
    effect_color_flash_start(color, 0x18);

    blur = &scene->phaseBlur;
    blur->start = 100;
    blur->delay = 3;
    blur->onFinish = 0;
    blur->end = 0;
    effect_screen_blur_start(blur, 100);

    effect_screen_shake_start(shake, 0x30);
    shake->curve[0][0] = 4.0f;
    shake->curve[0][1] = 2.0f;
    shake->curve[0][2] = 0;
    shake->curve[1][0] = 4.0f;
    shake->curve[1][1] = 2.0f;
    shake->curve[1][2] = 0;
    shake->flags |= 3;

    model = &g_ground_burst_models[0];
    particle_mgr_start(g_particle_mgr, model, 6, 0.2f, 0, 0, 0);
    COPY_VEC(model->position, ground);
    model->heading = scene->heading;
    model->position[1] -= 10.0f;

    model = &g_ground_burst_models[6];
    particle_mgr_start(g_particle_mgr, model, 12, 0.11f, 1, 0, 0);
    COPY_VEC(model->position, ground);
    model->heading = scene->heading;
    model->position[1] -= 1.0f;
}
