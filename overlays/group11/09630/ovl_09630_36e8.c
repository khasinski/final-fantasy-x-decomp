#include "three_pass_mesh_state.h"
#include "vu0.h"
#include "externs.h"

extern s32 g_caster_motion_seq_done;
extern s32 g_prop_motion_seq_done;
extern s32 g_cloak_motion_seq_done;
extern MeshEffect09630 *g_scene_work;

extern void effect_target_get_pos(s32, void *, s32);
extern float effect_target_get_yaw(s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_set_visible_appear(s32, s32);
extern void effect_target_set_visible(s32, s32);
extern void effect_target_set_effect_level(s32, s32);
extern void shiva_summon_build_crystal_uvs(void);

void dark_shiva_summon_init_state(void) {
    float sp0[4];
    float sp10[4];
    float sp20[4];
    MeshEffect09630 *s0 = g_scene_work;

    effect_target_get_pos(-1, sp0, 0);
    MMI_COPY_VEC_A3(s0->origin.f, sp0);
    sp10[0] = 0.0f;
    sp10[1] = effect_target_get_yaw(-1);
    sp10[2] = 0.0f;
    sp10[3] = 0.0f;
    MMI_COPY_VEC_A3(s0->poses[0].rotation.f, sp10);
    MMI_COPY_VEC_A3(s0->poses[0].position.f, sp0);
    effect_target_set_org_mtx(-1, s0->transforms[0].r);
    effect_target_make_scale_rot_mtx(-1, s0->transforms[0].r, sp10);
    MMI_COPY_VEC_A3(s0->transforms[0].r[3].f, s0->poses[0].position.f);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_effect_level(-1, 0);

    s0->heading = sp10[1];
    MMI_COPY_VEC_A3(s0->emissionPosition.f, sp0);
    sp20[0] = 0.0f;
    sp20[1] = 0.0f;
    sp20[2] = 15.0f;
    vec3_add_rotated_offset(sp10, s0->emissionPosition.f, sp20);

    MMI_COPY_VEC_A3(s0->restorePosition.f, sp0);
    sp20[0] = 0.0f;
    sp20[1] = 0.0f;
    sp20[2] = 24.0f;
    vec3_add_rotated_offset(sp10, s0->restorePosition.f, sp20);

    shiva_summon_build_crystal_uvs();
    s0->finished = 0;
    s0->mesh.rotation.values[0] = 0.0f;
    s0->mesh.rotation.values[1] = 0.0f;
    s0->mesh.rotation.values[2] = 0.0f;
    s0->mesh.rotation.values[3] = 0.0f;
    s0->mesh.rotation.values[4] = 0.0f;
    s0->mesh.rotation.values[5] = 0.0f;
    s0->mesh.rotation.values[6] = 0.0f;
    s0->mesh.rotation.values[7] = 0.0f;
    s0->mesh.rotation.values[8] = 0.0f;
    s0->mesh.rotation.values[9] = 0.0f;
    s0->mesh.rotation.values[10] = 0.0f;
    s0->mesh.rotation.values[11] = 0.0f;
    s0->drawTask = 0;
    g_caster_motion_seq_done = 1;
    s0->meshTask = 0;
    g_prop_motion_seq_done = 1;
    g_cloak_motion_seq_done = 1;
}
