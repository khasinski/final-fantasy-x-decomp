#include "scene.h"

extern float curve_blend_5pt(float, float, float, float, float, float);

void tornado_vortex_advance_step(void) {
    float pos[4];
    SceneWork_09441 *s = g_scene;
    s32 rem;
    float t;
    s32 i;

    rem = s->moveFrames;
    if (rem > 0) {
        rem--;
        s->moveFrames = rem;
    }

    t = (float)rem / 120.0f;
    for (i = 0; i < 3; i++) {
        float diff = s->center[i] - s->destination[i];
        pos[i] = s->destination[i] + curve_blend_5pt(diff, diff * 0.99f, diff * 0.9f, diff * 0.5f, 0.0f, t);
    }

    s->objects[0].trans.v.x = pos[0];
    s->objects[0].trans.v.z = pos[2];
}
