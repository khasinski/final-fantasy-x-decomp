#include "common.h"
#include "ovl_resident.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 *g_scene_work;
extern s32 g_caster_motion_seq_done;

extern void effect_target_get_pos(s32, float *, s32);
extern float effect_target_get_yaw(s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_target_set_effect_level(s32, s32);
extern void *effect_targets_get_focus_pos(void *);
extern float effect_target_get_ground_y(void *);
extern void effect_set_other_allies_visible(s32);
extern void diamond_dust_ice_shards_init(void);

void diamond_dust_short_init_state(void) {
    float v0[4];
    float v1[4];
    u8 *s = g_scene_work;
    void *p;
    float y;

    effect_target_get_pos(-1, v0, 0);
    copy_vec(s + 0x9E0, v0);
    v1[0] = 0.0f;
    v1[1] = effect_target_get_yaw(-1);
    v1[2] = 0.0f;
    v1[3] = 0.0f;
    copy_vec(s + 0x9C0, v1);
    copy_vec(s + 0x9D0, v0);

    effect_target_set_org_mtx(-1, s + 0x980);
    effect_target_make_scale_rot_mtx(-1, s + 0x980, v1);
    effect_target_set_effect_level(-1, 0);

    p = effect_targets_get_focus_pos(s + 0x9F0);
    if (MsGetBattleScene() == 0x18B0046) {
        *(float *)(s + 0x9F4) = *(float *)(s + 0x9E4);
    } else {
        *(float *)(s + 0x9F4) = effect_target_get_ground_y(p);
    }
    *(float *)(s + 0x6278) = v1[1];
    effect_set_other_allies_visible(0);
    diamond_dust_ice_shards_init();
    *(s32 *)(s + 0x6270) = 0;
    *(s32 *)(s + 0x6274) = 0;
    *(s32 *)(s + 0x628C) = 0;
    g_caster_motion_seq_done = 1;
}
