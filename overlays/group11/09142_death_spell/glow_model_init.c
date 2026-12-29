#include "ffx/model_work.h"
#include "common.h"

#include "shared/battle/resident_api.h"
#include "families/death_magic/reaper_scene_globals.h"
struct Chr;
extern struct Chr *g_reaper_chr;
extern void *g_reaper_mdc;
extern void *g_reaper_mdc_buf;
extern u8 g_glow_draw_req[];

extern void *g_SgPacketPtr;

void death_mdc_delhide_init(void)
{
    op_mdc_size_get(g_reaper_chr, 2, 1);
    if (g_reaper_mdc == 0) {
        g_reaper_mdc = g_reaper_mdc_buf;
        op_mdc_all_make_delhide(g_reaper_mdc, g_reaper_chr, 2, g_SgPacketPtr);
    }
    memset(g_glow_draw_req, 0, 0x70);
    g_glow_uv_offset_v = g_glow_uv_offset_u = 0;
    g_glow_uv_step_2 = g_glow_uv_step_1 = 0x1CCC8;
}
