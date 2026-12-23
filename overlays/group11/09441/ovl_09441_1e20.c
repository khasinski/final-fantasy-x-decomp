#include "scene.h"

extern float curve_blend_5pt(float, float, float, float, float, float);

void tornado_vortex_advance_step(void) {
    float tmp[4];
    SceneWork_09441 *s = D_01B093A8;
    s32 rem;
    float t;
    float *p0;
    float *p1;
    float *dst;
    s32 i;

    rem = s->moveFrames;
    if (rem > 0) {
        rem--;
        s->moveFrames = rem;
    }

    t = (float)rem / 120.0f;
    dst = tmp;
    p1 = s->center;
    p0 = s->destination;
    for (i = 0; i < 3; i++) {
        float diff = p1[i] - p0[i];
        dst[i] = p0[i] + curve_blend_5pt(diff, diff * 0.99f, diff * 0.9f, diff * 0.5f, 0.0f, t);
    }

    s->objects[0].trans.v.x = tmp[0];
    s->objects[0].trans.v.z = tmp[2];
}
