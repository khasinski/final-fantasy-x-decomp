#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_move_vec_class; /* EgoMoveVec */

typedef struct {
    EgoVec base;
    u8 pad30[0x10];
    void *p40;
    int w44;
    int w48;
    int w4C;
    int w50;
    int w54;
} EgoMoveVec;

typedef struct {
    EgoMoveVec *obj;
    void *p04;
} EgoMoveVecRebindArg;

typedef struct {
    EgoMoveVec *obj;
    EgoNode *parent;
    void *p08;
} EgoMoveVecInitArg;

void EgoMoveVec_rebind(EgoMoveVecRebindArg *a)
{
    EgoMoveVec *o = a->obj;

    o->base.node.klass = &g_ego_move_vec_class;
    o->p40 = a->p04;
    o->w44 = 0;
    o->w54 = 0;
}

void EgoMoveVec_init(EgoMoveVecInitArg *a)
{
    EgoMoveVec *o = a->obj;

    EgoAttachNode(&o->base.node, a->parent, &g_ego_move_vec_class);
    o->p40 = a->p08;
    o->base.v.w = 1.0f;
    o->w48 = 0;
    o->w4C = 0;
    o->w50 = 0;
    o->w54 = 0;
    o->w44 = 0;
}
