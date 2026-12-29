#include "ffx/model_work.h"
#include "triangle_selection.h"

#include "shared/battle/resident_api.h"
extern void *effect_target_get_handle(int);

void kozuka_capture_target_mdc(void)
{
    struct Chr *chr = effect_target_get_handle(0);

    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_target_mdc, chr, 1, 0);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
}

#define SHARED_FN tri_calc_normal
#include "shared/math/triangle_normal.inc.c"
#undef SHARED_FN
