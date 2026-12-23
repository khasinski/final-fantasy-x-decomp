#include "scene.h"

void passado_needle_hit_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */
    SecondaryEffect *s = call->context;

top:
    switch (s->state) {
    case 0:
        s->timer = 2;
        s->state++;
        /* fallthrough */
    case 1:
        if (s->timer > 0) {
            break;
        }
        s->state = 0x2710;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 0x2710:
        if ((s->part.flags & 4) != 0) {
            ego_std_mat_detach(&s->transform);
            ego_std_mat_free(&s->transform);
            ego_vec_detach(&s->origin);
            ego_vec_free(&s->origin);
            ego_vec_detach(&s->scale);
            ego_vec_free(&s->scale);
            ego_task_unlink(call->task);
            s->state = 0x4E20;
        }
        break;
    }
    s->timer--;
}
