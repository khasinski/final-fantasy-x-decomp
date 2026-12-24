#include "model_particle_scene.h"
#include "vu0_overlay.h"

extern ParticleScene9607 *g_scene_work;
extern u32 g_caster_motion_seq_done;

extern void effect_target_get_pos(s32, void *, s32);
extern s32 effect_targets_get_focus_pos(void *);
extern float effect_target_get_ground_y(s32);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void hellfire_build_arena_bounds(void);
extern void hellfire_slab_centroids_init(void);

#define COPY_VEC(dst, src) \
    MMI_COPY_VEC_A3(dst, src)

void dark_hellfire_init_arena_layout(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    ParticleScene9607 *scene = g_scene_work;
    float *start = scene->start;
    float *ground;

    effect_target_get_pos(-1, v0, 0);
    COPY_VEC(start, v0);

    ground = scene->ground;
    scene->ground[1] = effect_target_get_ground_y(effect_targets_get_focus_pos(ground));

    vec3_dir_to_pitch_yaw(v1, v0, ground);
    v1[0] = 0.0f;
    COPY_VEC(scene->facing, v1);
    {
        float *source = scene->source;
        COPY_VEC(source, v0);
    }

    effect_target_set_org_mtx(-1, scene->transform);
    effect_target_make_scale_rot_mtx(-1, scene->transform, v1);

    scene->heading = v1[1];
    {
        float *offsetPoint = scene->offsetPoint;
        float f_neg60 = -60.0f;
        float f_one = 1.0f;
        v2[2] = f_neg60;
        v2[3] = f_one;
        v2[0] = 0.0f;
        v2[1] = 0.0f;
        COPY_VEC(offsetPoint, start);
        vec3_add_rotated_offset(v1, offsetPoint, v2);
    }

    scene->updateTask = 0;
    scene->finished = 0;
    g_caster_motion_seq_done = 1;
    hellfire_build_arena_bounds();
    hellfire_slab_centroids_init();
}
