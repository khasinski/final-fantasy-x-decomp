#include "shared/diamond_dust_scene.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

extern DiamondDustScene *g_scene_work;


void diamond_dust_gray_fade_in(void)
{
    effect_screen_fade_gray_start(&g_scene_work->darkenFade, 1.0f, 0.5f, 0x1E, 0);
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
}

void diamond_dust_get_hand_pos(void *a0)
{
    effect_target_get_bone_pos(-1, 0x8A, 0, a0);
}
