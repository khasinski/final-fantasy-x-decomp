#include "three_pass_mesh_state.h"
#include "p8_motion.h"
#include "ovl_vec.h"
#include "vu0.h"
#include "p8_api.h"

static __inline__ void copy_vec(void *dst, const void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern MeshEffect09206 *g_scene_work;
extern P8Motion g_yuna_motion_seq;
extern P8Motion g_shiva_motion_seq;
extern P8Motion g_prop_motion_seq;
extern P8Motion g_cloak_motion_seq;

extern void shiva_summon_build_crystal_uvs(void);

void shiva_summon_init_state(void)
{
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
    MeshEffect09206 *s = g_scene_work;

    effect_target_get_pos(0, &v0, 0);
    copy_vec(&s->origin, &v0);
    v1.x = 0.0f;
    v1.y = effect_target_get_yaw(0);
    v1.z = 0.0f;
    v1.w = 0.0f;
    copy_vec(&s->poses[0].rotation, &v1);
    copy_vec(&s->poses[0].position, &v0);
    effect_target_set_org_mtx(0, s->transforms[0].r);
    effect_target_make_scale_rot_mtx(0, s->transforms[0].r, &v1);
    copy_vec(&s->transforms[0].r[3].f, &s->poses[0].position);
    copy_vec(&s->poses[1].rotation, &v1);
    copy_vec(&s->poses[1].position, &v0);
    effect_target_set_org_mtx(-1, s->transforms[1].r);
    effect_target_make_scale_rot_mtx(-1, s->transforms[1].r, &v1);
    copy_vec(&s->transforms[1].r[3].f, &s->poses[1].position);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_effect_level(-1, 0);
    s->heading = v1.y;
    copy_vec(&s->emissionPosition, &s->poses[0].position);
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 15.0f;
    vec3_add_rotated_offset(&v1, &s->emissionPosition, &v2);
    copy_vec(&s->restorePosition, &s->poses[0].position);
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 24.0f;
    vec3_add_rotated_offset(&v1, &s->restorePosition, &v2);
    shiva_summon_build_crystal_uvs();
    s->mesh.rotation.vectors.axis[0] = 0.0f;
    s->mesh.rotation.vectors.axis[1] = 0.0f;
    s->mesh.rotation.vectors.axis[2] = 0.0f;
    s->mesh.rotation.vectors.axis[3] = 0.0f;
    s->mesh.rotation.vectors.reflection[0] = 0.0f;
    s->mesh.rotation.vectors.reflection[1] = 0.0f;
    s->mesh.rotation.vectors.reflection[2] = 0.0f;
    s->mesh.rotation.vectors.reflection[3] = 0.0f;
    s->mesh.rotation.vectors.overlay[0] = 0.0f;
    s->mesh.rotation.vectors.overlay[1] = 0.0f;
    s->mesh.rotation.vectors.overlay[2] = 0.0f;
    s->mesh.rotation.vectors.overlay[3] = 0.0f;
    s->meshTask = 0;
    s->drawTask = 0;
    s->finished = 0;
    g_yuna_motion_seq.done = 1;
    g_shiva_motion_seq.done = 1;
    g_prop_motion_seq.done = 1;
    g_cloak_motion_seq.done = 1;
}
