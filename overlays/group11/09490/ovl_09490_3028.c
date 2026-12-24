#include "trail_scene.h"

void reels_attack_volley_init(void) {
    TrailScene *work = g_scene;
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
    s32 level;

    elem->param.countdown = t;
    level = (t << 12) / 60;
    elem->channels[3] = level;
    elem->channels[2] = level;
    elem->channels[1] = level;
    elem->channels[0] = level;
    if (t == 0) {
        elem->on_tick = 0;
    }
}
