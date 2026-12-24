#include "ego_objects.h"

extern EgoClass g_ego_shake_class; /* EgoShake */

void EgoShake_start(void *raw)
{
    struct {
        EgoShake *node;
        float x;
        float xEnd;
        float y;
        float yEnd;
        float frames;
        int detach;
    } *a0 = raw;
    EgoShake *n = a0->node;

    n->x = a0->x;
    n->xRange = a0->xEnd - a0->x;
    n->y = a0->y;
    n->yRange = a0->yEnd - a0->y;
    n->frames = a0->frames;
    n->flags |= 1;
    if (a0->detach != 0) {
        n->flags |= 2;
    }
}

void EgoShake_init(void *raw)
{
    struct {
        EgoShake *node;
        EgoNode *parent;
    } *a0 = raw;
    EgoShake *n = a0->node;
    EgoNode *p = a0->parent;

    n->node.klass = &g_ego_shake_class;
    n->node.mark = 0xFF;
    n->node.last = &n->node;
    n->node.first = &n->node;
    n->node.parent = p;
    n->node.b1B = 0;

    if (p != 0) {
        n->node.next = p;
        n->node.prev = p->last;
        if (p->last == p) {
            p->first = &n->node;
        } else {
            p->last->next = &n->node;
        }
        p->last = &n->node;
        p->count++;
    }

    n->flags = 0;
}
