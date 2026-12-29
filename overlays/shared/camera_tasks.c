/* Shared 09147-family draw/camera callback (76 B). */
#include "common.h"

extern float g_screen_offset_x;
extern float g_screen_offset_y;

extern void effect_task_run_group(u8);
extern void MsScreenOffset(float, float);

int effect_run_camera_tasks(void)
{
    g_screen_offset_y = 0.0f;
    g_screen_offset_x = 0.0f;
    effect_task_run_group(1);
    MsScreenOffset(g_screen_offset_x, g_screen_offset_y);
    return 0;
}
