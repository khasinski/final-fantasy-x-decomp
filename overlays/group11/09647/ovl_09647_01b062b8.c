#include "common.h"

extern u8 g_camera_task[];
extern u8 energy_ray_short_camera_task[];
extern u8 g_precam_task_tag[];
extern u8 g_screen_blur[];
extern u8 g_effect_root[];
extern u8 g_bg_light[];
extern u8 g_precam_effect_root[];
extern int g_step;
extern int g_bg_light_restore_pending;

extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void EgdBlur_init(void *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);

void energy_ray_short_camera_start(void)
{
    void *msg[3];

    msg[0] = g_camera_task;
    msg[1] = energy_ray_short_camera_task;
    msg[2] = 0;
    EgoTask_init(msg);

    msg[0] = g_precam_task_tag;
    msg[1] = g_camera_task;
    EgoTaskTag_push_back(msg);

    msg[0] = g_screen_blur;
    msg[1] = g_effect_root;
    g_step = 0;
    EgdBlur_init(msg);

    g_screen_blur[0x1C] = 1;
    g_bg_light_restore_pending = 1;
    msg[0] = g_bg_light;
    msg[1] = g_precam_effect_root;
    EgoBgVal_init(msg);

    *(float *)(g_bg_light + 0x6C) = 0.5f;
    *(float *)(g_bg_light + 0x68) = 0.5f;
    *(float *)(g_bg_light + 0x64) = 0.5f;
    *(float *)(g_bg_light + 0x60) = 0.5f;
    *(float *)(g_bg_light + 0x38) = 0.5f;
    *(float *)(g_bg_light + 0x34) = 0.5f;
    *(float *)(g_bg_light + 0x30) = 0.5f;
    msg[0] = g_bg_light;
    msg[1] = 0;
    *(float *)&msg[2] = 1.0f;
    EgoBgVal_start_fade(msg);
}
