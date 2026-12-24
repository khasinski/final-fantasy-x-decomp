#include "common.h"
#include "vu0.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x980];
    u8 f980[0x40];
    u8 f9C0[0x10];
    u8 f9D0[0x10];
    float f9E0[4];
    float f9F0[4];
    u8 padA00[0x5870];
    s32 f6270;
    s32 f6274;
    float f6278;
    s32 arr627C[12];
    s32 f62AC;
    s32 f62B0;
} Ovl09209Work21a8;

typedef struct {
    int w00;
    int count;
} Ovl09209E48_09209_01b021a8;

typedef struct {
    u8 pad00[0x14];
    s32 f14;
} Ovl09209BD38;

extern Ovl09209Work21a8 *g_scene_work;
extern s32 g_alt_ice_block_scenes[];
extern Ovl09209E48_09209_01b021a8 g_targets;
extern Ovl09209BD38 g_caster_motion_seq;

extern void effect_target_get_pos(s32, float *, s32);
extern float effect_target_get_yaw(s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, float *);
extern void effect_target_set_effect_level(s32, s32);
extern s32 effect_targets_get_focus_pos(void *);
extern float effect_target_get_ground_y(s32);
extern void effect_set_other_allies_visible(s32);
extern void diamond_dust_ice_shards_init(void);
extern s32 effect_target_get_normal_motion_speed(s32);

void diamond_dust_init_state(void)
{
    Ovl09209Work21a8 *w = g_scene_work;
    float v0[4];
    float v1[4];
    s32 s7;
    s32 *tbl;
    s32 found;
    s32 ret;
    s32 i;

    s7 = MsGetBattleScene();
    found = 0;
    for (tbl = g_alt_ice_block_scenes; *tbl != -1; tbl++) {
        if (*tbl == s7) {
            found = 1;
            break;
        }
    }
    if (!found) {
        w->f62AC = 0;
    } else {
        w->f62AC = 7;
    }

    effect_target_get_pos(-1, v0, 0);
    MMI_COPY_VEC_A3(w->f9E0, v0);
    v1[0] = 0.0f;
    v1[1] = effect_target_get_yaw(-1);
    v1[2] = 0.0f;
    v1[3] = 0.0f;
    MMI_COPY_VEC_A3(w->f9C0, v1);
    MMI_COPY_VEC_A3(w->f9D0, v0);
    effect_target_set_org_mtx(-1, w->f980);
    effect_target_make_scale_rot_mtx(-1, w->f980, v1);
    effect_target_set_effect_level(-1, 0);
    ret = effect_targets_get_focus_pos(w->f9F0);
    if (s7 == 0x018B0046) {
        w->f9F0[1] = w->f9E0[1];
    } else {
        w->f9F0[1] = effect_target_get_ground_y(ret);
    }
    w->f6278 = v1[1];
    effect_set_other_allies_visible(0);
    diamond_dust_ice_shards_init();
    for (i = 0; i < g_targets.count; i++) {
        w->arr627C[i] = effect_target_get_normal_motion_speed(i);
    }
    w->f6270 = 0;
    w->f6274 = 0;
    w->f62B0 = 0;
    g_caster_motion_seq.f14 = 1;
}
