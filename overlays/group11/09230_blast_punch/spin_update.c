#include "shared/ego/ego.h"
#include "shared/ego/node/short_visit.h"
#include "spin_vec.h"

void EgoSpinVec_visit(EgoShortVisit *arg)
{
    EgoVisitShortChildren(arg);
    if (arg->done & 1) {
        EgoSpinVec *o = (EgoSpinVec *)arg->cur;
        o->velocity.x += o->acceleration.x;
        o->velocity.y += o->acceleration.y;
        o->velocity.z += o->acceleration.z;
        o->base.v.x += o->velocity.x;
        o->base.v.y += o->velocity.y;
        o->base.v.z += o->velocity.z;
    }
}
