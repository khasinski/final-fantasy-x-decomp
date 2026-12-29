#include "shared/particle/model_particle_scene.h"
#include "shared/draw/vu0_overlay.h"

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
    float casterPos[4];
    float angles[4];
    float offset[4];
    ParticleScene9607 *scene = g_scene_work;
    float *start = scene->start;
    float *ground;

    effect_target_get_pos(-1, casterPos, 0);
    COPY_VEC(start, casterPos);

    ground = scene->ground;
    scene->ground[1] = effect_target_get_ground_y(effect_targets_get_focus_pos(ground));

    vec3_dir_to_pitch_yaw(angles, casterPos, ground);
    angles[0] = 0.0f;
    COPY_VEC(scene->facing, angles);
    {
        float *source = scene->source;
        COPY_VEC(source, casterPos);
    }

    effect_target_set_org_mtx(-1, scene->transform);
    effect_target_make_scale_rot_mtx(-1, scene->transform, angles);

    scene->heading = angles[1];
    {
        float *offsetPoint = scene->offsetPoint;
        float z = -60.0f;
        float w = 1.0f;
        offset[2] = z;
        offset[3] = w;
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        COPY_VEC(offsetPoint, start);
        vec3_add_rotated_offset(angles, offsetPoint, offset);
    }

    scene->updateTask = 0;
    scene->finished = 0;
    g_caster_motion_seq_done = 1;
    hellfire_build_arena_bounds();
    hellfire_slab_centroids_init();
}
