#include "triangle_scene.h"

extern s32 g_caster_prop_motion_seq_done;
extern s32 g_caster_motion_seq_done;

extern void effect_target_get_pos(s32, void *, s32);
extern float effect_target_get_yaw(s32);

void kozuka_init_state(void) {
    TriangleScene *s = g_scene;
    float y;

    effect_target_get_pos(-1, s->origin, 0);
    y = effect_target_get_yaw(-1);
    s->ready = 0;
    s->yaw = y;
    s->triangleTask = 0;
    s->modelTask = 0;
    g_caster_motion_seq_done = 1;
    g_caster_prop_motion_seq_done = 1;
}
