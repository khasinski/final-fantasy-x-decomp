#include "scene.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

/* DEBT(FAKE): This copy loads the center into $7 before preparing the stack destination. */
#define copy_vec_r(dst, src) { \
    MMI_COPY_VEC_A3(dst, src); \
}

extern void effect_target_set_pos(s32, float *);

void tornado_reposition_start(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    SceneWork_09441 *s = D_01B093A8;
    float *center = s->center;

    copy_vec(s->objects[0].trans.f, center);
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
    copy_vec(s->destination, s->objects[0].trans.f);
    {
        s->moveFrames = 120;
    }
    copy_vec_r(v0, center);
    v2[2] = 105.0f;
    v2[3] = 1.0f;
    {
        float *a1 = v0;
        v2[0] = 0.0f;
        v2[1] = 0.0f;
        vec3_add_rotated_offset(v1, a1, v2);
    }
    effect_target_set_pos(-1, v0);
}
