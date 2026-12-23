#include "ego.h"

typedef struct EgoDttTail {
    EgoClass *klass;
    struct EgoDttTail *prev;
    struct EgoDttTail *next;
    struct EgoDttTail *head;
    struct EgoDttTail *tail;
    struct EgoDttTail *parent;
    u16 count;
    u8 b1A;
    u8 b1B;
    void *p1C;
} EgoDttTail;

typedef struct {
    EgoDttTail *n;
    EgoDttTail *p;
    void *p1C;
} ArgB6D8;

extern EgoClass g_ego_dtt_tail_class; /* EgoDttTail */

void EgoDttTail_init(ArgB6D8 *a)
{
    EgoDttTail *n = a->n;
    EgoDttTail *p = a->p;
    n->klass = &g_ego_dtt_tail_class;
    n->b1A = 0xFF;
    n->tail = n;
    n->head = n;
    n->parent = p;
    n->b1B = 0;
    if (p != 0) {
        n->prev = p;
        n->next = p->tail;
        if (p->tail == p) {
            p->head = n;
        } else {
            p->tail->prev = n;
        }
        p->tail = n;
        p->count++;
    }
    a->n->p1C = a->p1C;
}
