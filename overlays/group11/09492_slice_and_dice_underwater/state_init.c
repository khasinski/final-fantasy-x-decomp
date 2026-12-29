#include "scene.h"
#include "shared/battle/resident_api.h"

extern int g_dash_waypoint_scenes[];
extern int g_dash_waypoint_target_models[];

extern int effect_target_get_model_id(int);
extern void slice_dice_set_target_weights(int);

void slice_dice_uw_init_state(void)
{
    TargetScene *scene = g_scene;
    TargetMotion_09492 *motion = &scene->motion;
    int index;

    effect_target_get_pos(-1, scene->origin, 0);
    scene->yaw = effect_target_get_yaw(-1);

    index = -1;
    {
        int id = MsGetBattleScene();
        int i = 0;
        int *entry = g_dash_waypoint_scenes;
        for (; *entry != -1; entry++, i++) {
            if (*entry == id) {
                index = i;
                break;
            }
        }
    }
    motion->preset = index;
    if (index == -1) {
        int id = effect_target_get_model_id(0);
        int i = 0;
        int *entry = g_dash_waypoint_target_models;
        for (; *entry != -1; entry++, i++) {
            if (*entry == id) {
                index = i;
                break;
            }
        }
        if (index != -1) {
            motion->alternate = index;
            motion->preset = -2;
        }
    }

    motion->limitRadius = 0;
    motion->alternateSide = 0;
    slice_dice_set_target_weights(-1);
    scene->afterimage = -1;
    scene->done = 0;
    g_motion_seq.done = 1;
}
