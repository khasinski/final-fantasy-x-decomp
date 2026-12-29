#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/attach.h"

typedef struct EgoSpinVec {
    EgoIVec base;
    int f30, f34, f38, f3C;
    int f40, f44;
} EgoSpinVec;

typedef struct EgoSpinVecInitArg {
    EgoSpinVec *node;
    EgoNode *parent;
} EgoSpinVecInitArg;

extern EgoClass g_ego_spin_vec_class; /* EgoSpinVec */

void EgoSpinVec_init(EgoSpinVecInitArg *a0)
{
    EgoSpinVec *n = a0->node;

    EgoLinkChild(&n->base.node, a0->parent);
    a0->node->base.node.klass = &g_ego_spin_vec_class;
    n->f44 = 0;
    n->f40 = 0;
    n->f3C = 0;
    n->f38 = 0;
    n->f34 = 0;
    n->f30 = 0;
    n->base.v.z = 0;
    n->base.v.y = 0;
    n->base.v.x = 0;
}
