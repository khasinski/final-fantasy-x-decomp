#include "common.h"
#include "shared/battle/resident_api.h"
extern u8 g_vram_store_images[];
extern u8 g_vram_load_images[];
extern u8 g_tt_scene[];
extern void *g_ppp_packet_buf, *g_vram_backup_1, *g_vram_backup_2, *g_effect_oef2;
extern int g_title_draw_frame;
extern void *g_pppPacketPtr;
extern int sceGsSetDefStoreImage(void *, short, short, short, short, short, short, short);
extern int sceGsExecStoreImage(void *, void *);
extern void op_oef2_tex_clut_cue_trans(int);
extern int timed_effect_ring_update(void *);
extern int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(void *, void *);

void title_vram_swap_draw_cb(void *first, void *second) {
    sceGsSetDefStoreImage(g_vram_store_images, 0x2E00, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecStoreImage(g_vram_store_images, g_vram_backup_1);
    sceGsSetDefStoreImage(g_vram_store_images + 0x70, 0x3200, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecStoreImage(g_vram_store_images + 0x70, g_vram_backup_2);
#ifdef FFX_EFFECT_EARLY_TITLE
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
#else
    { int c = g_title_draw_frame; if (c >= 302) {
        op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    } else {
        op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 14, 0x2000);
    } }
#endif
    op_oef2_tex_clut_cue_trans(0x2000);
    op_oef2_tex_clut_ovl_trans(0x2000);
    op_oef2_tex_clut_ovl_clear(0x2000);
    op_zbuf_fill(0);
    g_pppPacketPtr = g_ppp_packet_buf;
    timed_effect_ring_update(g_tt_scene);
    sceGsSetDefLoadImage(g_vram_load_images, 0x2E00, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
#ifndef FFX_EFFECT_EARLY_TITLE
    sceGsSyncPath(0, 0);
#endif
    sceGsExecLoadImage(g_vram_load_images, g_vram_backup_1);
    sceGsSetDefLoadImage(g_vram_load_images + 0x60, 0x3200, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
#ifndef FFX_EFFECT_EARLY_TITLE
    sceGsSyncPath(0, 0);
#endif
    sceGsExecLoadImage(g_vram_load_images + 0x60, g_vram_backup_2);
#ifndef FFX_EFFECT_EARLY_TITLE
    sceGsSyncPath(0, 0);
    g_title_draw_frame++;
#endif
}
