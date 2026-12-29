#include "common.h"
#include "shared/ego/effect_scheduler.h"
#include "shared/ego/api.h"

extern void ego_vec3_add(void *, void *, void *);

typedef struct {
    EgoVec base;
    float gravity;
} EgoVecThrow;

typedef struct {
    EgoVecThrow *node;
    u8 done;
} EgoVecThrowVisit;

void EgoVecThrow_visit(register EgoVecThrowVisit *a0) {
    EgoVec_visit(a0);
    if (!(a0->done & 1)) {
        return;
    }
    {
        EgoVecThrow *p0 = a0->node;
        EgoVec *p1 = (EgoVec *)p0->base.node.parent;
        ego_vec3_add(&p1->v, &p1->v, &p0->base.v);
        p0->base.v.y = p0->base.v.y + p0->gravity;
    }
}
