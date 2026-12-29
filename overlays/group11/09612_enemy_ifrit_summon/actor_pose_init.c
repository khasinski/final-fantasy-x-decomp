#include "group11/09348_ifrit_summon/particle_part_scene.h"
#include "shared/math/vector_ops.h"

extern PartScene9612 *g_scene_work;
extern s32 g_caster_motion_seq_done;

extern void effect_target_get_pos(s32, float *, s32);
extern float effect_target_get_yaw(s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_target_set_visible_appear(s32, s32);
extern void effect_target_set_visible(s32, s32);
extern void vec3_add_rotated_offset(void *, void *, void *);

void dark_ifrit_summon_work_init(void) {
    float casterPos[4];
    float rotation[4];
    float offset[4];
    PartScene9612 *s = g_scene_work;

    effect_target_get_pos(-1, casterPos, 0);
    copy_vec(s->origin, casterPos);
    rotation[0] = 0.0f;
    rotation[1] = effect_target_get_yaw(-1);
    rotation[2] = 0.0f;
    copy_vec(s->angles, rotation);
    copy_vec(s->position, casterPos);
    effect_target_set_org_mtx(-1, s->matrix);
    effect_target_make_scale_rot_mtx(-1, s->matrix, rotation);
    copy_vec(s->matrix[3], s->position);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);

    s->yaw = rotation[1];
    copy_vec(s->eruption, casterPos);
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = -5.0f;
    vec3_add_rotated_offset(rotation, s->eruption, offset);
    s->finished = 0;
    g_caster_motion_seq_done = 1;
}
