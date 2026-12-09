#include "particle_tracker.h"

extern P6NodeVt g_vt_dc20;

static inline void attach_node(P6Node *n, P6Node *p)
{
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
}

void func_01B0DC20(ParticleTrackerInit *a)
{
    attach_node(&a->node->node, (P6Node *)a->parent);
    a->node->node.vt = &g_vt_dc20;
    a->node->particle = a->particle;
    a->node->position[3] = 1.0f;
    a->node->flags = 0;
}
