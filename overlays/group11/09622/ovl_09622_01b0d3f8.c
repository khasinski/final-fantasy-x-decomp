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
    u8 pad1C[0x24];
    u32 p40;
    u32 p44;
};

typedef struct {
    EgoThTgt *node;
    EgoThTgt *parent;
    void *p40;
    void *p44;
} InitArgsD3F8;

extern EgoClass g_vtable_d3f8; /* EgoThTgt */

void ovl_09622_d3f8(InitArgsD3F8 *args)
{
    EgoThTgt *node = args->node;
    EgoThTgt *parent = args->parent;

    node->klass = &g_vtable_d3f8;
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
        void *p40 = args->p40;
        node->p44 = (u32)args->p44;
        node->p40 = (u32)p40;
    }
}
