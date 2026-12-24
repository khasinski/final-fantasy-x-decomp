#include "scene.h"

void meteor_decal_wait_task(EgoTaskCall *arg) {
    MeteorDecalWork *s = arg->context;

loop:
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
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10000: {
        void *p = arg->task;
        EgoListItm_unlink(&p);
        break;
    }
    }
    s->timer -= 1;
}
