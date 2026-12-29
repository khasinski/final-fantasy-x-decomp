#include "shared/particle/model_particle_scene.h"

#include "shared/math/vector_ops.h"
#include "packet_state.h"
extern s32 g_caster_motion_seq_done;
extern ParticleScene9649 *g_scene_work;

extern void hellfire_init_ground_slab_bounds(void);
extern void hellfire_slab_centroids_init(void);
extern void effect_target_get_pos(s32, void *, s32);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);

void hellfire_init_arena_layout(void)
{
    float casterPos[4];
    float center[4];
    float offset[4];
    float rotation[4];
    ParticleScene9649 *scene = g_scene_work;

    effect_target_get_pos(-1, casterPos, 0);
    effect_get_map_center(center);
    vec3_dir_to_pitch_yaw(rotation, casterPos, center);
    rotation[0] = 0.0f;
    effect_target_set_org_mtx(-1, scene->transform);
    copy_vec(scene->facing, rotation);
    effect_target_make_scale_rot_mtx(-1, scene->transform, rotation);

    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 47.64586f;
    offset[3] = 1.0f;
    copy_vec(scene->front, center);
    vec3_add_rotated_offset(rotation, scene->front, offset);
    copy_vec(scene->transform[3], scene->front);
    scene->heading = rotation[1];

    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = -30.0f;
    offset[3] = 1.0f;
    copy_vec(scene->ground, center);
    vec3_add_rotated_offset(rotation, scene->ground, offset);
    scene->ground[1] = effect_target_get_ground_y(-1);
    copy_vec(scene->groundCopy, scene->ground);
    copy_vec(scene->origin, scene->ground);
    scene->origin[1] -= 130.0f;

    copy_vec(scene->offsetPoint, center);
    offset[2] = 10.0f;
    vec3_add_rotated_offset(rotation, scene->offsetPoint, offset);
    scene->offsetPoint[1] -= 50.0f;

    copy_vec(scene->rear, center);
    offset[2] = -20.0f;
    vec3_add_rotated_offset(rotation, scene->rear, offset);

    scene->finished = 0;
    scene->targetTask = 0;
    scene->updateTask = 0;
    scene->acknowledged = 0;
    g_caster_motion_seq_done = 1;
    hellfire_init_ground_slab_bounds();
    hellfire_slab_centroids_init();
}
