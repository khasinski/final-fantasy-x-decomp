#include "ffx/model_work.h"
#include "triangle_scene.h"

#include "ovl_resident.h"
extern void *effect_target_get_handle(s32);
struct Chr;
extern void func_01B04A98(s32, s32);

void func_01B017C8(void) {
    struct Chr *p;

    p = effect_target_get_handle(1);
    Ch_TextureSetImageBase(p, -1, 0x3C00);
    Ch_TextureSetClutBase(p, -1, 0x2EE0);
    op_mdc_all_make_delhide(D_01B0A074, p, 1, 0);
    Ch_TextureSetImageBase(p, -1, -1);
    Ch_TextureSetClutBase(p, -1, -1);
    func_01B04A98(1, 1);

    p = effect_target_get_handle(2);
    Ch_TextureSetImageBase(p, -1, 0x3C00);
    Ch_TextureSetClutBase(p, -1, 0x2EE0);
    op_mdc_all_make_delhide(D_01B0A078, p, 1, 0);
    Ch_TextureSetImageBase(p, -1, -1);
    Ch_TextureSetClutBase(p, -1, -1);
}
