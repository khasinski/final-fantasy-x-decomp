#include "scene.h"

void passado_needle_mesh_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */
    MeshEffect *s = call->context;

top:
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
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
