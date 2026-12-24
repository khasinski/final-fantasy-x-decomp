#include "scene.h"

void heave_delay_task(EgoTaskCall *a0)
{
    void *arg[1];
    HeaveDelayWork *s0 = a0->context;

retry:
    switch (s0->state) {
    case 0:
        s0->timer = 0x5A;
        s0->state++;
        break;
    case 1:
        if (s0->timer <= 0) {
            s0->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        arg[0] = a0->task;
        EgoListItm_unlink(arg);
        break;
    }
    s0->timer--;
}
