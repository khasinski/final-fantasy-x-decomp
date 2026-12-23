#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad0[0xD34];
    int wD34;
} Work9435_09435_27e0;

extern Work9435_09435_27e0 *D_01B09248;

void slice_dice_afterimage_fade(void)
{
    Work9435_09435_27e0 *w = D_01B09248;

    op_et_weapon_afterimage_fade(w->wD34);
    w->wD34 = -1;
}
