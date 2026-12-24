#include "scene.h"

extern BahamutSummonWork *g_scene_work;

void bahamut_summon_back_color_lerp_start(void *a0, int a1);
void effect_get_saved_back_color(void *a0);
void effect_set_map_draw_group2(int a0);
void effect_task_free(P8Task *a0);
void effect_screen_fade_gray_start(void *a0, int a1, int a2, float a3, float a4);

void bahamut_summon_restore_bg_and_fade(void)
{
    BahamutSummonWork *w = g_scene_work;
    u8 buf[0x10];

    effect_get_saved_back_color(buf);
    bahamut_summon_back_color_lerp_start(buf, 0x14);
    effect_screen_fade_gray_start(w->grayFadeWork, 0x14, 0, 0.0f, 1.0f);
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
