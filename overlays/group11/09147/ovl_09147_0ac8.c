/* Shared 09147-family update callback (40 B). */

extern void effect_task_run_group(int);

int effect_run_update_tasks(void)
{
    effect_task_run_group(0);
    effect_task_run_group(2);
    return 0;
}
