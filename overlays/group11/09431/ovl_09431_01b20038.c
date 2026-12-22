#include "ego.h"

extern EgoClass D_01B19A00; /* EgoLzr */

typedef struct EgoLzr {
    EgoClass *klass;
    struct EgoLzr *prev;
    struct EgoLzr *next;
    struct EgoLzr *tail;
    struct EgoLzr *head;
    struct EgoLzr *parent;
    u16 child_count;
    u8 flag_1a;
    u8 flag_1b;
    u8 pad1C[0x3C4];
    void *f3E0;
    float f3E4;
    float f3E8;
    u8 f3EC;
    u8 pad3ED[3];
    void *f3F0;
    int f3F4;
    int f3F8;
    int f3FC;
} EgoLzr;

typedef struct {
    EgoLzr *obj;
    EgoLzr *parent;
    void *f08;
    void *f0C;
} Arg20038;

void func_01B20038(Arg20038 *a0)
{
    EgoLzr *a2 = a0->obj;
    EgoLzr *v1 = a0->parent;

    a2->flag_1a = 0xFF;
    a2->head = a2;
    a2->tail = a2;
    a2->parent = v1;
    a2->flag_1b = 0;

    if (v1 != 0) {
        a2->prev = v1;
        a2->next = v1->head;
        if (v1->head == v1) {
            v1->tail = a2;
        } else {
            v1->head->prev = a2;
        }
        v1->head = a2;
        v1->child_count += 1;
    }

    {
        void *f08 = a0->f08;
        EgoLzr *v1p;
        void *f0C;
        a2->f3EC = 0;
        v1p = a0->obj;
        f0C = a0->f0C;
        {
            EgoClass *klass = &D_01B19A00;
            /* DEBT(ORDER): Preserve the descriptor store before f3F0. */
            __builtin_memcpy(&v1p->klass, &klass, sizeof(klass));
        }
        a2->f3F0 = f0C;
        a2->f3E0 = f08;
    }
    a2->f3E4 = 1.0f;
    a2->f3E8 = 1.0f;
    a2->f3F4 = 0;
    a2->f3F8 = 0;
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    a2->f3FC = 0;
}
