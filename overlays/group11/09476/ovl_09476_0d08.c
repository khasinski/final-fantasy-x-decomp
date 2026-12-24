#include "wakizashi.h"

extern int g_target_count;
extern int g_caster_motion_seq_done;

extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);

void wakizashi_init_state(void)
{
    float caster_pos[4];
    float target_pos[4];
    float angles[4];
    int multipleTargets;
    WakizashiScene *scene;

    if (g_target_count == 1) {
        multipleTargets = 0;
    } else {
        multipleTargets = 1;
    }
    scene = g_scene;

    effect_target_get_pos(-1, caster_pos, 0);
    effect_target_get_pos(0, target_pos, 0);
    vec3_dir_to_pitch_yaw(angles, caster_pos, target_pos);
    effect_target_get_pos(-1, scene->casterPosition.f, 0);
    scene->casterYaw = effect_target_get_yaw(-1);
    scene->multipleTargets = multipleTargets;
    scene->scriptDone = 0;
    g_caster_motion_seq_done = 1;
}
