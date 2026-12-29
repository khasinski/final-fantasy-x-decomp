#include "common.h"
#include "shared/target/effect_targets.h"

extern float g_screen_color_scale;
extern s32 g_tt_scene;


int doom_screen_darken_update(void)
{
    float v[4];
    int c[4];
    float a;

    if (g_tt_scene >= 176) {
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
    c[0] = 0x80;
    c[1] = 0x80;
    c[2] = 0x80;
    c[3] = 0x80;
    v[0] = a;
    v[1] = a;
    v[2] = a;
    v[3] = a;
    yiSetColorScale(v);
    yiSetColorOffset(c);
    return 1;
}
