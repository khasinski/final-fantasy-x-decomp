#include "ffx/model_work.h"
#include "common.h"

#include "ovl_resident.h"
extern void *D_01B0BD5C;

struct Chr;
extern struct Chr *effect_target_get_handle(int);
extern void effect_target_set_texture_base(int, int, int);

void diamond_dust_capture_shiva_mdc(void)
{
    struct Chr *h = effect_target_get_handle(-1);
    op_mdc_size_get(h, 2, 1);
    effect_target_set_texture_base(-1, 0x3C00, 0x2EE0);
    op_mdc_all_make_delhide(D_01B0BD5C, h, 2, Sg_PacketGetPtr());
    effect_target_set_texture_base(-1, -1, -1);
}
