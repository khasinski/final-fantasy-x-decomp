#include "effect_resource_nodes.h"
#include "p6_visit.h"

void EgoThTgt_visit(EgoIter *visit)
{
    EgoIter sourceVisit;
    EgoIter linkVisit;
    void *obj;
    LinkedEffectNode *target;

    EgoVisitChildren(visit);
    if (!(visit->done & 1)) {
        return;
    }

    obj = visit->cur;
    target = obj;
    sourceVisit.cur = &target->source->node;
    sourceVisit.mark = visit->mark;
    EgoVisitNode(&sourceVisit);

    if (target->link != 0) {
        linkVisit.cur = &target->link->node.node;
        linkVisit.mark = visit->mark;
        EgoVisitNode(&linkVisit);
        target->linkPosition = &target->link->node.v;
    } else {
        target->linkPosition = 0;
    }

    target->node.v.x = target->source->v.x;
    target->node.v.y = target->source->v.y;
    target->node.v.z = target->source->v.z;
}
