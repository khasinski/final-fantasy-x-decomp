#include "shared/battle/effect_resource_nodes.h"
#include "shared/ego/node/node_visit.h"

void EgoThTgt_visit(EgoIter *visit)
{
    EgoIter sourceVisit;
    EgoIter linkVisit;
    void *obj;
    EgoThTgt *target;

    EgoVisitChildren(visit);
    if (!(visit->done & 1)) {
        return;
    }

    obj = visit->cur;
    target = obj;
    sourceVisit.cur = &target->position->node;
    sourceVisit.mark = visit->mark;
    EgoVisitNode(&sourceVisit);

    if (target->link != 0) {
        linkVisit.cur = &target->link->node;
        linkVisit.mark = visit->mark;
        EgoVisitNode(&linkVisit);
        target->nextPath = &target->link->pos;
    } else {
        target->nextPath = 0;
    }

    target->pos.x = target->position->v.x;
    target->pos.y = target->position->v.y;
    target->pos.z = target->position->v.z;
}
