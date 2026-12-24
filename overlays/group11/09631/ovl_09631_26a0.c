#include "model_trail.h"

#include "ovl_resident.h"
extern CompactFadeScene *g_scene_work;

void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);

void bahamut_summon_approach_spin_step(void)
{
    float m[4][4];
    CompactFadeScene *scene = g_scene_work;
    float (*model)[4] = scene->model;
    FadeActor *actor;
    float *p;
    float ang;
    int h;

    scene->target[0] -= scene->velocity[0];
    scene->target[2] -= scene->velocity[2];
    scene->position[0] = scene->target[0] + op_random(0.1f);
    scene->position[2] = scene->target[2] + op_random(0.1f);
    effect_target_make_scale_rot_mtx(-1, model, scene->angles);
    p = &scene->velocity[1];
    {
        float step = 0.062831856f;
        ang = scene->velocity[1] + step;
    }
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *p = ang;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixY(m, m, scene->velocity[1]);
    sceVu0MulMatrix(model, model, m);
    actor = &scene->actors[5];
    actor->position[0] -= scene->target[1];
    actor->position[2] -= scene->target[3];
    h = actor->channels[2] - 0x11;
    actor->channels[2] = h;
    actor->channels[1] = h;
    actor->channels[0] = h;
}
