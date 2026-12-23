#include "ovl_resident.h"
extern float D_01B00B80;

int reaper_render_enable_init(void)
{
    yiRenderEnable(4);
    D_01B00B80 = 1.0f;
    return 1;
}
