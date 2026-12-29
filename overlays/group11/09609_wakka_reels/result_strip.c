#include "common.h"
#include "ffx/oef2.h"
#include "shared/draw/packet/packet_state.h"
#include "slot_types.h"

extern ReelsSlot g_reels_slot;
extern Oef2Hdr g_tex_se_oef2_data;

extern s32 reels_slot_get_symbol(Reel *);
extern void effect_gs_set_test_always(void);
extern void effect_gs_restore_test(void);
extern void reels_slot_draw_reel(Reel *, s32, s32);

void reels_slot_draw_result_strip(ReelGroup *grp, s32 x, s32 y) {
    s32 i;
    s32 alpha;
    Reel *r;
    s32 sx = x;
    s32 sy = y << 4;

    if (grp->strip_fade_timer > 0) {
        grp->strip_fade_timer--;
    }

    {
        s32 d = 8;
        alpha = ((d - grp->strip_fade_timer) * 0x80) / d;
    }
    r = grp->reels;
    for (i = 0; i < 3; i++, r++) {
        s32 sym = reels_slot_get_symbol(r);
        reels_slot_draw_symbol(sym, sx, sy, 0x28, 0x19, 0x80, alpha);
        sx += 0x28;
    }

    reels_slot_draw_frame_border(x - 2, y - 2, 0x7C, 0x1D, 0x40, 0x20, alpha);
}

void reels_slot_draw(void *unused1, void *unused2) {
    ReelsSlot *slot = &g_reels_slot;
    ReelGroup *g;
    s32 i, j;

    for (i = 0xC; i < 0x17; i++) {
        op_oef2_texture_load(op_oef2_a_get(&g_tex_se_oef2_data, OEF2_TABLE_TEXTURES, i), 0);
        op_oef2_clut_load(op_oef2_a_get(&g_tex_se_oef2_data, OEF2_TABLE_CLUTS, i), 0);
    }

    effect_gs_set_test_always();

    g = slot->groups;
    for (i = 0; i < slot->count; i++, g++) {
        if (g->visible == 1) {
            Reel *r = g->reels;
            for (j = 0; j < 3; j++) {
                reels_slot_draw_reel(r++, g->reels_x + j * 0x3F, g->reels_y);
            }
        }
    }

    g = slot->groups;
    for (i = 0; i < slot->count - 1; i++) {
        if (i < slot->cur_idx) {
            reels_slot_draw_result_strip(g, 0x41 + i * 0x82, 0x4E);
        }
        g++;
    }

    effect_gs_restore_test();
}
