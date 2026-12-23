#include "scene.h"

void passado_volley_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */
    EffectBatch *s = call->context;
    s32 i, n;

loop:
    switch (s->state) {
    case 0:
        s->timer = 40;
        s->state++;
        /* fallthrough */
    case 1:
        if (s->timer > 0) {
            break;
        }
        s->count = 16;
        s->timer = 0;
        s->state++;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 2:
        if (s->timer > 0) {
            break;
        }
        n = s->count % 5;
        if (s->meshes[n].state == 20000 && s->secondary[n].state == 20000) {
            passado_needle_mesh_start(&s->meshes[n], s->source, &s->origin);
            if (--s->count != 0) {
                passado_needle_hit_start(&s->secondary[n], s->target, s->targetChr, s->rotation, 0);
                s->timer = 6;
            } else {
                passado_needle_hit_start(&s->secondary[n], s->target, s->targetChr, s->rotation, 1);
                s->state = 10000;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        break;
    case 10000:
        n = s->part.flags & 4;
        if (n != 0) {
            n = 20000;
            for (i = 0; i < 5; i++) {
                n &= s->meshes[i].state & 20000;
            }
            if (n != 0) {
                ego_std_mat_detach(&s->transform);
                ego_std_mat_free(&s->transform);
                ego_vec_detach(&s->origin);
                ego_vec_free(&s->origin);
                ego_vec_detach(&s->scale);
                ego_vec_free(&s->scale);
                ego_task_unlink(call->task);
                s->state = 20000;
            }
        }
        break;
    }
    s->timer--;
}
