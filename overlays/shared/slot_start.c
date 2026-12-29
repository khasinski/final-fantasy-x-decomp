#include "common.h"
#include "ffx/op_timed.h"
#include "shared/draw/packet/packet_state.h"
#include "slot_types.h"

extern s32 g_reel_set_by_kind[];
extern void reels_slot_draw(void *unused1, void *unused2);
extern s32 g_effect_id;
extern ReelsSlot g_reels_slot;

extern int MsGetChrReelKind(int id);

void reels_slot_start(void) {
    ReelsSlot *slot = &g_reels_slot;
    ReelGroup *group;
    s32 kind;
    s32 i;

    effect_target_get_chr_id(-1);
    kind = MsGetChrReelKind(g_effect_id);
    slot->count = 1;
    slot->reel_sets[0] = g_reel_set_by_kind[kind];
    slot->cur_idx = 0;
    slot->state = 0;
    group = slot->groups;
    for (i = 0; i < slot->count; i++, group++) {
        group->visible = 0;
    }
    g_reels_draw_hook_id = op_func_after_ot3d_set(reels_slot_draw, 0, 0, 0);
}
