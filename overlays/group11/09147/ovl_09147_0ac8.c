/* Shared 09147-family update callback (40 B). */

extern void effect_task_run_group(int);

int ovl_09147_0ac8(void)
{
    effect_task_run_group(0);
    effect_task_run_group(2);
    return 0;
}
