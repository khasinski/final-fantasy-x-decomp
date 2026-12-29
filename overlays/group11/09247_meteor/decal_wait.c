#include "scene.h"
#include "shared/ego/task_and_control_init.h"

void meteor_decal_wait_task(EgoTaskCall *arg) {
    MeteorDecalWork *s = arg->context;

    switch (s->state) {
    case 0:
        s->timer = 90;
        s->state += 1;
        break;
    case 1:
        if (s->timer > 0) {
            break;
        }
        s->state = 10000;
        meteor_decal_wait_task(arg);
        return;
    case 10000:
        ego_task_unlink(arg->task);
        break;
    }
    s->timer -= 1;
}
