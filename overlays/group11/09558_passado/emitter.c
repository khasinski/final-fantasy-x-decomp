#include "attack_objects.h"

void passado_emitter_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */
    Emitter *s = call->context;
    int finished, i;

    switch (s->state) {
    case 0:
        s->timer = 0;
        s->state++;
        s->count = 0;
        /* fallthrough */
    case 1:
        if (s->timer > 0) {
            break;
        }
        if (s->batch[0].state == 20000) {
            passado_volley_start(&s->batch[0], s->source, s->target, s->targetChr, s->rotation);
            s->timer = 10;
            s->count++;
        }
        break;
    case 10000:
        finished = 20000;
        for (i = 0; i < EMITTER_VOLLEYS; i++) {
            finished &= s->batch[i].state & 20000;
        }
        if (finished != 0) {
            ego_task_unlink(call->task);
            s->state = 20000;
        }
        break;
    }
    s->timer--;
}

void passado_emitter_start(Emitter *s, EgoStdMat *source, EgoStdMat *target, EgoChr *targetChr, EgoIVec *rotation)
{
    int i;

    ego_task_init(&s->task, passado_emitter_task, s);
    ego_task_push_back(&g_task_tag, &s->task);

    for (i = EMITTER_VOLLEYS - 1; i >= 0; i--) {
        s->batch[i].state = 20000;
    }
    s->rotation = rotation;
    s->targetChr = targetChr;
    s->target = target;
    s->source = source;
    s->state = 0;
}
