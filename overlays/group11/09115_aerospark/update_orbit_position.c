#include "shared/ego/node/short_visit.h"
#include "orbit.h"

extern void EgoNode_visit(EgoShortVisit *);

void EgoCirPos_visit(EgoShortVisit *arg)
{
    EgoVisitShortChildren(arg);
    if (arg->done & 1) {
        OrbitFollower *o = (OrbitFollower *)arg->cur;
        union {
            EgoShortVisit w;
            OrbitCommand s;
        } tmp;
        tmp.w.cur = &o->basis->node;
        tmp.w.mark = arg->mark;
        EgoNode_visit(&tmp.w);
        o->progress += o->step;
        o->step *= o->multiplier;
        if (o->progress * o->progress >= 1.0f) {
            o->progress = 1.0f;
        }
        {
            float f = o->progress;
            OrbitNode *basis = o->basis;
            tmp.s.point = o->point;
            tmp.s.basis = basis;
            tmp.s.angle = f;
        }
        EgoCirLine_eval_point(&tmp.s);
    }
}
