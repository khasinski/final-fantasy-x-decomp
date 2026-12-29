#include "shared/battle/overdrive/reels_scene_work.h"

extern void effect_caster_weapon_hide(void);

void reels_attack_volley_init_selected(void) {
    ReelsScene *scene = g_scene;
    BounceGroup *group = &scene->bounce;
    s32 cnt;

    if (group->mode == 1) {
        effect_caster_weapon_hide();
    }
    group->delay = 0;
    group->next = 0;
    cnt = scene->current->count;
    group->completed = 0;
    group->count = cnt;
}
