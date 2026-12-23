#include "common.h"
#include "ovl_resident.h"

typedef struct {
    int w0;
    int count;
} List9435_09435_1030;

typedef struct {
    u8 pad0[0xD34];
    int wD34;
} Work9435_09435_1030;

extern List9435_09435_1030 D_01B00718;
extern Work9435_09435_1030 *D_01B09248;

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

    for (i = 0; i < D_01B00718.count; i++) {
        effect_target_set_weight(i, a0);
    }
}

void slice_dice_afterimage_start(void)
{
    Work9435_09435_1030 *w = D_01B09248;

    w->wD34 = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}
