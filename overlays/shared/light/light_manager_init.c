#include "light_manager.h"
/* 09524 light init (420 B, shared by 9524, 9392, 9394, 9397, 9517). */

#include "shared/math/vector_ops.h"

extern void Sg_LightGetDir(s32, float *);
extern void Sg_LightGetColor(s32, float *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void effect_light_mgr_init(LightMgr *manager)
{
    float origin[4];
    float pitch_yaw[4];
    s32 i;
    LightFade *dir;
    LightFade *col;
    P8Task *t;

    for (i = 0; i < 3; i++) {
        Sg_LightGetDir(i, manager->originalDir[i]);
        Sg_LightGetColor(i, manager->originalColor[i]);
    }
    Sg_LightGetColor(i, manager->originalColor[i]);

    origin[0] = 0.0f;
    origin[3] = 1.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;

    dir = manager->dir;
    col = manager->color;
    for (i = 0; i < 3; i++, col++) {
        vec3_dir_to_pitch_yaw(pitch_yaw, manager->originalDir[i], origin);
        pitch_yaw[2] = 0.0f;
        pitch_yaw[3] = 0.0f;
        copy_vec(dir->cur, pitch_yaw);
        copy_vec(dir->start, pitch_yaw);
        copy_vec(dir->end, pitch_yaw);
        copy_vec(manager->originalAngles[i], pitch_yaw);
        dir->timer = 0;
        dir->duration = 1;
        dir++;

        copy_vec(col->cur, manager->originalColor[i]);
        copy_vec(col->end, col->cur);
        col->timer = 0;
        col->duration = 1;
    }

    copy_vec(col->cur, manager->originalColor[i]);
    copy_vec(col->end, col->cur);
    col->timer = 0;
    col->duration = 1;

    t = effect_task_alloc(effect_light_mgr_task);
    t->group = 1;
    t->arg.work = manager;
    effect_task_enqueue(t);
    manager->task = t;
}
