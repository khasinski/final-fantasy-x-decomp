#include "ffx/model_work.h"
#include "trail_scene.h"

#include "ovl_resident.h"
extern struct Chr *effect_target_get_weapon_handle(s32, s32);

struct Chr *func_01B03CD8(void) {
    return effect_target_get_weapon_handle(-1, 0);
}

void func_01B03CF8(void) {
    struct Chr *ch = func_01B03CD8();

    Ch_TextureSetImageBase(ch, -1, 0x3C00);
    Ch_TextureSetClutBase(ch, -1, 0x2EE0);
    op_mdc_all_make_delhide(D_01B0B39C, ch, 1, 0);
    Ch_TextureSetImageBase(ch, -1, -1);
    Ch_TextureSetClutBase(ch, -1, -1);
}
