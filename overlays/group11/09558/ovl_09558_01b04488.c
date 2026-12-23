#include "scene.h"

void func_01B0B310(void *a0);
void func_01B0B408(void *a0);
void func_01B0CB30(void *a0);
void func_01B0CBD8(void *a0);
void EgoListItm_unlink(void *a0);

void passado_needle_hit_task(SecondaryTask *task)
{
    /* DEBT(PADDING): Reserve the stack quadword before the teardown arguments. */
    u32 pad[4];
    SecondaryEffect *s = task->work;

top:
    switch (s->state) {
    case 0:
        s->timer = 2;
        s->state++;
    case 1:
        if (s->timer > 0) {
            break;
        }
        s->state = 0x2710;
        goto top; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x2710:
        if ((s->flags & 4) != 0) {
            void *p20 = &s->transform;
            void *p180 = &s->origin;
            void *p1B0 = &s->scale;
            void *a0 = p20;
            void *a1;
            void *a2;
            void *a3;
            void *a4;
            void *a5;
            void *a6;
            func_01B0CBD8(&a0);
            a1 = p20;
            func_01B0CB30(&a1);
            a2 = p180;
            func_01B0B408(&a2);
            a3 = p180;
            func_01B0B310(&a3);
            a4 = p1B0;
            func_01B0B408(&a4);
            a5 = p1B0;
            func_01B0B310(&a5);
            a6 = task->task;
            EgoListItm_unlink(&a6);
            s->state = 0x4E20;
        }
        break;
    }
    s->timer--;
}
