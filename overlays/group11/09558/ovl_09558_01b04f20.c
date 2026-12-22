#include "scene.h"

typedef struct { void *p0; Emitter *work; } Ovl09558Task;

extern u8 D_01B00B80[];

void func_01B0FBF0(void *a0);
void func_01B0FC98(void *a0);
void func_01B0FFF8(void *a0);

void func_01B04F20(Ovl09558Task *task)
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
            func_01B04D48(&s->batch[0], s->source, s->target, s->context, s->rotation);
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
                func_01B0FC98(&arg);
                s->state = 0x4E20;
            }
        }
        break;
    }
    s->timer--;
}

void func_01B05018(Emitter *s, EgoStdMat *a1, EgoStdMat *a2, void *a3, EgoVec *a4)
{
    void *args[3];
    int i;

    args[0] = s;
    args[1] = (void *)func_01B04F20;
    args[2] = s;
    func_01B0FBF0(args);

    args[0] = D_01B00B80;
    args[1] = s;
    func_01B0FFF8(args);

    for (i = 0; i >= 0; i--) {
        s->batch[i].state = 0x4E20;
    }

    s->rotation = a4;
    s->context = a3;
    s->target = a2;
    s->source = a1;
    s->state = 0;
}
