#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/attach.h"
#include "spin_vec.h"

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
    n->acceleration.z = 0;
    n->acceleration.y = 0;
    n->acceleration.x = 0;
    n->velocity.z = 0;
    n->velocity.y = 0;
    n->velocity.x = 0;
    n->base.v.z = 0;
    n->base.v.y = 0;
    n->base.v.x = 0;
}
