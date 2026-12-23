#include "scene.h"

void passado_emitter_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */
    Emitter *s = call->context;

    switch (s->state) {
    case 0:
        s->timer = 0;
        s->state++;
        s->count = 0;
    case 1:
        if (s->timer > 0) {
            break;
        }
        if (s->batch[0].state == 0x4E20) {
            passado_volley_start(&s->batch[0], s->source, s->target, s->targetChr, s->rotation);
            s->timer = 0xA;
            s->count++;
        }
        break;
    case 0x2710:
        {
            int mask = 0x4E20;
            int i;
            for (i = 0; i < 1; i++) {
                mask &= s->batch[i].state;
            }
            if (mask != 0) {
                ego_task_unlink(call->task);
                s->state = 0x4E20;
            }
        }
        break;
    }
    s->timer--;
}

void passado_emitter_start(Emitter *s, EgoStdMat *source, EgoStdMat *target, EgoChr *targetChr, EgoIVec *rotation)
{
    int i;

    ego_task_init(&s->task, passado_emitter_task, s);
    ego_task_push_back(&D_01B00B80, &s->task);

    for (i = 0; i >= 0; i--) {
        s->batch[i].state = 0x4E20;
    }
    s->rotation = rotation;
    s->targetChr = targetChr;
    s->target = target;
    s->source = source;
    s->state = 0;
}
