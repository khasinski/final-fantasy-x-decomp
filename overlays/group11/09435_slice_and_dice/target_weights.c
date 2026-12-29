#include "target_motion.h"
#include "shared/battle/resident_api.h"


extern void *effect_target_get_handle(int);
extern void effect_target_set_weight(int, int);

void slice_dice_set_target_weights(int);

void slice_dice_restore_target_weights(void)
{
    slice_dice_set_target_weights(1);
}

void slice_dice_set_target_weights(int weight)
{
    int i;

    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_weight(i, weight);
    }
}

void slice_dice_afterimage_start(void)
{
    TargetScene *scene = g_scene_work;

    scene->afterimage = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}
