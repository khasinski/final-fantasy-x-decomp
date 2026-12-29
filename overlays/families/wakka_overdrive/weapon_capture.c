#include "ffx/model_work.h"
#include "shared/battle/overdrive/shot_scene_resources.h"

#include "shared/battle/resident_api.h"
extern struct Chr *effect_target_get_weapon_handle(s32, s32);

struct Chr *effect_caster_weapon_get_handle(void) {
    return effect_target_get_weapon_handle(-1, 0);
}

void blitz_weapon_build_mdc(void) {
    struct Chr *ch = effect_caster_weapon_get_handle();

    Ch_TextureSetImageBase(ch, -1, 0x3C00);
    Ch_TextureSetClutBase(ch, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_weapon_mdc, ch, 1, 0);
    Ch_TextureSetImageBase(ch, -1, -1);
    Ch_TextureSetClutBase(ch, -1, -1);
}
