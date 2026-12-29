#include "shared/battle/overdrive/reels_scene_work.h"
#include "vu0.h"

extern void reels_status_hit_start_with_se(TrailFlight *, float *, s32);
extern void blitz_weapon_draw_mdc(float *, float *, s32);

void reels_status_ball_flight_task_with_se(P8Task *task) {
    float pos[4];
    TrailFlight *item = task->arg.work;
    TrailVolley *blk = &g_scene->volley;
    float *angles;
    float t;
    float u;
    s32 i;

    if (item->remaining > 0) {
        item->remaining--;
    }
    t = (float)item->remaining / (float)item->duration;
    angles = item->angles;
    u = 1.0f - t;
    for (i = 0; i < 3; i++) {
        pos[i] = item->end[i] * u + item->start[i] * t;
    }
    pos[3] = 1.0f;
    blitz_weapon_draw_mdc(angles, pos, 0x80);
    MMI_COPY_VEC_A3(item->moving.trans.f, pos);
    if (item->remaining <= 0) {
        reels_status_hit_start_with_se(item, angles, blk->mode);
        particle_mgr_free(&g_particle_mgr, &item->moving);
        blk->completed++;
        effect_task_free(task);
    }
}
