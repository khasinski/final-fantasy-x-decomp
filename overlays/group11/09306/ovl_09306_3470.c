#include "ego_tgts.h"

void EgoTgts_detach_all(EgoTgts **a)
{
    EgoTgts *o = *a;
    int i;
    EgoChr *ptr;
    EgoNode *n;
    EgoNode *p;

    for (i = 0; i < o->count; i++) {
        ptr = &o->chrs[i];
        EgoChr_detach_thunk(&ptr);
    }
    n = &(*a)->node;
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
