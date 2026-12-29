#include "shared/battle/effect_resource_nodes.h"
#include "shared/ego/node/node_visit.h"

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
    sourceVisit.cur = target->source;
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

    target->node.v.x = ((EgoVec *)target->source)->v.x;
    target->node.v.y = ((EgoVec *)target->source)->v.y;
    target->node.v.z = ((EgoVec *)target->source)->v.z;
}
