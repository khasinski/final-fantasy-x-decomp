#include "shared/target/target_list_scene.h"

void effect_task_run_group(int);

int effect_run_update_tasks(void)
{
    effect_task_run_group(1);
    return 0;
}

int effect_run_camera_tasks(void)
{
    effect_task_run_group(0);
    effect_task_run_group(2);
    return 0;
}

int effect_empty_callback_stub(int a)
{
    return 0;
}
