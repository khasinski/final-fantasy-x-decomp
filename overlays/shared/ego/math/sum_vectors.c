#include "shared/ego/trail.h"
#include "shared/battle/resident_api.h"

typedef struct {
    EgoSumVec *node;
    u8 done;
    u8 mark;
    u8 pad06[10];
} EgoSumVecVisit;

extern void EgoVec_visit(EgoSumVecVisit *);

void EgoSumVec_visit(register EgoSumVecVisit *visit)
{
    EgoVec_visit(visit);
    if (!(visit->done & 1)) {
        return;
    }
    {
        EgoSumVec *sum;
        EgoIter child;

        sum = visit->node;
        child.mark = visit->mark;
        child.cur = &sum->a->node;
        child.cur->klass->methods[EGO_NODE_VISIT].visit(&child);

        child.cur = &sum->b->node;
        child.cur->klass->methods[EGO_NODE_VISIT].visit(&child);

        sceVu0AddVector(&sum->base.v, &sum->a->v, &sum->b->v);
    }
}
