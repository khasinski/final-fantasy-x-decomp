#include "energy_ray_short.h"

extern EgoTask g_camera_task;
extern EgoTaskTag g_precam_task_tag;
extern EgdBlur g_screen_blur;
extern EgoNode g_effect_root;
extern EgoNode g_precam_effect_root;
extern ModelLight g_bg_light;
extern int g_step;
extern int g_bg_light_restore_pending;

extern void energy_ray_short_camera_task(EgoTaskCall *);

void energy_ray_short_camera_start(void)
{
    ego_task_init(&g_camera_task, energy_ray_short_camera_task, 0);
    ego_task_push_back(&g_precam_task_tag, &g_camera_task);
    g_step = 0;
    ego_egd_blur_init(&g_screen_blur, &g_effect_root);
    g_screen_blur.alpha = 1;
    g_bg_light_restore_pending = 1;
    ego_bg_val_init(&g_bg_light, &g_precam_effect_root);
    g_bg_light.factors[3] = 0.5f;
    g_bg_light.factors[2] = 0.5f;
    g_bg_light.factors[1] = 0.5f;
    g_bg_light.factors[0] = 0.5f;
    g_bg_light.color[2] = 0.5f;
    g_bg_light.color[1] = 0.5f;
    g_bg_light.color[0] = 0.5f;
    ego_bg_val_start_fade(&g_bg_light, 0, 1.0f);
}
