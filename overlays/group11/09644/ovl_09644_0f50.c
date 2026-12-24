#include "common.h"

extern float g_screen_offset_x;
extern float g_screen_offset_y;

extern void MsScreenOffset(float, float);
extern void effect_task_run_group(int);

int effect_run_camera_tasks(void)
{
    g_screen_offset_y = 0.0f;
    g_screen_offset_x = 0.0f;
    effect_task_run_group(1);
    MsScreenOffset(g_screen_offset_x, g_screen_offset_y);
    return 0;
}
