#include "scene.h"
#include "ovl_resident.h"

void slice_dice_afterimage_fade(void)
{
    TargetScene *w = D_01B09098;

    op_et_weapon_afterimage_fade(w->character);
    w->character = -1;
}
