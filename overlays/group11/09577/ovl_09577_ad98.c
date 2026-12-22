#include "p6_short_visit.h"
#include "p6_consume.h"

void func_01B0AC60(EgoReservation *);
void sceVu0CopyVector(void *, void *);

void func_01B0AD98(EgoConsume *arg)
{
    ConsumeRingSegments(arg);
}

void func_01B0AE18(void)
{
}

void func_01B0AE20(EgoShortVisit *m)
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
        func_01B0AC60(&arg);
        sceVu0CopyVector(arg.segments[0], (u8 *)o->source + 0x20);
    }
}
