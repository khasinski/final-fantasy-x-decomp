#include "scene.h"

extern void effect_caster_weapon_hide(void);

void reels_attack_volley_init_selected(void) {
    FlightScene *work = D_01B0DF78;
    BounceGroup *blk = &work->bounce;
    s32 cnt;

    if (blk->mode == 1) {
        effect_caster_weapon_hide();
    }
    blk->delay = 0;
    blk->next = 0;
    cnt = work->current->count;
    blk->completed = 0;
    blk->count = cnt;
}
