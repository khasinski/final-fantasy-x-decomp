#include "ego_objects.h"

extern EgoTask g_camera_task;
extern EgoTaskTag g_precam_task_tag;
extern u8 g_screen_blur[];
extern EgoNode g_effect_root;
extern EgoNode g_precam_effect_root;
extern ModelLight g_bg_light;
extern int g_step;
extern int g_bg_light_restore_pending;

extern void energy_ray_short_camera_task(EgoTaskCall *);
extern void EgdBlur_init(void *);

void energy_ray_short_camera_start(void)
{
    union {
        void *p[2];
        EgoTaskInit init;
        EgoTaskArg push;
        ModelLightInit light;
        LightFadeSetup fade;
    } msg;

    msg.init.obj = &g_camera_task;
    msg.init.func = energy_ray_short_camera_task;
    msg.init.context = 0;
    EgoTask_init(&msg);

    msg.push.task = &g_precam_task_tag;
    msg.push.link = &g_camera_task.link;
    EgoTaskTag_push_back(&msg);

    msg.p[0] = g_screen_blur;
    msg.p[1] = &g_effect_root;
    g_step = 0;
    EgdBlur_init(&msg);

    g_screen_blur[0x1C] = 1;
    g_bg_light_restore_pending = 1;
    msg.light.object = &g_bg_light;
    msg.light.parent = &g_precam_effect_root;
    EgoBgVal_init(&msg);

    g_bg_light.factors[3] = 0.5f;
    g_bg_light.factors[2] = 0.5f;
    g_bg_light.factors[1] = 0.5f;
    g_bg_light.factors[0] = 0.5f;
    g_bg_light.color[2] = 0.5f;
    g_bg_light.color[1] = 0.5f;
    g_bg_light.color[0] = 0.5f;
    msg.fade.object = &g_bg_light;
    msg.fade.mode = 0;
    msg.fade.rate = 1.0f;
    EgoBgVal_start_fade(&msg);
}
