#include "common.h"

#include "shared/battle/resident_api.h"
#include "scene_globals.h"
extern u8 g_scan_reticle_tt_scene[];
extern u8 g_scan_ring_part_tt_scene[];
extern u8 g_scan_blur_tt_scene[];

extern int timed_effect_ring_update(void *);
extern void op_oef2_tex_clut_cue_trans(int);

void scan_before_wot_draw_cb(void *first, void *second) {
    g_pppPacketPtr = g_ppp_packet_buf;
    sceGsSyncPath(0, 0);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
    timed_effect_ring_update(g_scan_blur_tt_scene);
    if (g_blur_alpha == 1.0f) {
        op_zbuf_fill(0);
        op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
        op_oef2_tex_clut_cue_trans(0x2000);
        op_oef2_tex_clut_ovl_trans(0x2000);
        op_oef2_tex_clut_ovl_clear(0x2000);
        timed_effect_ring_update(g_scan_ring_part_tt_scene);
        timed_effect_ring_update(g_scan_reticle_tt_scene);
        timed_effect_ring_update(g_scan_libra_tt_scene);
    }
}
