#include "ffx/model_work.h"
#include "common.h"

#include "ovl_resident.h"
extern void *g_shiva_mdc;
extern void *g_prop_mdc;

struct Chr;
extern struct Chr *effect_target_get_handle(int);

void shiva_summon_capture_shiva_mdc(void)
{
    struct Chr *h = effect_target_get_handle(-1);
    Ch_TextureSetImageBase(h, -1, 0x3C00);
    Ch_TextureSetClutBase(h, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_shiva_mdc, h, 1, 0);
}

void shiva_summon_capture_prop_mdc(void)
{
    struct Chr *h = effect_target_get_handle(1);
    Ch_TextureSetImageBase(h, -1, 0x3C00);
    Ch_TextureSetClutBase(h, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_prop_mdc, h, 1, 0);
}
