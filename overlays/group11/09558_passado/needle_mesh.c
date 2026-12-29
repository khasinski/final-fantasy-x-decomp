#include "attack_objects.h"

static inline void passado_needle_mesh_step(EgoTaskCall *call, MeshEffect *s)
{
    switch (s->state) {
    case 0:
        s->state++;
        /* fallthrough */
    case 1:
        s->draw.alpha -= 0x10;
        if (s->draw.alpha != 0) {
            break;
        }
        s->state = 10000;
        passado_needle_mesh_step(call, s);
        return;
    case 10000:
        ego_omd_detach(&s->draw);
        ego_omd_free(&s->draw);
        ego_std_mat_detach(&s->transform);
        ego_std_mat_free(&s->transform);
        ego_vec_detach(&s->position);
        ego_vec_free(&s->position);
        ego_vec_detach(&s->scale);
        ego_vec_free(&s->scale);
        ego_task_unlink(call->task);
        s->state = 20000;
        break;
    }
    s->timer--;
}

void passado_needle_mesh_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */

    passado_needle_mesh_step(call, call->context);
}
