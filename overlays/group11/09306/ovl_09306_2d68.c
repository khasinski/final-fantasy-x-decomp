#include "p6_overlay.h"

extern EgoClass g_ego_move_vec_class; /* EgoMoveVec */

typedef struct {
    EgoNode node;
    u8 pad1C[0x10];
    float f2C;
    u8 pad30[0x10];
    void *p40;
    int w44;
    int w48;
    int w4C;
    int w50;
    int w54;
} Obj2D68;

typedef struct {
    Obj2D68 *obj;
    void *p04;
} Arg2D68;

typedef struct {
    Obj2D68 *obj;
    EgoNode *parent;
    void *p08;
} Arg2D90;

void EgoMoveVec_rebind(Arg2D68 *a)
{
    Obj2D68 *o = a->obj;

    o->node.klass = &g_ego_move_vec_class;
    o->p40 = a->p04;
    o->w44 = 0;
    o->w54 = 0;
}

void EgoMoveVec_init(Arg2D90 *a)
{
    Obj2D68 *o = a->obj;
    EgoNode *p = a->parent;

    o->node.klass = &g_ego_move_vec_class;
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
    o->p40 = a->p08;
    o->f2C = 1.0f;
    o->w48 = 0;
    o->w4C = 0;
    o->w50 = 0;
    o->w54 = 0;
    o->w44 = 0;
}
