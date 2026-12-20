#include "model_particle_scene.h"
#include "ovl_resident.h"

extern ParticleScene9351 *D_01B0E828;
extern void func_01B0C650(BlurTrack *, int);
extern void func_01B03778(float *);

static __inline__ void vu0AddXyzInPlace(float *dst, const float *src)
{
    __asm__ volatile("lqc2     $vf1, 0(%1)\n\t"
                     "lqc2     $vf2, 0(%2)\n\t"
                     "vadd.xyz $vf1, $vf1, $vf2\n\t"
                     "sqc2     $vf1, 0(%0)"
                     :
                     : "r"(dst), "r"(dst), "r"(src)
                     : "memory");
}

void func_01B03800(ParticleModel *model)
{
    ParticleScene9351 *effect = D_01B0E828;
    ParticleModelMotion *motion = &effect->motion;
    float scale;
    float *velocity;

    if (motion->remaining > 0) {
        float t = (float)motion->remaining / 43.0f;
        scale = (1.0f - t) * 0.05f + t * 0.0f;
        if (--motion->remaining == 0) {
            BlurTrack *blur;

            func_002DD068(motion->acceleration, motion->acceleration, 10.0f);
            blur = &effect->beamBlur;
            blur->onFinish = 0;
            blur->start = 60;
            blur->end = 0;
            blur->delay = 0;
            func_01B0C650(blur, 20);
        }
        func_01B03778(model->position);
    } else {
        scale = 0.05f;
    }
    velocity = motion->velocity;
    model->modelScale[0] = model->modelScale[1] = model->modelScale[2] = model->modelScale[3] = scale;
    vu0AddXyzInPlace(velocity, motion->acceleration);
    vu0AddXyzInPlace(model->position, velocity);
}
