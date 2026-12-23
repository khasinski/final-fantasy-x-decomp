#include "scene.h"
#include "vu0.h"

extern void effect_target_set_pos(s32, float *);

void tornado_reposition_start(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    SceneWork_09441 *s = D_01B093A8;

    MMI_COPY_VEC_A3(s->objects[0].trans.f, s->center);
    v1[0] = 0.0f;
    v1[1] = s->targetYaw;
    v1[2] = 0.0f;
    v1[3] = 0.0f;
    v2[0] = 0.0f;
    v2[1] = 0.0f;
    v2[2] = 130.0f;
    v2[3] = 1.0f;
    vec3_add_rotated_offset(v1, s->objects[0].trans.f, v2);

    s->objects[0].on_tick = 0;
    MMI_COPY_VEC_A3(s->destination, s->objects[0].trans.f);
    s->moveFrames = 120;
    MMI_COPY_VEC_A3(v0, s->center);
    v2[0] = 0.0f;
    v2[1] = 0.0f;
    v2[2] = 105.0f;
    v2[3] = 1.0f;
    vec3_add_rotated_offset(v1, v0, v2);
    effect_target_set_pos(-1, v0);
}
