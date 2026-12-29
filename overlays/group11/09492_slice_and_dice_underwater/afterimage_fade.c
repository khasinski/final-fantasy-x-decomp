#include "scene.h"
#include "shared/battle/resident_api.h"

void slice_dice_afterimage_fade(void)
{
    TargetScene *scene = g_scene;

    op_et_weapon_afterimage_fade(scene->afterimage);
    scene->afterimage = -1;
}
