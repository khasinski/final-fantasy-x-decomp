#include "common.h"

#include "ovl_resident.h"
#include "scene.h"

void effect_target_make_scale_rot_mtx(int idx, void *dst, void *angles);

static inline void wrap_angle(float *angle, float step)
{
    float a = *angle + step;

    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *angle = a;
}

void bahamut_summon_approach_spin_step(void)
{
    float spin[4][4];
    DarkBahamutWork *scene = g_scene_work;
    FadeActor *trail;

    scene->target[0] -= scene->velocity[0];
    scene->target[2] -= scene->velocity[2];
    scene->position[0] = scene->target[0] + op_random(0.1f);
    scene->position[2] = scene->target[2] + op_random(0.1f);
    effect_target_make_scale_rot_mtx(-1, scene->model, scene->angles);
    wrap_angle(&scene->velocity[1], 0.062831856f);
    sceVu0UnitMatrix(spin);
    sceVu0RotMatrixY(spin, spin, scene->velocity[1]);
    sceVu0MulMatrix(scene->model, scene->model, spin);
    trail = &scene->actors[5];
    trail->position[0] -= scene->target[1];
    trail->position[2] -= scene->target[3];
    trail->channels[0] = trail->channels[1] = trail->channels[2] = trail->channels[2] - 0x11;
}
