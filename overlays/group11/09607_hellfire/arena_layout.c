#include "shared/particle/model_particle_scene.h"
#include "vu0.h"

extern s32 g_caster_motion_seq_done;
extern ParticleScene9607 *g_scene_work;

extern void effect_target_get_pos(s32, void *, s32);
extern s32 effect_targets_get_focus_pos(void *);
extern float effect_target_get_ground_y(s32);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void hellfire_build_arena_bounds(void);
extern void hellfire_slab_centroids_init(void);

void dark_hellfire_init_arena_layout(void) {
    float casterPos[4];
    float rotation[4];
    float offset[4];
    ParticleScene9607 *scene = g_scene_work;
    float *start = scene->start;
    float *ground;

    effect_target_get_pos(-1, casterPos, 0);
    MMI_COPY_VEC_A3(start, casterPos);
    ground = scene->ground;
    scene->ground[1] = effect_target_get_ground_y(effect_targets_get_focus_pos(ground));
    vec3_dir_to_pitch_yaw(rotation, casterPos, ground);
    rotation[0] = 0.0f;
    MMI_COPY_VEC_A3(scene->facing, rotation);
    MMI_COPY_VEC_A3(scene->source, casterPos);
    effect_target_set_org_mtx(-1, scene->transform);
    effect_target_make_scale_rot_mtx(-1, scene->transform, rotation);

    scene->heading = rotation[1];
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = -60.0f;
    offset[3] = 1.0f;
    MMI_COPY_VEC_A3(scene->offsetPoint, start);
    vec3_add_rotated_offset(rotation, scene->offsetPoint, offset);

    scene->updateTask = 0;
    scene->finished = 0;
    g_caster_motion_seq_done = 1;
    hellfire_build_arena_bounds();
    hellfire_slab_centroids_init();
}
