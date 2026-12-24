#include "p6_overlay.h"

extern EgoClass g_ego_spin_ang_class; /* EgoSpinAng */

typedef struct {
    EgoNode node;
    u8 pad1C[0x2C];
    float f48;
} Obj3010;

typedef struct {
    Obj3010 *obj;
    EgoNode *parent;
    float f08;
} Arg3010;

void EgoSpinAng_init(Arg3010 *a)
{
    Obj3010 *o = a->obj;
    EgoNode *p = a->parent;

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
    o->f48 = a->f08;
    a->obj->node.klass = &g_ego_spin_ang_class;
}
