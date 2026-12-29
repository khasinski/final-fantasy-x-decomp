#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/short_visit.h"
#include "shared/ego/node/ring_consume.h"

void EgoRing_reserve_full_wrap(EgoReservation *);
void sceVu0CopyVector(void *, void *);

void EgoVecStk_consume(EgoConsume *arg)
{
    ConsumeRingSegments(arg);
}

void EgoVecStk_free(void)
{
}

void EgoVecStk_visit(EgoShortVisit *m)
{
    EgoVisitShortChildren(m);
    if (m->done & 1) {
        EgoSourceRing *o = (EgoSourceRing *)m->cur;
        EgoReservation arg;
        EgoShortVisit sub;
        EgoNode *src;

        src = o->source;
        sub.mark = m->mark;
        sub.cur = src;
        EgoVisitShortNode(src, &sub);
        arg.ring = &o->ring;
        arg.count = 1;
        EgoRing_reserve_full_wrap(&arg);
        sceVu0CopyVector(arg.segments[0], &((EgoVec *)o->source)->v);
    }
}
