#include "ffx/model_work.h"
#include "common.h"

extern void *g_caster_mdc;

struct Chr;
extern void *effect_target_get_handle(int);
extern void effect_target_set_texture_base(int, int, int);

void blender_build_caster_mdc(void)
{
    void *p = effect_target_get_handle(-1);

    effect_target_set_texture_base(-1, 0x3C00, 0x2EE0);
    op_mdc_all_make_delhide(g_caster_mdc, p, 1, 0);
    effect_target_set_texture_base(-1, -1, -1);
}
