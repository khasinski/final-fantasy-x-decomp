#include "p6_overlay.h"

extern EgoClass g_ego_grp_pos_class; /* EgoGrpPos */

typedef struct {
    EgoNode node;
    u8 pad1C[0x14];
    void *p30;
} ObjDE30;

typedef struct {
    ObjDE30 *obj;
    EgoNode *parent;
    void *p08;
} ArgDE30;

void EgoGrpPos_init(ArgDE30 *a)
{
    ObjDE30 *o = a->obj;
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
    a->obj->p30 = a->p08;
    a->obj->node.klass = &g_ego_grp_pos_class;
}
