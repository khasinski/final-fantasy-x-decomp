#include "trail_scene.h"

void reels_attack_volley_init(void) {
    TrailScene *work = D_01B0B398;
    BounceGroup *blk = &work->bounce;
    s32 cnt = 12;

    if (blk->mode != 0) {
        cnt = 1;
        effect_caster_weapon_hide();
    }
    blk->count = cnt;
    blk->delay = 0;
    blk->next = 0;
    blk->completed = 0;
}

void particle_fade_out_60f_tick(P8PObj *elem) {
    s32 t = elem->param.countdown - 1;
    s32 val;

    elem->param.countdown = t;
    val = (t << 12) / 60;
    elem->channels[3] = val;
    elem->channels[2] = val;
    elem->channels[1] = val;
    elem->channels[0] = val;
    if (t == 0) {
        elem->on_tick = 0;
    }
}
