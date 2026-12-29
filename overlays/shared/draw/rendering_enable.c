#include "shared/battle/resident_api.h"
extern float g_screen_color_scale;

int reaper_render_enable_init(void)
{
    yiRenderEnable(4);
    g_screen_color_scale = 1.0f;
    return 1;
}
