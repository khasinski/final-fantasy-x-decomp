#include "ffx/model_work.h"
#include "common.h"

#include "shared/battle/resident_api.h"
extern void *g_blade_mdc;

struct Chr;
extern struct Chr *effect_target_get_handle(int);
extern void effect_target_set_calc_norm(int, int);

void zanmato_capture_blade_mdc(void)
{
    struct Chr *chr = effect_target_get_handle(0);
    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_blade_mdc, chr, 1, 0);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
    effect_target_set_calc_norm(0, 1);
}
