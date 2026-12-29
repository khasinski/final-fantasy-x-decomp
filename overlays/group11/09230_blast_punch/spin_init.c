#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/attach.h"
#include "spin_vec.h"

typedef struct EgoSpinVecInitArg {
    EgoSpinVec *node;
    EgoNode *parent;
} EgoSpinVecInitArg;

extern EgoClass g_ego_spin_vec_class; /* EgoSpinVec */

void EgoSpinVec_init(EgoSpinVecInitArg *args)
{
    EgoSpinVec *spinVec = args->node;

    EgoLinkChild(&spinVec->base.node, args->parent);
    args->node->base.node.klass = &g_ego_spin_vec_class;
    spinVec->acceleration.z = 0;
    spinVec->acceleration.y = 0;
    spinVec->acceleration.x = 0;
    spinVec->velocity.z = 0;
    spinVec->velocity.y = 0;
    spinVec->velocity.x = 0;
    spinVec->base.v.z = 0;
    spinVec->base.v.y = 0;
    spinVec->base.v.x = 0;
}
