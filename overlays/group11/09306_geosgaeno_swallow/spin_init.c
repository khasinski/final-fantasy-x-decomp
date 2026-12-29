#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/attach.h"
#include "shared/ego/math/spin_angle.h"

extern EgoClass g_ego_spin_ang_class; /* EgoSpinAng */

typedef struct {
    EgoSpinAng *obj;
    EgoNode *parent;
    float damping;
} EgoSpinAngInitArg;

void EgoSpinAng_init(EgoSpinAngInitArg *a)
{
    EgoSpinAng *o = a->obj;

    EgoLinkChild(&o->base.node, a->parent);
    o->damping = a->damping;
    a->obj->base.node.klass = &g_ego_spin_ang_class;
}
