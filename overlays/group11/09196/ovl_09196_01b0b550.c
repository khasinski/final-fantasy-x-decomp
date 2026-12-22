#include "p6_short_visit.h"
#include "p6_ring.h"

extern void g_fn_b390(EgoReservation *);
void sceVu0CopyVector(void *, void *);

void func_01B0B550(EgoShortVisit *m)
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
        g_fn_b390(&arg);
        sceVu0CopyVector(arg.segments[0], (u8 *)o->source + 0x20);
    }
}
