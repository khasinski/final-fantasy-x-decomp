#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/short_visit.h"
#include "shared/ego/node/ring_consume.h"

void EgoRing_reserve_full_wrap(EgoReservation *);
void sceVu0CopyVector(void *, void *);

void EgoVecStk_consume(EgoConsume *msg)
{
    ConsumeRingSegments(msg);
}

void EgoVecStk_free(void)
{
}

void EgoVecStk_visit(EgoShortVisit *visit)
{
    EgoVisitShortChildren(visit);
    if (visit->done & 1) {
        EgoSourceRing *o = (EgoSourceRing *)visit->cur;
        EgoReservation arg;
        EgoShortVisit sub;
        EgoNode *src;

        src = o->source;
        sub.mark = visit->mark;
        sub.cur = src;
        EgoVisitShortNode(src, &sub);
        arg.ring = &o->ring;
        arg.count = 1;
        EgoRing_reserve_full_wrap(&arg);
        sceVu0CopyVector(arg.segments[0], &((EgoVec *)o->source)->v);
    }
}
