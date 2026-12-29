#include "common.h"

#include "shared/battle/resident_api.h"
extern s32 g_no_target_dies;
extern float g_screen_color_scale;
extern s32 g_flash_frames;
extern s32 g_tt_scene;

int mega_death_screen_tint_update(void)
{
    float v[4];
    int c[4];
    float a;

    if (g_flash_frames > 0 || (g_no_target_dies != 0 && g_tt_scene >= 221)) {
        g_screen_color_scale += 0.01f;
        g_screen_color_scale = (g_screen_color_scale < 0.80000004f) ? 0.80000004f : ((g_screen_color_scale > 1.0f) ? 1.0f : g_screen_color_scale);
        if (g_screen_color_scale == 1.0f) {
            return 0;
        }
    } else {
        g_screen_color_scale -= 0.013333333f;
        g_screen_color_scale = (g_screen_color_scale < 0.80000004f) ? 0.80000004f : ((g_screen_color_scale > 1.0f) ? 1.0f : g_screen_color_scale);
    }
    a = g_screen_color_scale;
#ifdef FFX_EFFECT_JP
    v[0] = a;
    v[1] = a;
    v[2] = a;
    v[3] = a;
    c[1] = 0x80;
    c[2] = 0x80;
    c[3] = 0x80;
#else
    c[1] = 0x80;
    c[2] = 0x80;
    c[3] = 0x80;
    v[0] = a;
    v[1] = a;
    v[2] = a;
    v[3] = a;
#endif
    c[0] = (int)((1.0f - a) * 128.0f + 128.0f);
    yiSetColorScale(v);
    yiSetColorOffset(c);
    return 1;
}
