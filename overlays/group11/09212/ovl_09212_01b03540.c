#include "common.h"

typedef struct Ovl09212Work_09212_01b03540 {
    u8 pad00[0xCE0];
    u8 bCE0[0x24E4];
    int w31C4;
} Ovl09212Work_09212_01b03540;

extern Ovl09212Work_09212_01b03540 *g_scene_work;

void bahamut_summon_back_color_lerp_start(void *a0, int a1);
void effect_get_saved_back_color(void *a0);
void effect_set_map_draw_group2(int a0);
void effect_task_free(int a0);
void effect_screen_fade_gray_start(void *a0, int a1, int a2, float a3, float a4);

void bahamut_summon_restore_bg_and_fade(void)
{
    Ovl09212Work_09212_01b03540 *w = g_scene_work;
    u8 buf[0x10];

    effect_get_saved_back_color(buf);
    bahamut_summon_back_color_lerp_start(buf, 0x14);
    effect_screen_fade_gray_start(w->bCE0, 0x14, 0, 0.0f, 1.0f);
    effect_set_map_draw_group2(0);
}

void bahamut_summon_stop_aux_task(void)
{
    Ovl09212Work_09212_01b03540 *w = g_scene_work;

    if (w->w31C4 != 0) {
        effect_task_free(w->w31C4);
        w->w31C4 = 0;
    }
}
