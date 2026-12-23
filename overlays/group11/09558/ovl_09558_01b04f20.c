#include "scene.h"

typedef struct { void *p0; Emitter *work; } Ovl09558Task;

extern u8 D_01B00B80[];

void EgoTask_init(void *a0);
void EgoListItm_unlink(void *a0);
void EgoTaskTag_push_back(void *a0);

void passado_emitter_task(Ovl09558Task *task)
{
    /* DEBT(PADDING): Preserve the stack slot before the task teardown message. */
    u32 pad[4];
    Emitter *s = task->work;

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
            passado_volley_start(&s->batch[0], s->source, s->target, s->context, s->rotation);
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
                void *arg = task->p0;
                EgoListItm_unlink(&arg);
                s->state = 0x4E20;
            }
        }
        break;
    }
    s->timer--;
}

void passado_emitter_start(Emitter *s, EgoStdMat *a1, EgoStdMat *a2, void *a3, EgoVec *a4)
{
    void *args[3];
    int i;

    args[0] = s;
    args[1] = (void *)passado_emitter_task;
    args[2] = s;
    EgoTask_init(args);

    args[0] = D_01B00B80;
    args[1] = s;
    EgoTaskTag_push_back(args);

    for (i = 0; i >= 0; i--) {
        s->batch[i].state = 0x4E20;
    }

    s->rotation = a4;
    s->context = a3;
    s->target = a2;
    s->source = a1;
    s->state = 0;
}
