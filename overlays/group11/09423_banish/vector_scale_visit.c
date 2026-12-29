#include "ego_mul_vec.h"
#include "shared/ego/node/short_visit.h"

extern void EgoVec_visit(EgoShortVisit *visit);

/* Compiled without optimization. */
void EgoMulVec_visit(EgoShortVisit *visit)
{
    EgoMulVec *vec;
    EgoShortVisit source;

    EgoVec_visit(visit);
    if ((u8)(visit->done & 1) == 0) {
        return;
    }
    vec = (EgoMulVec *)visit->cur;
    source.mark = visit->mark;
    source.cur = &vec->source->node;
    source.cur->klass->methods[EGO_NODE_VISIT].visitShort(&source);
    sceVu0MulVector(&vec->base.v, &vec->source->v, &vec->factor);
}
