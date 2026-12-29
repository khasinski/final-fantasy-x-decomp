#include "shared/ego/trail.h"
#include "shared/battle/resident_api.h"

typedef struct {
    EgoSumVec *node;
    u8 done;
    u8 mark;
    u8 pad06[10];
} EgoSumVecVisit;

extern void EgoVec_visit(EgoSumVecVisit *);

void EgoSumVec_visit(register EgoSumVecVisit *s0)
{
    EgoVec_visit(s0);
    if (!(s0->done & 1)) {
        return;
    }
    {
        EgoSumVec *n;
        EgoIter m;

        n = s0->node;
        m.mark = s0->mark;
        m.cur = &n->a->node;
        m.cur->klass->methods[EGO_NODE_VISIT].visit(&m);

        m.cur = &n->b->node;
        m.cur->klass->methods[EGO_NODE_VISIT].visit(&m);

        sceVu0AddVector(&n->base.v, &n->a->v, &n->b->v);
    }
}
