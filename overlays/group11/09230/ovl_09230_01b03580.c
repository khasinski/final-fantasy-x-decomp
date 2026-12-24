#include "ego.h"

typedef struct EgoSpinVec {
    EgoClass *klass;
    struct EgoSpinVec *prev;
    struct EgoSpinVec *next;
    struct EgoSpinVec *tail;
    struct EgoSpinVec *head;
    struct EgoSpinVec *parent;
    u16 count;
    u8 flag1A;
    u8 flag1B;
    u8 pad1C[4];
    int f20, f24, f28, f2C;
    int f30, f34, f38, f3C;
    int f40, f44;
} EgoSpinVec;

typedef struct Arg3580 {
    EgoSpinVec *node;
    EgoSpinVec *parent;
} Arg3580;

extern EgoClass g_ego_spin_vec_class; /* EgoSpinVec */

void EgoSpinVec_init(Arg3580 *a0)
{
    EgoSpinVec *n = a0->node;
    EgoSpinVec *p = a0->parent;

    n->flag1A = 0xFF;
    n->head = n;
    n->tail = n;
    n->parent = p;
    n->flag1B = 0;
    if (p != 0) {
        n->prev = p;
        n->next = p->head;
        if (p->head == p) {
            p->tail = n;
        } else {
            p->head->prev = n;
        }
        p->head = n;
        p->count += 1;
    }
    a0->node->klass = &g_ego_spin_vec_class;
    n->f44 = 0;
    n->f40 = 0;
    n->f3C = 0;
    n->f38 = 0;
    n->f34 = 0;
    n->f30 = 0;
    n->f28 = 0;
    n->f24 = 0;
    n->f20 = 0;
}
