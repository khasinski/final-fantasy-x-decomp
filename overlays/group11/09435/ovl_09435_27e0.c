#include "motion.h"
#include "ovl_resident.h"


void slice_dice_afterimage_fade(void)
{
    TargetScene *scene = D_01B09248;

    op_et_weapon_afterimage_fade(scene->afterimage);
    scene->afterimage = -1;
}
