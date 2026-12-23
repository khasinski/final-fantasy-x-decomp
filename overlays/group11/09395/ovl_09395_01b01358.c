#include "ffx/model_work.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
struct Chr;
extern struct Chr *g_reaper_chr;
extern void *g_reaper_mdc;
extern void *g_reaper_mdc_buf;

extern void *g_SgPacketPtr;
extern s32 Ch_SetCalcNorm(struct Chr *, s32);

void effect_chr_build_mdc_delhide(void)
{
    Ch_SetCalcNorm(g_reaper_chr, 1);
    op_mdc_size_get(g_reaper_chr, 2, 1);
    if (g_reaper_mdc == 0) {
        g_reaper_mdc = g_reaper_mdc_buf;
    }
    func_002DA610(0, 0);
    op_mdc_all_make_delhide(g_reaper_mdc, g_reaper_chr, 2, g_SgPacketPtr);
    g_glow_uv_offset_v = g_glow_uv_offset_u = 0;
    g_glow_uv_step_2 = g_glow_uv_step_1 = 0x1CCC8;
}
