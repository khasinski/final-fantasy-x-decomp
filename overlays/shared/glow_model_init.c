#include "ffx/model_work.h"
#include "common.h"
#include "shared/battle/resident_api.h"
#include "doom_scene_state.h"

extern void *g_reaper_chr;
extern void *g_reaper_mdc_buf;
extern void *g_SgPacketPtr;

struct Chr;

void doom_mdc_delhide_init(void) {
    op_mdc_size_get(g_reaper_chr, 2, 1);
    if (g_reaper_mdc == 0) {
        g_reaper_mdc = g_reaper_mdc_buf;
        op_mdc_all_make_delhide(g_reaper_mdc_buf, g_reaper_chr, 2, g_SgPacketPtr);
    }
    {
        s32 uv_step = 0x1CCC8;
        g_glow_uv_offset_v = g_glow_uv_offset_u = 0;
        g_glow_uv_step_2 = g_glow_uv_step_1 = uv_step;
    }
}
