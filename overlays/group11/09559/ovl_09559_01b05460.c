/* Overlay 09559: rank 387 actor circle placement (0x01B05460..0x01B05550). */
#include "scene_objects.h"
#include "ovl_globals.h"


void scene_actors_place_in_circle(SceneActor *a0, int a1, float *a2, u16 a3, u16 a4, float f12) {
    int i;
    if (a1 == 1) {
        a0->position.pos[0] = a2[0];
        a0->rotY = a4;
        a0->position.pos[1] = a2[1];
        a0->position.pos[2] = a2[2];
        a0->position.pos[3] = 1.0f;
        return;
    }
    for (i = 0; i < a1; i++, a0++) {
        u16 ang = a3 + (i * 0x10000) / a1;
        a0->rotY = ang + a4;
        a0->position.pos[0] = a2[0] + eff_sin_t[((u16)(ang + 0x4000)) >> 4] * f12;
        a0->position.pos[2] = a2[2] + eff_sin_t[ang >> 4] * f12;
        a0->position.pos[1] = a2[1];
        a0->position.pos[3] = 1.0f;
    }
}
