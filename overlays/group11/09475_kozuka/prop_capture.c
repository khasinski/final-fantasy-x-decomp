#include "ffx/model_work.h"
#include "knife_attachment.h"

#include "shared/battle/resident_api.h"
extern void *effect_target_get_handle(s32);
struct Chr;
extern int effect_target_set_calc_norm(s32, s32);

void kozuka_capture_props_mdc(void) {
    struct Chr *chr;

    chr = effect_target_get_handle(1);
    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_caster_prop_mdc, chr, 1, 0);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
    effect_target_set_calc_norm(1, 1);

    chr = effect_target_get_handle(2);
    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_embedded_knife_mdc, chr, 1, 0);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
}
