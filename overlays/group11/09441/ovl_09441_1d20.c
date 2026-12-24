#include "scene.h"
#include "vu0.h"

extern void effect_target_set_pos(s32, float *);

void tornado_reposition_start(void) {
    float position[4];
    float rotation[4];
    float offset[4];
    SceneWork_09441 *s = g_scene;

    MMI_COPY_VEC_A3(s->objects[0].trans.f, s->center);
    rotation[0] = 0.0f;
    rotation[1] = s->targetYaw;
    rotation[2] = 0.0f;
    rotation[3] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 130.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(rotation, s->objects[0].trans.f, offset);

    s->objects[0].on_tick = 0;
    MMI_COPY_VEC_A3(s->destination, s->objects[0].trans.f);
    s->moveFrames = 120;
    MMI_COPY_VEC_A3(position, s->center);
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 105.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(rotation, position, offset);
    effect_target_set_pos(-1, position);
}
