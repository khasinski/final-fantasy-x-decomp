#include "scene.h"
#include "shared/battle/resident_api.h"

extern s32 g_center_on_first_target_scenes[];

extern float effect_target_get_yaw(s32);
extern void effect_get_enemies_center_pos(void *);
extern void effect_overdrive_slot_reset(void);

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
    s->targetYaw = v[1];
    s->turnFrames = 0x10;
    s->characterKey = -1;
    s->ready = 0;
    g_caster_motion_seq.done = 1;
    effect_overdrive_slot_reset();
}
