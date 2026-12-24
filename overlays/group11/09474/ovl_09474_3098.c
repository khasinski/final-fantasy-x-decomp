#include "common.h"
#include "yojimbo_scene.h"
#include "vector_ops.h"

extern void vec3_add_rotated_offset(void *a0, void *a1, void *a2);
extern void effect_target_set_org_mtx(s32 a0, void *a1);
extern void effect_target_make_scale_rot_mtx(s32 a0, void *a1, void *a2);

void yojimbo_summon_daigoro_place(void) {
    float v0[4];
    float v1[4];
    YojimboWork *w = g_scene;
    P8Vec *rotation;

    v0[0] = 0.0f;
    v0[1] = w->yaw;
    v0[2] = 0.0f;
    v0[3] = 0.0f;
    v1[0] = -20.0f;
    v1[1] = 0.0f;
    v1[2] = -50.0f;
    v1[3] = 1.0f;
    vec3_add_rotated_offset(v0, &w->yunaPosition, v1);

    effect_target_set_org_mtx(1, &w->daigoroMatrix);
    rotation = &w->daigoroRotation;
    copy_vec(rotation, &w->yunaRotation);
    copy_vec(&w->daigoroPosition, &w->yunaPosition);
    effect_target_make_scale_rot_mtx(1, &w->daigoroMatrix, rotation);
}
