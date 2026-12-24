#include "ego.h"

typedef struct EgoThTgt EgoThTgt;

struct EgoThTgt {
    EgoClass *klass;
    EgoThTgt *prev;
    EgoThTgt *next;
    EgoThTgt *tail;
    EgoThTgt *head;
    EgoThTgt *parent;
    u16 child_count;
    u8 flag1A;
    u8 flag1B;
    u32 pad1C;
    float f20[4];
    u8 pad30[0x0C];
    void *p3C;
    EgoThTgt *p40;
    EgoThTgt *p44;
};

typedef struct {
    EgoThTgt *node;
    EgoThTgt *parent;
    EgoThTgt *p40;
    EgoThTgt *p44;
} InitArgsA;

extern EgoClass g_ego_th_tgt_class; /* EgoThTgt */

void EgoThTgt_init_with_aux(InitArgsA *args)
{
    EgoThTgt *node = args->node;
    EgoThTgt *parent = args->parent;
    EgoThTgt *p44;

    node->klass = &g_ego_th_tgt_class;
    node->flag1A = 0xFF;
    node->head = node;
    node->tail = node;
    node->parent = parent;
    node->flag1B = 0;

    if (parent != 0) {
        node->prev = parent;
        node->next = parent->head;
        if (parent->head == parent) {
            parent->tail = node;
        } else {
            parent->head->prev = node;
        }
        parent->head = node;
        parent->child_count++;
    }

    {
        EgoThTgt *p40 = args->p40;
        EgoThTgt *p44r = args->p44;
        node->p44 = p44r;
        node->p40 = p40;
        if (p44r != 0) {
            void *p3c = p44r->f20;
            node->p3C = p3c;
            return;
        }
        node->p3C = 0;
    }
}
