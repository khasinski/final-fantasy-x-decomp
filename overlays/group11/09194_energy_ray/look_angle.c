#include "shared/ego/math/look_ang.h"

extern EgoClass g_ego_look_ang_class; /* EgoLookAng */

void EgoLookAng_init(EgoLookAngInit *a)
{
    EgoLookAng *o = a->obj;
    EgoNode *p = a->parent;

    o->base.node.mark = 0xFF;
    o->base.node.last = &o->base.node;
    o->base.node.first = &o->base.node;
    o->base.node.parent = p;
    o->base.node.pausable = 0;
    if (p != 0) {
        o->base.node.next = p;
        o->base.node.prev = p->last;
        if (p->last == p) {
            p->first = &o->base.node;
        } else {
            p->last->next = &o->base.node;
        }
        p->last = &o->base.node;
        p->count++;
    }
    o->targetPos = a->target;
    o->angleOffset[1] = 0;
    o->angleOffset[2] = 0;
    o->originPos = a->origin;
    o->flag52 = 0;
    o->flag50 = 0;
    o->flag51 = 0;
    o->angleOffset[0] = 0;
    a->obj->base.node.klass = &g_ego_look_ang_class;
}
