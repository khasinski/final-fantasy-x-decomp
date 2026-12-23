#include "p6_overlay.h"

extern EgoClass D_01B05A40; /* EgdBlur */

typedef struct {
    EgoNode node;
    u8 pad1C[0x08];
    int w24;
} Obj9AC0;

typedef struct {
    Obj9AC0 *obj;
    EgoNode *parent;
} Arg9AC0;

void EgdBlur_init_zero_flag(Arg9AC0 *a)
{
    EgoNode *n = &a->obj->node;
    EgoNode *p = a->parent;
    n->klass = &D_01B05A40;
    n->mark = 0xFF;
    n->last = n;
    n->first = n;
    n->parent = p;
    n->b1B = 0;
    if (p != 0) {
        n->next = p;
        n->prev = p->last;
        if (p->last == p) {
            p->first = n;
        } else {
            p->last->next = n;
        }
        p->last = n;
        p->count++;
    }
    a->obj->w24 = 0;
}
