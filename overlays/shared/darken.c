#include "common.h"
#include "shared/target/effect_targets.h"

extern float g_screen_brightness;
extern int g_hits_done;


int death_fury_screen_darken_step(void)
{
    float v[4];
    int c[4];
    float a;

    if (g_hits_done != 0) {
        g_screen_brightness += 0.035000002f;
        g_screen_brightness = (g_screen_brightness < 0.30000001192092896f) ? 0.30000001192092896f : ((g_screen_brightness > 1.0f) ? 1.0f : g_screen_brightness);
        if (g_screen_brightness == 1.0f) {
            return 0;
        }
    } else {
        g_screen_brightness -= 0.046666666865348816f;
        g_screen_brightness = (g_screen_brightness < 0.30000001192092896f) ? 0.30000001192092896f : ((g_screen_brightness > 1.0f) ? 1.0f : g_screen_brightness);
    }
    a = g_screen_brightness;
#ifdef FFX_EFFECT_JP
    v[0] = a;
    v[1] = a;
    v[2] = a;
    v[3] = a;
    c[0] = 0x80;
    c[1] = 0x80;
    c[2] = 0x80;
    c[3] = 0x80;
#else
    c[0] = 0x80;
    c[1] = 0x80;
    c[2] = 0x80;
    c[3] = 0x80;
    v[0] = a;
    v[1] = a;
    v[2] = a;
    v[3] = a;
#endif
    yiSetColorScale(v);
    yiSetColorOffset(c);
    return 1;
}
