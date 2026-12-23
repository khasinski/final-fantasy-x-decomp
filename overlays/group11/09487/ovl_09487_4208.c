#include "ovl_resident.h"
extern float D_01B00A80;

extern void reaper_reset_calc_norm(void);

int reaper_fade_close(void)
{
    reaper_reset_calc_norm();
    return 1;
}

int reaper_render_enable_init(void)
{
    yiRenderEnable(4);
    D_01B00A80 = 1.0f;
    return 1;
}
