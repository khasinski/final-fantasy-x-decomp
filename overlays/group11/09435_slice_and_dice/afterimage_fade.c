#include "target_motion.h"
#include "shared/battle/resident_api.h"


void slice_dice_afterimage_fade(void)
{
    TargetScene *scene = g_scene_work;

    op_et_weapon_afterimage_fade(scene->afterimage);
    scene->afterimage = -1;
}
