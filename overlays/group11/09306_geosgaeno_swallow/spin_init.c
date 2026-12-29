#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_spin_ang_class; /* EgoSpinAng */

typedef struct {
    EgoIVec base;
    u8 pad30[0x18];
    float f48;
} EgoSpinAng;

typedef struct {
    EgoSpinAng *obj;
    EgoNode *parent;
    float f08;
} EgoSpinAngInitArg;

void EgoSpinAng_init(EgoSpinAngInitArg *a)
{
    EgoSpinAng *o = a->obj;

    EgoLinkChild(&o->base.node, a->parent);
    o->f48 = a->f08;
    a->obj->base.node.klass = &g_ego_spin_ang_class;
}
