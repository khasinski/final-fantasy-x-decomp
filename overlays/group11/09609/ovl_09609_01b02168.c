#include "reels_slot.h"

extern ReelStrip g_reel_strips[3][3];
extern ReelStrip g_aurochs_reel_strips[3];

void reels_slot_group_init(ReelsSlot *slot) {
    s32 idx = slot->current;
    ReelGroup *group = &slot->groups[idx];
    Reel *r;
    ReelStrip *strip;
    s32 speed;
    s32 i;

    switch (slot->reelSets[idx]) {
    case 0:
    default:
        strip = g_reel_strips[0];
        speed = 0x3000;
        break;
    case 1:
        strip = g_reel_strips[1];
        speed = 0x3000;
        break;
    case 2:
        strip = g_reel_strips[2];
        speed = 0x3000;
        break;
    case 3:
        strip = g_aurochs_reel_strips;
        speed = 0x3000;
        break;
    }

    r = group->reels;
    for (i = 0; i < 3; i++, r++) {
        r->strip = strip;
        r->pos = 0;
        r->target = 0;
        r->blink = 0;
        r->state = 0;
        strip++;
    }

    group->spinSpeed = speed;
    group->x = 0x200;
    group->y = 0xA2;
    group->timer = 0xF;
    group->nextStop = 0;
    group->state = 0;
    group->visible = 1;
}
