#include "anima_scene.h"

extern int Sg_AccSetAlpha(int, int);
extern void MsSetScreenInfo(u32, int, int);
extern int MsCameraFree(int id);
extern void MsCameraSetRect(int h, int which, void *v);
extern void EgoListItm_unlink(void *);

void anima_summon_viewport_task(EgoTaskCall *call)
{
    AnimaViewport *view = call->context;

loop:
    switch (view->state) {
    case 0:
        view->state = 1;
        view->timer = 40;
    case 1:
        if (view->timer <= 0) {
            view->state = 10000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        Sg_AccSetAlpha(0, 30);
        view->timer = 40;
        view->state++;
    case 10001:
        if (view->timer <= 0) {
            void *arg[1];
            void *t;
            MsSetScreenInfo(0, 1, 0);
            MsSetScreenInfo(1, 0, 1);
            MsCameraFree(view->cameraId);
            t = call->task;
            arg[0] = t;
            EgoListItm_unlink(arg);
            return;
        }
        break;
    }

    MsCameraSetRect(view->cameraId, 1, &view->eye->v);
    MsCameraSetRect(view->cameraId, 0, &view->target->v);
    view->targetPoint.translation[0] -= 0.04f;
    view->rotation.v.y += 0x90;
    view->timer--;
}
