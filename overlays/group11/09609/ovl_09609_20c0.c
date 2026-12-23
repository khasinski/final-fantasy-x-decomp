#include "common.h"
#include "ffx/op_timed.h"
#include "externs.h"

typedef struct {
    u8 pad0[0x74];
    s32 unk74;
    u8 pad78[4];
} Unk20C0Item;

typedef struct {
    Unk20C0Item items[4];
    s32 unk1F0;
    u8 pad1F4[0xC];
    s32 unk200;
    s32 unk204;
    s32 unk208;
} Unk20C0Work;

extern s32 g_reel_set_by_kind[];
extern void reels_slot_draw(void *arg0, void *arg1);
extern s32 g_effect_id;
extern Unk20C0Work g_reels_slot;

extern int MsGetChrReelKind(int id);

void reels_slot_start(void) {
    Unk20C0Work *w = &g_reels_slot;
    Unk20C0Item *it;
    s32 idx;
    s32 i;

    effect_target_get_chr_id(-1);
    idx = MsGetChrReelKind(g_effect_id);
    w->unk204 = 1;
    w->unk1F0 = g_reel_set_by_kind[idx];
    w->unk200 = 0;
    w->unk208 = 0;
    it = w->items;
    for (i = 0; i < w->unk204; i++, it++) {
        it->unk74 = 0;
    }
    g_reels_draw_hook_id = op_func_after_ot3d_set(reels_slot_draw, 0, 0, 0);
}
