#include "energy_ray_short.h"

extern EgoClass g_ego_look_ang_class; /* EgoLookAng */

void EgoLookAng_init(EgoLookAngInit *a)
{
    EgoLookAng *o = a->look;
    EgoNode *p = &a->rotation->node;

    o->node.mark = 0xFF;
    o->node.last = &o->node;
    o->node.first = &o->node;
    o->node.parent = p;
    o->node.b1B = 0;
    if (p != 0) {
        o->node.next = p;
        o->node.prev = p->last;
        if (p->last == p) {
            p->first = &o->node;
        } else {
            p->last->next = &o->node;
        }
        p->last = &o->node;
        p->count++;
    }
    o->to = a->to;
    o->offset[1] = 0;
    o->offset[2] = 0;
    o->from = a->from;
    o->flags[2] = 0;
    o->flags[0] = 0;
    o->flags[1] = 0;
    o->offset[0] = 0;
    a->look->node.klass = &g_ego_look_ang_class;
}
