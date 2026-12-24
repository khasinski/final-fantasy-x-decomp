#include "scene.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}
#define COPY_VEC(dst, src) copy_vec((dst), (src))

extern void blitz_weapon_draw_mdc_underwater(float *a0, float *a1, s32 a2);
extern void reels_status_hit_start_with_se(SceneMotion *a0, float *a1, s32 a2);

void reels_status_ball_flight_task_underwater(P8Task *task)
{
    float position[4];
    SceneMotion *ent = task->arg.work;
    DirectGroup *group = &g_scene->status;
    float t;
    float omt;
    s32 i;

    if (ent->remaining > 0) {
        ent->remaining--;
    }
    t = (float)ent->remaining / (float)ent->duration;
    omt = 1.0f - t;
    for (i = 0; i < 3; i++) {
        position[i] = ent->end[i] * omt + ent->start[i] * t;
    }
    position[3] = 1.0f;
    blitz_weapon_draw_mdc_underwater(ent->rotation, position, 0x80);
    COPY_VEC(ent->object.trans.f, position);
    if (ent->remaining <= 0) {
        s32 cnt;
        reels_status_hit_start_with_se(ent, ent->rotation, group->mode);
        particle_mgr_free(&g_particle_mgr, &ent->object);
        cnt = group->completed;
        group->completed = cnt + 1;
        effect_task_free(task);
    }
}
