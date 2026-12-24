#include "light_mgr.h"
/* 09524 light init (420 B, shared by 9524, 9392, 9394, 9397, 9517). */

#include "vu0.h"

extern void Sg_LightGetDir(s32, float *);
extern void Sg_LightGetColor(s32, float *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void effect_light_mgr_init(LightMgr *m)
{
    float v0[4];
    float v10[4];
    s32 i;
    LightFade *dir;
    LightFade *col;
    P8Task *t;

    for (i = 0; i < 3; i++) {
        Sg_LightGetDir(i, m->originalDir[i]);
        Sg_LightGetColor(i, m->originalColor[i]);
    }
    Sg_LightGetColor(i, m->originalColor[i]);

    v0[0] = 0.0f;
    v0[3] = 1.0f;
    v0[1] = 0.0f;
    v0[2] = 0.0f;

    dir = m->dir;
    col = m->color;
    for (i = 0; i < 3; i++, col++) {
        vec3_dir_to_pitch_yaw(v10, m->originalDir[i], v0);
        v10[2] = 0.0f;
        v10[3] = 0.0f;
        copy_vec4_a3(dir->cur, v10);
        copy_vec4_a3(dir->start, v10);
        copy_vec4_a3(dir->end, v10);
        copy_vec4_a3(m->originalAngles[i], v10);
        dir->timer = 0;
        dir->duration = 1;
        dir++;

        copy_vec4_a3(col->cur, m->originalColor[i]);
        copy_vec4_a3(col->end, col->cur);
        col->timer = 0;
        col->duration = 1;
    }

    copy_vec4_a3(col->cur, m->originalColor[i]);
    copy_vec4_a3(col->end, col->cur);
    col->timer = 0;
    col->duration = 1;

    t = effect_task_alloc(effect_light_mgr_task);
    t->group = 1;
    t->arg.work = m;
    effect_task_enqueue(t);
    m->task = t;
}
