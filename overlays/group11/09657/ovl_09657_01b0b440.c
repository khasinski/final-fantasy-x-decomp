#include "controller.h"

extern void thors_hammer_camera_task(ControllerTask *);

typedef struct {
    void *object;
    union { void (*callback)(ControllerTask *); SceneController *controller; } arg;
    SceneController *work;
} Msg3_09657;

extern u8 g_precam_task_tag[];
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void thors_hammer_short_camera_start(SceneController *o)
{
    Msg3_09657 m;
    m.object = o;
    m.arg.callback = thors_hammer_camera_task;
    m.work = o;
    EgoTask_init(&m);
    m.object = g_precam_task_tag;
    m.arg.controller = o;
    EgoTaskTag_push_back(&m);
    o->totalFrames = 0;
    o->state = 410;
}
