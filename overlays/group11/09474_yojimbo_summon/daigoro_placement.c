#include "common.h"
#include "shared/yojimbo_scene.h"
#include "shared/math/vector_ops.h"

extern void vec3_add_rotated_offset(void *rotation, void *position, void *offset);
extern void effect_target_set_org_mtx(s32 target, void *matrix);
extern void effect_target_make_scale_rot_mtx(s32 target, void *matrix, void *rotation);

void yojimbo_summon_daigoro_place(void) {
    float rot[4];
    float offset[4];
    YojimboWork *w = g_scene;
    P8Vec *rotation;

    rot[0] = 0.0f;
    rot[1] = w->yaw;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[0] = -20.0f;
    offset[1] = 0.0f;
    offset[2] = -50.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(rot, &w->yunaPosition, offset);

    effect_target_set_org_mtx(1, &w->daigoroMatrix);
    rotation = &w->daigoroRotation;
    copy_vec(rotation, &w->yunaRotation);
    copy_vec(&w->daigoroPosition, &w->yunaPosition);
    effect_target_make_scale_rot_mtx(1, &w->daigoroMatrix, rotation);
}
