#include "model_particle_scene.h"
#include "ovl_resident.h"

extern u8 g_particle_mgr[];
extern ParticleModel g_fireball_charge_models[];
extern ParticleScene9351 *g_scene_work;
extern void hellfire_mouth_charge_update(ParticleModel *);
extern void hellfire_fireball_launch_update(ParticleModel *);

extern void particle_mgr_start(void *, ParticleModel *, s32, s32, s32, s32, float);
extern void effect_screen_blur_start(BlurTrack *, s32);

void hellfire_fireball_charge_start(void)
{
    ParticleScene9351 *scene = g_scene_work;
    ParticleModel *model = g_fireball_charge_models;
    ParticleModelMotion *motion;
    BlurTrack *blur;

    particle_mgr_start(g_particle_mgr, model, 8, 0, 0, 0, 0.04f);
    model->pitch = scene->facing[0];
    model->update = hellfire_mouth_charge_update;
    model->heading = scene->facing[1];

    model++;
    particle_mgr_start(g_particle_mgr, model, 9, 0xF, 0, 0, 0.0f);
    model->pitch = scene->facing[0];
    model->update = hellfire_fireball_launch_update;
    model->heading = scene->facing[1];

    motion = &scene->motion;
    scene->motion.acceleration[0] = 0.0f;
    motion->acceleration[1] = 0.0f;
    motion->acceleration[2] = -125.0f;
    motion->acceleration[3] = 0.0f;
    sceVu0ApplyMatrix(motion->acceleration, scene->transform, motion->acceleration);

    /* DEBT(ORDER): Preserve the countdown and velocity store sequence before starting the blur. */
    {
        volatile ParticleModelMotion *state = motion;
        state->remaining = 43;
        state->velocity[3] = 0.0f;
        state->velocity[0] = 0.0f;
        state->velocity[1] = 0.0f;
        state->velocity[2] = 0.0f;
    }
    blur = &scene->phaseBlur;
    ClearBlurCallback(blur);
    {
        s32 end = 60;
        blur->start = 40;
        blur->end = end;
    }
    blur->delay = 0;
    effect_screen_blur_start(blur, 0x2B);
}
