#include "reels_underwater_scene_work.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}
#define COPY_VEC(dst, src) copy_vec((dst), (src))

extern void blitz_weapon_draw_mdc_underwater(float *rot, float *pos, s32 opacity);
extern void reels_status_hit_start_with_se(TrailFlight *item, float *rot, s32 kind);

void reels_status_ball_flight_task_underwater(P8Task *task)
{
    float pos[4];
    TrailFlight *item = task->arg.work;
    TrailVolley *group = &g_scene->volley;
    float t;
    float passed;
    s32 i;

    if (item->remaining > 0) {
        item->remaining--;
    }
    t = (float)item->remaining / (float)item->duration;
    passed = 1.0f - t;
    for (i = 0; i < 3; i++) {
        pos[i] = item->end[i] * passed + item->start[i] * t;
    }
    pos[3] = 1.0f;
    blitz_weapon_draw_mdc_underwater(item->angles, pos, 0x80);
    COPY_VEC(item->moving.trans.f, pos);
    if (item->remaining <= 0) {
        s32 completed;
        reels_status_hit_start_with_se(item, item->angles, group->mode);
        particle_mgr_free(&g_particle_mgr, &item->moving);
        completed = group->completed;
        group->completed = completed + 1;
        effect_task_free(task);
    }
}
