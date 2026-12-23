#include "model_node.h"

void func_01B05A18(void *a0);
void EgoNode_detach(void *a0);
void func_01B0B310(void *a0);
void func_01B0B408(void *a0);
void func_01B0CB30(void *a0);
void func_01B0CBD8(void *a0);
void EgoListItm_unlink(void *a0);

void passado_needle_mesh_task(MeshTask *task)
{
    /* DEBT(PADDING): Keep teardown arguments at their original stack offsets. */
    u32 pad[4];
    MeshEffect *s = task->work;

top:
    switch (s->state) {
    case 0:
        s->state++;
    case 1:
        ((u8 *)&s->draw.color)[3] -= 0x10;
        if (((u8 *)&s->draw.color)[3] != 0) {
            break;
        }
        s->state = 0x2710;
        goto top; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x2710:
        {
            void *p1D0 = &s->draw;
            void *p20 = &s->transform;
            void *p170 = &s->position;
            void *p1A0 = &s->scale;
            void *a0 = p1D0;
            void *a1;
            void *a2;
            void *a3;
            void *a4;
            void *a5;
            void *a6;
            void *a7;
            void *a8;
            EgoNode_detach(&a0);
            a1 = p1D0;
            func_01B05A18(&a1);
            a2 = p20;
            func_01B0CBD8(&a2);
            a3 = p20;
            func_01B0CB30(&a3);
            a4 = p170;
            func_01B0B408(&a4);
            a5 = p170;
            func_01B0B310(&a5);
            a6 = p1A0;
            func_01B0B408(&a6);
            a7 = p1A0;
            func_01B0B310(&a7);
            a8 = task->task;
            EgoListItm_unlink(&a8);
            s->state = 0x4E20;
        }
        break;
    }
    s->timer--;
}
