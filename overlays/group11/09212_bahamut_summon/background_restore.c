#include "bahamut_summon_scene.h"
#include "shared/battle/effect_api.h"

extern BahamutSummonWork *g_scene_work;

void effect_get_saved_back_color(void *color);

void bahamut_summon_restore_bg_and_fade(void)
{
    BahamutSummonWork *w = g_scene_work;
    u8 buf[0x10];

    effect_get_saved_back_color(buf);
    bahamut_summon_back_color_lerp_start(buf, 0x14);
    effect_screen_fade_gray_start(w->grayFadeWork, 0.0f, 1.0f, 0x14, 0);
    effect_set_map_draw_group2(0);
}

void bahamut_summon_stop_aux_task(void)
{
    BahamutSummonWork *w = g_scene_work;

    if (w->auxTask != 0) {
        effect_task_free(w->auxTask);
        w->auxTask = 0;
    }
}
