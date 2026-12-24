#include "model_particle_scene.h"

#include "vector_ops.h"
#include "externs.h"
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
    float v0[4];
    float v1[4];
    float v2[4];
    float v3[4];
    ParticleScene9649 *scene = g_scene_work;

    effect_target_get_pos(-1, v0, 0);
    effect_get_map_center(v1);
    vec3_dir_to_pitch_yaw(v3, v0, v1);
    v3[0] = 0.0f;
    effect_target_set_org_mtx(-1, scene->transform);
    copy_vec(scene->facing, v3);
    effect_target_make_scale_rot_mtx(-1, scene->transform, v3);

    v2[0] = 0.0f;
    v2[1] = 0.0f;
    v2[2] = 47.64586f;
    v2[3] = 1.0f;
    copy_vec(scene->front, v1);
    vec3_add_rotated_offset(v3, scene->front, v2);
    copy_vec(scene->transform[3], scene->front);
    scene->heading = v3[1];

    v2[0] = 0.0f;
    v2[1] = 0.0f;
    v2[2] = -30.0f;
    v2[3] = 1.0f;
    copy_vec(scene->ground, v1);
    vec3_add_rotated_offset(v3, scene->ground, v2);
    scene->ground[1] = effect_target_get_ground_y(-1);
    copy_vec(scene->groundCopy, scene->ground);
    copy_vec(scene->origin, scene->ground);
    scene->origin[1] -= 130.0f;

    copy_vec(scene->offsetPoint, v1);
    v2[2] = 10.0f;
    vec3_add_rotated_offset(v3, scene->offsetPoint, v2);
    scene->offsetPoint[1] -= 50.0f;

    copy_vec(scene->rear, v1);
    v2[2] = -20.0f;
    vec3_add_rotated_offset(v3, scene->rear, v2);

    scene->finished = 0;
    scene->targetTask = 0;
    scene->updateTask = 0;
    scene->acknowledged = 0;
    g_caster_motion_seq_done = 1;
    hellfire_init_ground_slab_bounds();
    hellfire_slab_centroids_init();
}
