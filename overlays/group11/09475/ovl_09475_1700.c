#include "triangle_scene.h"

extern s32 D_01B0A05C;
extern s32 D_01B0A03C;

extern void effect_target_get_pos(s32, void *, s32);
extern float effect_target_get_yaw(s32);

void kozuka_init_state(void) {
    TriangleScene *s = D_01B0A068;
    float y;

    effect_target_get_pos(-1, s->origin, 0);
    y = effect_target_get_yaw(-1);
    s->ready = 0;
    s->yaw = y;
    s->triangleTask = 0;
    s->modelTask = 0;
    D_01B0A03C = 1;
    D_01B0A05C = 1;
}
