#include "common.h"
#include "shared/battle/resident_api.h"
#include "vu0.h"
#include "group11/09209_diamond_dust/diamond_dust_scene_work.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern s32 g_caster_motion_seq_done;

extern void effect_target_get_pos(s32, float *, s32);
extern float effect_target_get_yaw(s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_target_set_effect_level(s32, s32);
extern int effect_targets_get_focus_pos(void *);
extern float effect_target_get_ground_y(void *);
extern void effect_set_other_allies_visible(s32);
extern void diamond_dust_ice_shards_init(void);

void diamond_dust_short_init_state(void) {
    float caster_pos[4];
    float rot[4];
    DiamondDustWork *work = g_scene_work;
    void *p;
    float y;

    effect_target_get_pos(-1, caster_pos, 0);
    copy_vec(&work->origin, caster_pos);
    rot[0] = 0.0f;
    rot[1] = effect_target_get_yaw(-1);
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    copy_vec(&work->casterRotation, rot);
    copy_vec(&work->casterPosition, caster_pos);

    effect_target_set_org_mtx(-1, &work->casterMatrix);
    effect_target_make_scale_rot_mtx(-1, &work->casterMatrix, rot);
    effect_target_set_effect_level(-1, 0);

    p = effect_targets_get_focus_pos(&work->focus);
#ifndef FFX_EFFECT_EARLY
    if (MsGetBattleScene() == 0x18B0046) {
        work->focus.v.y = work->origin.v.y;
    } else
#endif
    {
        work->focus.v.y = effect_target_get_ground_y(p);
    }
    work->yaw = rot[1];
    effect_set_other_allies_visible(0);
    diamond_dust_ice_shards_init();
    work->shardTask = 0;
    work->modelTask = 0;
    work->finished = 0;
    g_caster_motion_seq_done = 1;
}
