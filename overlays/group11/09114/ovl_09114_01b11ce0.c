#include "ego.h"

typedef struct EgoThTgt EgoThTgt;
struct EgoThTgt {
    EgoClass *klass;
    EgoThTgt *prev;
    EgoThTgt *next;
    EgoThTgt *tail;
    EgoThTgt *head;
    EgoThTgt *parent;
    u16 count;
    u8 b1A;
    u8 b1B;
    u8 pad1C[0x24];
    void *p40;
    void *p44;
};

typedef struct {
    EgoThTgt *node;
    EgoThTgt *parent;
    void *p08;
    void *p0C;
} Arg1CE0_09114_01b11ce0;

extern EgoClass g_ego_th_tgt_class; /* EgoThTgt */

void EgoThTgt_init(Arg1CE0_09114_01b11ce0 *a)
{
    EgoThTgt *n = a->node;
    EgoThTgt *p = a->parent;

    n->klass = &g_ego_th_tgt_class;
    n->b1A = 0xFF;
    n->head = n;
    n->tail = n;
    n->parent = p;
    n->b1B = 0;
    if (p != 0) {
        n->prev = p;
        n->next = p->head;
        if (p->head == p) {
            p->tail = n;
        } else {
            p->head->prev = n;
        }
        p->head = n;
        p->count++;
    }
    {
        void *p08 = a->p08;
        void *p0C = a->p0C;
        n->p44 = p0C;
        n->p40 = p08;
    }
}
