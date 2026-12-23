#include "common.h"
#include "ovl_resident.h"
extern u8 D_01B01650[];
extern u8 D_01B01730[];
extern u8 D_01B00538[];
extern void *D_01B00408, *D_01B0040C, *D_01B00410, *D_01B0041C;
extern int D_01B00648;
extern void *g_pppPacketPtr;
extern int sceGsSetDefStoreImage(void *, short, short, short, short, short, short, short);
extern int sceGsExecStoreImage(void *, void *);
extern void op_oef2_tex_clut_cue_trans(int);
extern void timed_effect_ring_update(void *);
extern int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(void *, void *);

void title_vram_swap_draw_cb(void *arg0, void *arg1) {
    sceGsSetDefStoreImage(D_01B01650, 0x2E00, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecStoreImage(D_01B01650, D_01B0040C);
    sceGsSetDefStoreImage(D_01B01650 + 0x70, 0x3200, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecStoreImage(D_01B01650 + 0x70, D_01B00410);
    { int c = D_01B00648; if (c >= 302) {
        op_oef2_tex_clut_cue_multi(D_01B0041C, 0, 1000, 0x2000);
    } else {
        op_oef2_tex_clut_cue_multi(D_01B0041C, 0, 14, 0x2000);
    } }
    op_oef2_tex_clut_cue_trans(0x2000);
    op_oef2_tex_clut_ovl_trans(0x2000);
    op_oef2_tex_clut_ovl_clear(0x2000);
    op_zbuf_fill(0);
    g_pppPacketPtr = D_01B00408;
    timed_effect_ring_update(D_01B00538);
    sceGsSetDefLoadImage(D_01B01730, 0x2E00, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    func_002DA610(0, 0);
    sceGsExecLoadImage(D_01B01730, D_01B0040C);
    sceGsSetDefLoadImage(D_01B01730 + 0x60, 0x3200, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    func_002DA610(0, 0);
    sceGsExecLoadImage(D_01B01730 + 0x60, D_01B00410);
    func_002DA610(0, 0);
    D_01B00648++;
}
