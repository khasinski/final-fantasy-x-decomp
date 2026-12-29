#include "shared/particle/model_particle_scene.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

extern ParticleScene9351 *g_scene_work;
extern void hellfire_get_mouth_fireball_pos(float *);

void hellfire_fireball_launch_update(ParticleModel *model)
{
    ParticleScene9351 *effect = g_scene_work;
    ParticleModelMotion *motion = &effect->motion;
    float scale;
    float *velocity;

    if (motion->remaining > 0) {
        float t = (float)motion->remaining / 43.0f;
        scale = (1.0f - t) * 0.05f + t * 0.0f;
        if (--motion->remaining == 0) {
            BlurTrack *blur;

            sceVu0ScaleVector(motion->acceleration, motion->acceleration, 10.0f);
            blur = &effect->beamBlur;
            blur->onFinish = 0;
            blur->start = 60;
            blur->end = 0;
            blur->delay = 0;
            effect_screen_blur_start(blur, 20);
        }
        hellfire_get_mouth_fireball_pos(model->position);
    } else {
        scale = 0.05f;
    }
    velocity = motion->velocity;
    model->modelScale[0] = model->modelScale[1] = model->modelScale[2] = model->modelScale[3] = scale;
    VU0_ADD_XYZ(velocity, velocity, motion->acceleration);
    VU0_ADD_XYZ(model->position, model->position, velocity);
}
