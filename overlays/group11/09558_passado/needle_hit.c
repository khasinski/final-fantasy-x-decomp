#include "attack_objects.h"

static inline void passado_needle_hit_step(EgoTaskCall *call, SecondaryEffect *s)
{
    switch (s->state) {
    case 0:
        s->timer = 2;
        s->state++;
        /* fallthrough */
    case 1:
        if (s->timer > 0) {
            break;
        }
        s->state = 10000;
        passado_needle_hit_step(call, s);
        return;
    case 10000:
        if ((s->part.flags & 4) != 0) {
            ego_std_mat_detach(&s->transform);
            ego_std_mat_free(&s->transform);
            ego_vec_detach(&s->origin);
            ego_vec_free(&s->origin);
            ego_vec_detach(&s->scale);
            ego_vec_free(&s->scale);
            ego_task_unlink(call->task);
            s->state = 20000;
        }
        break;
    }
    s->timer--;
}

void passado_needle_hit_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */

    passado_needle_hit_step(call, call->context);
}
