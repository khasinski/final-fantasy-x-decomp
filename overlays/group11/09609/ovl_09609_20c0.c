#include "common.h"
#include "ffx/op_timed.h"
#include "externs.h"
#include "reels_slot.h"

extern s32 g_reel_set_by_kind[];
extern void reels_slot_draw(void *arg0, void *arg1);
extern s32 g_effect_id;
extern SlotMgr g_reels_slot;

extern int MsGetChrReelKind(int id);

void reels_slot_start(void) {
    SlotMgr *w = &g_reels_slot;
    ReelGroup *it;
    s32 idx;
    s32 i;

    effect_target_get_chr_id(-1);
    idx = MsGetChrReelKind(g_effect_id);
    w->count = 1;
    w->reelSet[0] = g_reel_set_by_kind[idx];
    w->cur_idx = 0;
    w->state = 0;
    it = w->groups;
    for (i = 0; i < w->count; i++, it++) {
        it->visible = 0;
    }
    g_reels_draw_hook_id = op_func_after_ot3d_set(reels_slot_draw, 0, 0, 0);
}
