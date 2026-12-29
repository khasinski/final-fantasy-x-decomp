/* Shared 09522-family task init (92 B, 8 containers). */
#include "shared/ego/task_and_control_init.h"

typedef struct EgoEffectScene {
    EgoTask task;
    u32 state;                  /* 0x18 */
    int frame;                  /* 0x1C */
} EgoEffectScene;

extern EgoTaskTag g_task_tag;
extern void ego_effect_scene_task(EgoTaskCall *call);

void ego_effect_start_task_clear_frame(EgoEffectScene *scene)
{
    ego_task_init(&scene->task, ego_effect_scene_task, scene);
    ego_task_push_back(&g_task_tag, &scene->task);
    scene->frame = 0;
    scene->state = 0;
}
