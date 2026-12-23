#include "scene.h"
#include "ovl_resident.h"

extern void *effect_target_get_handle(int);
extern void effect_target_set_weight(int, int);

void slice_dice_set_target_weights(int);

void slice_dice_restore_target_weights(void)
{
    slice_dice_set_target_weights(1);
}

void slice_dice_set_target_weights(int a0)
{
    int i;

    for (i = 0; i < D_01B00678.count; i++) {
        effect_target_set_weight(i, a0);
    }
}

void slice_dice_afterimage_start(void)
{
    TargetScene *w = D_01B09098;

    w->character = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}
