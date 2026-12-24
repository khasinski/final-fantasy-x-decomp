#include "scene.h"
#include "p8_motion.h"
#include "vu0.h"
#include "ovl_resident.h"

extern DiamondDustScene *g_scene_work;
extern s32 g_alt_ice_block_scenes[];
extern P8Targets g_targets;
extern P8Motion g_caster_motion_seq;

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
    DiamondDustScene *w = g_scene_work;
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
        w->iceBlockParticle = 0;
    } else {
        w->iceBlockParticle = 7;
    }

    effect_target_get_pos(-1, v0, 0);
    MMI_COPY_VEC_A3(w->casterStartPos, v0);
    v1[0] = 0.0f;
    v1[1] = effect_target_get_yaw(-1);
    v1[2] = 0.0f;
    v1[3] = 0.0f;
    MMI_COPY_VEC_A3(w->casterRot, v1);
    MMI_COPY_VEC_A3(w->casterPos, v0);
    effect_target_set_org_mtx(-1, w->casterMtx);
    effect_target_make_scale_rot_mtx(-1, w->casterMtx, v1);
    effect_target_set_effect_level(-1, 0);
    ret = effect_targets_get_focus_pos(w->focusPos);
    if (s7 == 0x018B0046) {
        w->focusPos[1] = w->casterStartPos[1];
    } else {
        w->focusPos[1] = effect_target_get_ground_y(ret);
    }
    w->casterYaw = v1[1];
    effect_set_other_allies_visible(0);
    diamond_dust_ice_shards_init();
    for (i = 0; i < g_targets.count; i++) {
        w->targetMotionSpeeds[i] = effect_target_get_normal_motion_speed(i);
    }
    w->shardsTask = 0;
    w->shivaMdcTask = 0;
    w->done = 0;
    g_caster_motion_seq.done = 1;
}
