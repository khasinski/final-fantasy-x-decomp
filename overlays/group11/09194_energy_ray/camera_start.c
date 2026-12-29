#include "shared/particle/beam/energy_ray_scene.h"
#include "shared/battle/aeon_attack_scene_globals.h"

extern EgoTask g_camera_task;
extern u8 g_screen_blur[];
extern u8 g_bg_light[];
extern int g_step;
extern int g_bg_light_restore_pending;

extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void EgdBlur_init(void *);
extern void EgoBgVal_init(void *);

void energy_ray_camera_start(void)
{
    union {
        EgoTaskInit init;
        EgoTaskArg queue;
        EgoAttachArg attach;
    } msg;

    msg.init.obj = &g_camera_task;
    msg.init.func = energy_ray_camera_task;
    msg.init.context = 0;
    EgoTask_init(&msg.init);

    msg.queue.task = (EgoTaskTag *)g_precam_task_tag;
    msg.queue.link = &g_camera_task.link;
    EgoTaskTag_push_back(&msg.queue);

    msg.attach.node = (EgoNode *)g_screen_blur;
    msg.attach.parent = (EgoNode *)g_sym_0ab8;
    g_step = 0;
    EgdBlur_init(&msg.attach);

    g_screen_blur[0x1C] = 1;
    g_bg_light_restore_pending = 1;
    msg.attach.node = (EgoNode *)g_bg_light;
    msg.attach.parent = (EgoNode *)g_sym_0ab8;
    EgoBgVal_init(&msg.attach);
}
