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

void EgoVecThrow_visit(register EgoVecThrowVisit *iter) {
    EgoVec_visit(iter);
    if (!(iter->done & 1)) {
        return;
    }
    {
        EgoVecThrow *throwVec = iter->node;
        EgoVec *pos = (EgoVec *)throwVec->base.node.parent;
        ego_vec3_add(&pos->v, &pos->v, &throwVec->base.v);
        throwVec->base.v.y = throwVec->base.v.y + throwVec->gravity;
    }
}
