#include "common.h"

extern float D_01B00C7C;
extern float D_01B00C80;

extern void MsScreenOffset(float, float);
extern void effect_task_run_group(int);

int effect_run_camera_tasks(void)
{
    D_01B00C80 = 0.0f;
    D_01B00C7C = 0.0f;
    effect_task_run_group(1);
    MsScreenOffset(D_01B00C7C, D_01B00C80);
    return 0;
}
