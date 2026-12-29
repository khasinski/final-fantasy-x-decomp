#include "group11/09206_shiva_summon/three_pass_mesh_state.h"
#include "vu0.h"
#include "scene_resources.h"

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
    float pos[4];
    float rot[4];
    float offset[4];
    MeshEffect09630 *work = g_scene_work;

    effect_target_get_pos(-1, pos, 0);
    MMI_COPY_VEC_A3(work->origin.f, pos);
    rot[0] = 0.0f;
    rot[1] = effect_target_get_yaw(-1);
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    MMI_COPY_VEC_A3(work->poses[0].rotation.f, rot);
    MMI_COPY_VEC_A3(work->poses[0].position.f, pos);
    effect_target_set_org_mtx(-1, work->transforms[0].r);
    effect_target_make_scale_rot_mtx(-1, work->transforms[0].r, rot);
    MMI_COPY_VEC_A3(work->transforms[0].r[3].f, work->poses[0].position.f);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_effect_level(-1, 0);

    work->heading = rot[1];
    MMI_COPY_VEC_A3(work->emissionPosition.f, pos);
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 15.0f;
    vec3_add_rotated_offset(rot, work->emissionPosition.f, offset);

    MMI_COPY_VEC_A3(work->restorePosition.f, pos);
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 24.0f;
    vec3_add_rotated_offset(rot, work->restorePosition.f, offset);

    shiva_summon_build_crystal_uvs();
    work->finished = 0;
    work->mesh.rotation.values[0] = 0.0f;
    work->mesh.rotation.values[1] = 0.0f;
    work->mesh.rotation.values[2] = 0.0f;
    work->mesh.rotation.values[3] = 0.0f;
    work->mesh.rotation.values[4] = 0.0f;
    work->mesh.rotation.values[5] = 0.0f;
    work->mesh.rotation.values[6] = 0.0f;
    work->mesh.rotation.values[7] = 0.0f;
    work->mesh.rotation.values[8] = 0.0f;
    work->mesh.rotation.values[9] = 0.0f;
    work->mesh.rotation.values[10] = 0.0f;
    work->mesh.rotation.values[11] = 0.0f;
    work->drawTask = 0;
    g_caster_motion_seq_done = 1;
    work->meshTask = 0;
    g_prop_motion_seq_done = 1;
    g_cloak_motion_seq_done = 1;
}
