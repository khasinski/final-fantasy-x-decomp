#include "particle_part_scene.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/effect_api.h"

static inline void copy_vec_v1(void *dst, void *src) {
    void *d = dst;
    MMI_COPY_VEC_A3(d, src);
}

extern PartScene9348 *g_scene_work;
extern s32 g_caster_motion_seq_done;
extern s32 g_yuna_motion_seq_done;


void ifrit_summon_work_init(void) {
    float position[4];
    float angles[4];
    float offset[4];
    PartScene9348 *scene = g_scene_work;

    effect_target_get_pos(0, position, 0);
    copy_vec(scene->yunaStart, position);
    angles[0] = 0.0f;
    angles[1] = effect_target_get_yaw(0);
    {
        void *p = scene->yunaAngles;
        angles[2] = 0.0f;
        copy_vec(p, angles);
    }
    copy_vec(scene->yunaPosition, position);
    effect_target_set_org_mtx(0, scene->yunaBasis);
    effect_target_make_scale_rot_mtx(0, scene->yunaBasis, angles);
    copy_vec(scene->yunaTranslation, scene->yunaPosition);
    copy_vec_v1(scene->ifritAngles, angles);
    copy_vec(scene->ifritPosition, position);
    scene->ifritPosition[1] += 47.0f;
    {
        u8 *basis;
        basis = scene->ifritBasis;
        effect_target_set_org_mtx(-1, basis);
        effect_target_make_scale_rot_mtx(-1, basis, angles);
    }
    copy_vec(scene->ifritTranslation, scene->ifritPosition);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    scene->yaw = angles[1];
    copy_vec(scene->eruption, scene->yunaPosition);
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = -5.0f;
    vec3_add_rotated_offset(angles, scene->eruption, offset);
    scene->finished = 0;
    g_yuna_motion_seq_done = 1;
    g_caster_motion_seq_done = 1;
}
