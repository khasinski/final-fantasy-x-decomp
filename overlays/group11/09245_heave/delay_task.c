#include "shared/battle/attack/heave_scene.h"
#include "shared/ego/task_and_control_init.h"

void heave_delay_task(EgoTaskCall *call)
{
    HeaveDelayWork *work = call->context;

    switch (work->state) {
    case 0:
        work->timer = 0x5A;
        work->state++;
        break;
    case 1:
        if (work->timer <= 0) {
            work->state = 10000;
            heave_delay_task(call);
            return;
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        break;
    }
    work->timer--;
}
