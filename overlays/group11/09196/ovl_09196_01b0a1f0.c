#include "ego.h"

typedef struct EgdBlur {
    EgoClass *klass;
    struct EgdBlur *prev;
    struct EgdBlur *next;
    struct EgdBlur *head;
    struct EgdBlur *tail;
    struct EgdBlur *parent;
    u16 count;
    u8 b1A;
    u8 b1B;
    u8 pad1C[0x08];
    int w24;
} EgdBlur;

typedef struct {
    EgdBlur *n;
    EgdBlur *p;
} ArgA1F0;

extern EgoClass g_egd_blur_class; /* EgdBlur */

void EgdBlur_init_zero_flag(ArgA1F0 *a)
{
    EgdBlur *n = a->n;
    EgdBlur *p = a->p;
    n->klass = &g_egd_blur_class;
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
    a->n->w24 = 0;
}
