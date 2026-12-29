#include "target_motion.h"
#include "shared/battle/resident_api.h"

extern int g_dash_waypoint_scenes[];
extern int g_small_arena_scenes[];
extern int g_dash_waypoint_target_models[];

extern int effect_target_get_model_id(int);
extern void slice_dice_set_target_weights(int);

void slice_dice_init_state(void)
{
    float center[4];
    TargetScene *scene = g_scene_work;
    TargetMotion_09435 *motion = &scene->motion;
    int id;
    int index;
    float radius;

    effect_target_get_pos(-1, scene->origin, 0);
    scene->yaw = effect_target_get_yaw(-1);
    id = MsGetBattleScene();
    index = -1;
    {
        int *entry = g_dash_waypoint_scenes;
        int i = 0;

        for (; *entry != -1; entry++, i++) {
            if (*entry == id) {
                index = i;
                break;
            }
        }
    }
    motion->preset = index;
    radius = 100.0f;
    if (index == -1 && id != 0x02050000) {
        int *list;
        int model;

        for (list = g_small_arena_scenes; *list != -1; list++) {
            if (*list == id) {
                radius = 50.0f;
                break;
            }
        }
        model = effect_target_get_model_id(0);
        index = -1;
        {
            int i = 0;
            int *entry = g_dash_waypoint_target_models;

            for (; *entry != -1; entry++, i++) {
                if (*entry == model) {
                    index = i;
                    break;
                }
            }
        }
        if (index != -1) {
            motion->alternate = index;
            motion->preset = -2;
        }
        motion->limitRadius = 1;
    } else {
        motion->limitRadius = 0;
    }

    motion->radius = radius;
    effect_get_map_center(center);
    if (vec3_distance_xz(center, scene->origin) > motion->radius) {
        motion->limitRadius = 0;
    }
    motion->alternateSide = 0;
    slice_dice_set_target_weights(-1);
    scene->afterimage = -1;
    scene->done = 0;
    g_caster_motion_seq.done = 1;
}
