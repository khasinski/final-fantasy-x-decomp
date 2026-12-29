#include "shared/ego/character/tgts.h"
#include "shared/ego/task_and_control_init.h"

void EgoTgts_detach_all(EgoTgts **a)
{
    EgoTgts *o = *a;
    int i;
    EgoNode *n;
    EgoNode *p;

    for (i = 0; i < o->count; i++) {
        ego_chr_detach(&o->chrs[i]);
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
