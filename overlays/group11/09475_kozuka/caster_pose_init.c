#include "knife_attachment.h"

extern s32 g_caster_prop_motion_seq_done;
extern s32 g_caster_motion_seq_done;

extern void effect_target_get_pos(s32, void *, s32);
extern float effect_target_get_yaw(s32);

void kozuka_init_state(void) {
    TriangleScene *scene = g_scene;
    float yaw;

    effect_target_get_pos(-1, scene->origin, 0);
    yaw = effect_target_get_yaw(-1);
    scene->ready = 0;
    scene->yaw = yaw;
    scene->triangleTask = 0;
    scene->modelTask = 0;
    g_caster_motion_seq_done = 1;
    g_caster_prop_motion_seq_done = 1;
}
