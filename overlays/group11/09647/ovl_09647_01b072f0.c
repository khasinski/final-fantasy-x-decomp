#include "ego.h"

typedef struct EgdBlur {
    EgoClass *klass;
    struct EgdBlur *prev;
    struct EgdBlur *next;
    struct EgdBlur *tail;
    struct EgdBlur *head;
    struct EgdBlur *parent;
    u16 count;
    u8 b1A;
    u8 b1B;
} EgdBlur;

typedef struct {
    EgdBlur *node;
    EgdBlur *parent;
} Arg72F0;

extern EgoClass g_egd_blur_class; /* EgdBlur */

void EgdBlur_init(Arg72F0 *a0)
{
    EgdBlur *n = a0->node;
    EgdBlur *p = a0->parent;

    n->klass = &g_egd_blur_class;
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
}
