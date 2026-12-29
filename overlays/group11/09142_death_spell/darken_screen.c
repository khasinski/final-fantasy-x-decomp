#include "common.h"
#include "shared/target/effect_targets.h"

extern s32 g_target_dies;
extern float g_screen_color_scale;
extern s32 g_target_dies_tt_scene;
extern s32 g_target_survives_tt_scene;


int death_screen_darken_update(void)
{
    float v[4];
    int c[4];
    float a;
    int cond = 0;

    if (g_target_dies != 0) {
        if (g_target_dies_tt_scene >= 176) {
            cond = 1;
        }
    } else {
        if (g_target_survives_tt_scene >= 81) {
            cond = 1;
        }
    }
    if (cond != 0) {
        g_screen_color_scale += 0.035000002f;
        g_screen_color_scale = (g_screen_color_scale < 0.30000001192092896f) ? 0.30000001192092896f : ((g_screen_color_scale > 1.0f) ? 1.0f : g_screen_color_scale);
        if (g_screen_color_scale == 1.0f) {
            return 0;
        }
    } else {
        g_screen_color_scale -= 0.046666666865348816f;
        g_screen_color_scale = (g_screen_color_scale < 0.30000001192092896f) ? 0.30000001192092896f : ((g_screen_color_scale > 1.0f) ? 1.0f : g_screen_color_scale);
    }
    a = g_screen_color_scale;
#ifdef FFX_EFFECT_JP
    v[0] = a;
    v[1] = a;
    v[2] = a;
    v[3] = a;
#endif
    c[0] = 0x80;
    c[1] = 0x80;
    c[2] = 0x80;
    c[3] = 0x80;
#ifndef FFX_EFFECT_JP
    v[0] = a;
    v[1] = a;
    v[2] = a;
    v[3] = a;
#endif
    yiSetColorScale(v);
    yiSetColorOffset(c);
    return 1;
}
