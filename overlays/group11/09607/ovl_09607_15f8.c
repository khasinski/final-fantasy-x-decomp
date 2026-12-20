#include "model_particle_scene.h"
#include "vu0.h"

extern s32 D_01B0BC8C;
extern ParticleScene9607 *D_01B0BC98;

extern void func_01B049D0(s32, void *, s32);
extern s32 func_01B05100(void *);
extern float func_01B04E20(s32);
extern void func_01B08020(void *, void *, void *);
extern void func_01B05C40(s32, void *);
extern void func_01B061C0(s32, void *, void *);
extern void func_01B08128(void *, void *, void *);
extern void func_01B01718(void);
extern void func_01B01968(void);

void func_01B015F8(void) {
    float sp0[4];
    float sp10[4];
    float sp20[4];
    ParticleScene9607 *scene = D_01B0BC98;
    float *start = scene->start;
    float *ground;

    func_01B049D0(-1, sp0, 0);
    MMI_COPY_VEC_A3(start, sp0);
    ground = scene->ground;
    scene->ground[1] = func_01B04E20(func_01B05100(ground));
    func_01B08020(sp10, sp0, ground);
    sp10[0] = 0.0f;
    __asm__ volatile("lq $7, 0(%1)" : : "r"(scene->facing), "r"(sp10) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(scene->facing) : "memory");
    __asm__ volatile("lq $7, 0(%1)" : : "r"(scene->source), "r"(sp0) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(scene->source) : "memory");
    func_01B05C40(-1, scene->transform);
    func_01B061C0(-1, scene->transform, sp10);

    scene->heading = sp10[1];
    sp20[0] = 0.0f;
    sp20[1] = 0.0f;
    sp20[2] = -60.0f;
    sp20[3] = 1.0f;
    MMI_COPY_VEC_A3(scene->offsetPoint, start);
    func_01B08128(sp10, scene->offsetPoint, sp20);

    scene->updateTask = 0;
    scene->finished = 0;
    D_01B0BC8C = 1;
    func_01B01718();
    func_01B01968();
}
