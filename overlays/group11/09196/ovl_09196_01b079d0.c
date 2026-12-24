#include "anima_scene.h"

extern EgoTaskTag g_precam_task_tag;
extern int g_camera_state;

void anima_summon_camera_task(EgoTaskCall *);
void EgoTask_init(void *);
void EgoTaskTag_push_back(void *);

void anima_summon_camera_start(AnimaCameraTask *camera)
{
    union {
        EgoTaskInit init;
        EgoTaskArg queue;
    } m;

    m.init.obj = &camera->task;
    m.init.func = anima_summon_camera_task;
    m.init.context = camera;
    EgoTask_init(&m.init);

    m.queue.task = &g_precam_task_tag;
    m.queue.link = &camera->task.link;
    EgoTaskTag_push_back(&m.queue);

    {
        float zero = 0.0f;
        camera->stateTime = zero;
        camera->time = zero;
    }
    g_camera_state = 0;
}
