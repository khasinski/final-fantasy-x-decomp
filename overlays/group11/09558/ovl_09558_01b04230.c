#include "scene.h"

void func_01B0EBD0(void *a0);
void func_01B0EC90(void *a0);
void EgoNdPart_free(void *a0);
void EgoListItm_unlink(void *a0);

void passado_muzzle_aura_task(AttachedTask *task)
{
    AttachedEffect *s = task->work;

    switch (s->state) {
    case 0:
        break;
    case 0x14:
        {
            float v[4];
            struct {
                void *p0;
                float *p4;
                s16 h8;
            } arg;

            v[0] = 1.0f;
            v[1] = 1.0f;
            v[2] = 1.0f;
            v[3] = 0.0f;
            arg.p0 = s->effect;
            arg.p4 = v;
            arg.h8 = 0x14;
            func_01B0EBD0(&arg);
            s->state++;
        }
    case 0x15:
        if ((s->flags & 1) == 0) {
            void *p = s->effect;
            void *a0 = p;
            void *a1;
            void *a2;
            EgoNdPart_free(&a0);
            a1 = p;
            func_01B0EC90(&a1);
            a2 = task->task;
            EgoListItm_unlink(&a2);
            s->state = 0x4E20;
        }
        break;
    }
    s->timer--;
}
