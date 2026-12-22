#include "trail_scene.h"
#include "vu0.h"
#include "ovl_resident.h"

extern s32 D_01B00A40[];
extern float D_01B00A50[];
extern void particle_apply_damage(P8PObj *);


static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void reels_status_hit_start(TrailFlight *item, float *rot, s32 idx) {
    P8PObj *sub = &item->impact;

    particle_mgr_start(&D_01B0B2D0, sub, D_01B00A40[idx], 0, 0, &particle_apply_damage, D_01B00A50[idx]);
    copy_vec(item->impact.trans.f, item->end);
    *sub->rot.f = rot[0];
    *(sub->rot.f + 1) = rot[1];
    sub->param.chr = effect_target_get_chr_id(item->target);
}

void reels_status_ball_flight_task(P8Task *arg0) {
    float pos[4];
    TrailFlight *item = arg0->arg.work;
    TrailVolley *blk = &D_01B0B398->volley;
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
        particle_mgr_free(&D_01B0B2D0, &item->moving);
        blk->completed++;
        effect_task_free(arg0);
    }
}
