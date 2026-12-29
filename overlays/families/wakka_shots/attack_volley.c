#include "shared/battle/overdrive/shot_scene_resources.h"

void reels_attack_volley_init(void) {
    TrailScene *scene = g_scene;
    BounceGroup *group = &scene->bounce;
    s32 cnt = 12;

    if (group->mode != 0) {
        cnt = 1;
        effect_caster_weapon_hide();
    }
    group->count = cnt;
    group->delay = 0;
    group->next = 0;
    group->completed = 0;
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
