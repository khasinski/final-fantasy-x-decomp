#include "shared/battle/overdrive/shot_scene_resources.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"

extern s32 g_status_hit_particle_ids[];
extern float g_status_hit_scales[];
extern void particle_apply_damage(P8PObj *);


static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void reels_status_hit_start(TrailFlight *item, float *rot, s32 idx) {
    P8PObj *sub = &item->impact;

    particle_mgr_start(&g_particle_mgr, sub, g_status_hit_particle_ids[idx], g_status_hit_scales[idx], 0, 0, &particle_apply_damage);
    copy_vec(item->impact.trans.f, item->end);
    *sub->rot.f = rot[0];
    *(sub->rot.f + 1) = rot[1];
    sub->param.chr = effect_target_get_chr_id(item->target);
}

void reels_status_ball_flight_task(P8Task *task) {
    float pos[4];
    TrailFlight *item = task->arg.work;
    TrailVolley *blk = &g_scene->volley;
    float t;
    s32 i;

    if (item->remaining > 0) {
        if (Sg_GetCurExecFrames() != 0) {
            item->remaining--;
        }
    }

    t = (float)item->remaining / (float)item->duration;
    for (i = 0; i < 3; i++) {
        pos[i] = item->end[i] * (1.0f - t) + item->start[i] * t;
    }
    pos[3] = 1.0f;

    blitz_weapon_draw_mdc(item->angles, pos, 0x80);
    MMI_COPY_VEC_A3_SRC_FIRST(item->moving.trans.f, pos);

    if (item->remaining <= 0) {
        reels_status_hit_start(item, item->angles, blk->mode);
        particle_mgr_free(&g_particle_mgr, &item->moving);
        blk->completed++;
        effect_task_free(task);
    }
}
