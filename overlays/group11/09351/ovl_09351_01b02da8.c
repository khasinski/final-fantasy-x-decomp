#include "model_particle_scene.h"

#define COPY_VEC(dst, src) __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory")

extern u8 D_01B0D6B8[];
extern ParticleModel D_01B0DE20[];
extern ParticleScene9351 *D_01B0E828;

extern void func_01B0C4E0(ColorTrack *, s32);
extern void func_01B0C650(BlurTrack *, s32);
extern void func_01B0C758(ParticleShake *, s32);
extern int func_01B08B18(void *, ParticleModel *, s32, s32, s32, s32, float);

void func_01B02DA8(void)
{
    ParticleScene9351 *scene = D_01B0E828;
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
    func_01B0C4E0(color, 0x18);

    blur = &scene->phaseBlur;
    blur->start = 100;
    blur->delay = 3;
    blur->onFinish = 0;
    blur->end = 0;
    func_01B0C650(blur, 100);

    func_01B0C758(shake, 0x30);
    shake->curve[0][0] = 4.0f;
    shake->curve[0][1] = 2.0f;
    shake->curve[0][2] = 0;
    shake->curve[1][0] = 4.0f;
    shake->curve[1][1] = 2.0f;
    shake->curve[1][2] = 0;
    shake->flags |= 3;

    model = &D_01B0DE20[0];
    func_01B08B18(D_01B0D6B8, model, 6, 0, 0, 0, 0.2f);
    COPY_VEC(model->position, ground);
    model->heading = scene->heading;
    model->position[1] -= 10.0f;

    model = &D_01B0DE20[6];
    func_01B08B18(D_01B0D6B8, model, 12, 1, 0, 0, 0.11f);
    COPY_VEC(model->position, ground);
    model->heading = scene->heading;
    model->position[1] -= 1.0f;
}
