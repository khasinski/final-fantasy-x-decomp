#include "shared/battle/resident_api.h"
extern float g_screen_brightness;

extern void reaper_reset_calc_norm(void);

int reaper_fade_close(void)
{
    reaper_reset_calc_norm();
    return 1;
}

int reaper_render_enable_init(void)
{
    yiRenderEnable(4);
    g_screen_brightness = 1.0f;
    return 1;
}
