#include "vu0.h"
#include "model_particle_scene.h"

#define COPY_VEC(dst, src) MMI_COPY_VEC_A3(dst, src)

extern ParticleScene9351 *g_scene_work;
extern s32 g_caster_motion_seq_done;

extern void effect_target_get_pos(s32 a0, float *a1, s32 a2);
extern void effect_get_map_center(float *a0);
extern void vec3_dir_to_pitch_yaw(float *dst, float *a, float *b);
extern void effect_target_set_org_mtx(s32 a0, void *a1);
extern void effect_target_make_scale_rot_mtx(s32 a0, void *a1, float *a2);
extern void vec3_add_rotated_offset(float *a0, float *a1, float *a2);
extern float effect_target_get_ground_y(s32 a0);
extern void hellfire_init_ground_slab_bounds(void);
extern void hellfire_slab_centroids_init(void);

void hellfire_init_arena_layout(void)
{
    float v00[4];             /* sp+0x00 */
    float v10[4];             /* sp+0x10 */
    float v20[4];             /* sp+0x20 */
    float v30[4];             /* sp+0x30 */
    ParticleScene9351 *g = g_scene_work;

    effect_target_get_pos(-1, v00, 0);
    effect_get_map_center(v10);
    vec3_dir_to_pitch_yaw(v30, v00, v10);
    v30[0] = 0.0f;
    effect_target_set_org_mtx(-1, g->transform);
    COPY_VEC(g->facing, v30);
    effect_target_make_scale_rot_mtx(-1, g->transform, v30);

    v20[0] = 0.0f;
    v20[2] = 47.645859f;
    v20[1] = 0.0f;
    v20[3] = 1.0f;
    COPY_VEC(g->front, v10);
    vec3_add_rotated_offset(v30, g->front, v20);
    COPY_VEC(g->transform[3], g->front);
    g->heading = v30[1];

    v20[2] = -30.0f;
    v20[3] = 1.0f;
    v20[0] = 0.0f;
    v20[1] = 0.0f;
    COPY_VEC(g->ground, v10);
    vec3_add_rotated_offset(v30, g->ground, v20);
    g->ground[1] = effect_target_get_ground_y(-1);
    COPY_VEC(g->groundCopy, g->ground);
    COPY_VEC(g->origin, g->ground);
    g->origin[1] -= 130.0f;

    COPY_VEC(g->offsetPoint, v10);
    v20[2] = 10.0f;
    vec3_add_rotated_offset(v30, g->offsetPoint, v20);
    g->offsetPoint[1] -= 50.0f;

    COPY_VEC(g->rear, v10);
    v20[2] = -20.0f;
    vec3_add_rotated_offset(v30, g->rear, v20);

    g->finished = 0;
    g->targetTask = 0;
    g->updateTask = 0;
    g->acknowledged = 0;
    g_caster_motion_seq_done = 1;
    hellfire_init_ground_slab_bounds();
    hellfire_slab_centroids_init();
}
