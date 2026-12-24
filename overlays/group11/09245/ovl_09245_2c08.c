#include "scene.h"

void heave_delay_task(EgoTaskCall *a0)
{
    HeaveDelayWork *s0 = a0->context;

    switch (s0->state) {
    case 0:
        s0->timer = 0x5A;
        s0->state++;
        break;
    case 1:
        if (s0->timer <= 0) {
            s0->state = 10000;
            heave_delay_task(a0);
            return;
        }
        break;
    case 10000: {
        void *arg = a0->task;
        EgoListItm_unlink(&arg);
        break;
    }
    }
    s0->timer--;
}
