#include "shared/ego/node/short_visit.h"
#include "shared/draw/blur/blur_node.h"
#include "shared/battle/effect_resource_nodes.h"
#include "shared/ego/node/children.h"

/* Copies the position of the source and keeps the position of the linked target, if there is one. */
void EgoThTgt_visit(EgoShortVisit *visit)
{
    EgoShortVisit sourceVisit;
    EgoShortVisit linkVisit;

    EgoVisitShortChildren(visit);
    if (visit->done & 1) {
        LinkedEffectNode *self = (LinkedEffectNode *)visit->cur;
        EgoNode *source = self->source;
        sourceVisit.mark = visit->mark;
        sourceVisit.cur = source;
        EgoVisitShortNode(source, &sourceVisit);
        if (self->link != 0) {
            linkVisit.cur = &self->link->node.node;
            linkVisit.mark = visit->mark;
            EgoVisitShortNode(linkVisit.cur, &linkVisit);
            self->linkPosition = &self->link->node.v;
        } else {
            self->linkPosition = 0;
        }
        self->node.v.x = ((EgoVec *)self->source)->v.x;
        self->node.v.y = ((EgoVec *)self->source)->v.y;
        self->node.v.z = ((EgoVec *)self->source)->v.z;
    }
}

void EgoThTgt_push_front(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
}

void EgoThTgt_detach(LinkedEffectNode **target)
{
    EgoDetachChild(&(*target)->node.node);
}

/* The caller passes a blur (ixion_summon_update). */
void EgoThTgt_clear_active(BlurNode **blur)
{
    (*blur)->fade.flags &= ~1;
}
