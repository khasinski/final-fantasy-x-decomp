#include "ffx/model_work.h"
#include "common.h"

#include "shared/battle/resident_api.h"
extern void *g_caster_mdc;

struct Chr;
extern struct Chr *effect_target_get_handle(int);

void effect_build_target_mdc_vram_3c00(void)
{
    struct Chr *chr = effect_target_get_handle(-1);

    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_caster_mdc, chr, 1, 0);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
}
