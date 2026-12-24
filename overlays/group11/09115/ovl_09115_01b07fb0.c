#include "script.h"

extern EgoClass g_ego_cir_pos_class; /* EgoCirPos */

void EgoCirPos_init(AttachFollower *a0)
{
    OrbitFollower *follower = a0->node;
    EgoNode *n = &follower->node;
    EgoNode *p = a0->parent;

    n->klass = &g_ego_cir_pos_class;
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
        p->count += 1;
    }
    follower->basis = a0->basis;
    follower->progress = 0;
    follower->step = 0;
    follower->multiplier = 0;
}
