#include "model_particle_scene.h"
#include "vu0.h"

extern s32 D_01B0BC8C;
extern ParticleScene9607 *D_01B0BC98;

extern void effect_target_get_pos(s32, void *, s32);
extern s32 effect_targets_get_focus_pos(void *);
extern float effect_target_get_ground_y(s32);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void hellfire_build_arena_bounds(void);
extern void func_01B01968(void);

void dark_hellfire_init_arena_layout(void) {
    float sp0[4];
    float sp10[4];
    float sp20[4];
    ParticleScene9607 *scene = D_01B0BC98;
    float *start = scene->start;
    float *ground;

    effect_target_get_pos(-1, sp0, 0);
    MMI_COPY_VEC_A3(start, sp0);
    ground = scene->ground;
    scene->ground[1] = effect_target_get_ground_y(effect_targets_get_focus_pos(ground));
    vec3_dir_to_pitch_yaw(sp10, sp0, ground);
    sp10[0] = 0.0f;
    MMI_COPY_VEC_A3(scene->facing, sp10);
    MMI_COPY_VEC_A3(scene->source, sp0);
    effect_target_set_org_mtx(-1, scene->transform);
    effect_target_make_scale_rot_mtx(-1, scene->transform, sp10);

    scene->heading = sp10[1];
    sp20[0] = 0.0f;
    sp20[1] = 0.0f;
    sp20[2] = -60.0f;
    sp20[3] = 1.0f;
    MMI_COPY_VEC_A3(scene->offsetPoint, start);
    vec3_add_rotated_offset(sp10, scene->offsetPoint, sp20);

    scene->updateTask = 0;
    scene->finished = 0;
    D_01B0BC8C = 1;
    hellfire_build_arena_bounds();
    func_01B01968();
}
