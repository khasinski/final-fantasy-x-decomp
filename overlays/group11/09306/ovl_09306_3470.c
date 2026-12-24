#include "p6_overlay.h"

typedef struct {
    EgoNode node;
    u8 pad1C[4];
    u8 items[8][0xA0];
    int count;
} Obj3470;

typedef struct {
    Obj3470 *obj;
} Arg3470;

extern void EgoChr_detach_thunk(void **);

void EgoTgts_detach_all(Arg3470 *a)
{
    Obj3470 *o = a->obj;
    int i;
    void *ptr;
    EgoNode *n;
    EgoNode *p;

    for (i = 0; i < o->count; i++) {
        ptr = o->items[i];
        EgoChr_detach_thunk(&ptr);
    }
    n = &a->obj->node;
    p = n->parent;
    if (p != 0) {
        p->count--;
        if (n->next == p) {
            p->last = n->prev;
        } else {
            n->next->prev = n->prev;
        }
        if (n->prev == p) {
            p->first = n->next;
        } else {
            n->prev->next = n->next;
        }
        n->prev = n;
        n->next = n;
        n->parent = 0;
    }
}
