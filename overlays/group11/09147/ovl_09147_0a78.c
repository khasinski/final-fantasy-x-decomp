/* Shared 09147-family draw/camera callback (76 B). */

extern float g_ovl_f1;
extern float g_ovl_f2;

extern void effect_task_run_group(int);
extern void MsScreenOffset(float, float);

int effect_run_camera_tasks(void)
{
    g_ovl_f2 = 0.0f;
    g_ovl_f1 = 0.0f;
    effect_task_run_group(1);
    MsScreenOffset(g_ovl_f1, g_ovl_f2);
    return 0;
}
