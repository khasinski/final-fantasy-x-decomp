#include "ego.h"

typedef struct EgoGoTgt {
    EgoClass *klass;
    struct EgoGoTgt *prev;
    struct EgoGoTgt *next;
    struct EgoGoTgt *tail;
    struct EgoGoTgt *head;
    struct EgoGoTgt *parent;
    u16 count;
    u8 flag1A;
    u8 flag1B;
    u8 pad1C[0x10];
    float f2C;
    u8 pad30[0x10];
    float f40;
    float f44;
    float f48;
    float f4C;
    float f50;
    float f54;
    int f58;
    int f5C;
    u8 f60;
    u8 f61;
} EgoGoTgt;

typedef struct Arg4AE0 {
    EgoGoTgt *node;
    EgoGoTgt *parent;
    int f8;
    float fC;
    float f10;
} Arg4AE0;

extern EgoClass g_ego_go_tgt_class; /* EgoGoTgt */

static inline void init_node(EgoGoTgt *n, EgoGoTgt *p, EgoClass *klass)
{
    n->klass = klass;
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
}

void EgoGoTgt_init(Arg4AE0 *a0)
{
    Arg4AE0 *arg = a0;
    EgoGoTgt *n = arg->node;
    EgoGoTgt *p = arg->parent;

    n->klass = &g_ego_go_tgt_class;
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
    {
        int f8 = arg->f8;
        int six = 6;
        n->f2C = 1.0f;
        n->f60 = 3;
        n->f40 = 0.0f;
        n->f44 = 0.0f;
        n->f48 = 0.0f;
        n->f4C = 0.0f;
        n->f58 = f8;
        {
            float fC = arg->fC;
            n->f5C = six;
            n->f50 = fC;
            {
                float f10 = arg->f10;
                n->f61 = 0;
                n->f54 = f10;
            }
        }
    }
}
