#include "scene.h"

void effect_task_run_group(int);

int func_01B00890(void)
{
    effect_task_run_group(1);
    return 0;
}

int func_01B008B0(void)
{
    effect_task_run_group(0);
    effect_task_run_group(2);
    return 0;
}

int func_01B008D8(int a)
{
    return 0;
}
