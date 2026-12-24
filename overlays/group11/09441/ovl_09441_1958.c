#include "scene.h"
#include "ovl_resident.h"

extern s32 g_center_on_first_target_scenes[];

extern float effect_target_get_yaw(s32);
extern void effect_get_enemies_center_pos(void *);
extern void effect_overdrive_slot_reset(P8Motion *);

void tornado_init_state(void) {
    float v[4];
    SceneWork_09441 *s = g_scene;
    s32 id;
    s32 *p;
    s32 res;
    s32 idx;

    effect_target_get_pos(-1, s->origin, 0);
    s->initialYaw = effect_target_get_yaw(-1);
    id = MsGetBattleScene();
    res = -1;
    p = g_center_on_first_target_scenes;
    idx = 0;
    while (*p != -1) {
        if (*p == id) {
            res = idx;
            break;
        }
        p++;
        idx++;
    }
    if (res < 0) {
        effect_get_enemies_center_pos(s->center);
    } else {
        effect_target_get_pos(0, s->center, 4);
    }
    s->center[1] = s->origin[1];
    vec3_dir_to_pitch_yaw(v, s->origin, s->center);
    {
        /* DEBT(ORDER): Read yaw before initializing the scene counters. */
        float y = *(volatile float *)&v[1];
        /* DEBT(ORDER): Preserve the three state stores before the yaw update. */
        volatile SceneWork_09441 *state = s;
        state->turnFrames = 0x10;
        state->characterKey = -1;
        state->ready = 0;
        {
            /* DEBT(REG): Pass the state pointer in $4 while storing the target yaw. */
            register P8Motion *q __asm__("$4") = &g_caster_motion_seq;
            s->targetYaw = y;
            q->done = 1;
            effect_overdrive_slot_reset(q);
        }
    }
}
