#include "controller.h"

extern void func_01B0AA28(ControllerTask *);

typedef struct {
    void *object;
    union { void (*callback)(ControllerTask *); SceneController *controller; } arg;
    SceneController *work;
} Msg3_09657;

extern u8 D_01B00CD0[];
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void thors_hammer_short_camera_start(SceneController *o)
{
    Msg3_09657 m;
    m.object = o;
    m.arg.callback = func_01B0AA28;
    m.work = o;
    EgoTask_init(&m);
    m.object = D_01B00CD0;
    m.arg.controller = o;
    EgoTaskTag_push_back(&m);
    o->totalFrames = 0;
    o->state = 410;
}
