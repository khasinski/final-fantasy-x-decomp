#include "reels_slot.h"

extern ReelStrip g_reel_strips[];
extern ReelStrip g_aurochs_reel_strips[];

void reels_slot_group_init(SlotMgr *work) {
    s32 idx = work->cur_idx;
    ReelGroup *slot = &work->groups[idx];
    Reel *e;
    ReelStrip *p;
    s32 val;
    s32 i;

    switch (work->reelSet[idx]) {
    case 0:
    default:
        p = g_reel_strips;
        val = 0x3000;
        break;
    case 1:
        p = g_reel_strips + 3;
        val = 0x3000;
        break;
    case 2:
        p = g_reel_strips + 6;
        val = 0x3000;
        break;
    case 3:
        p = g_aurochs_reel_strips;
        val = 0x3000;
        break;
    }

    e = slot->reels;
    for (i = 0; i < 3; i++, e++) {
        e->strip = p;
        e->pos = 0;
        e->target = 0;
        e->blink = 0;
        e->state = 0;
        p++;
    }

    slot->speed = val;
    slot->x = 0x200;
    slot->y = 0xA2;
    slot->timer = 0xF;
    slot->stopped = 0;
    slot->state = 0;
    slot->visible = 1;
}
