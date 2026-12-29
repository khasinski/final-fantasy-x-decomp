/* Shared 09217/09190 scene node update A (264 B; 09217 @ 0x01B0A3A8). */

#include "shared/ego/th.h"
#include "shared/ego/node/node_visit.h"

void EgoThTgt_visit_with_aux(EgoIter *ctx)
{
    EgoVisitChildren(ctx);

    if (ctx->done & 1) {
        EgoThTgt *n = (EgoThTgt *)ctx->cur;
        EgoIter sub0;
        EgoIter sub1;

        sub0.cur = &n->position->node;
        sub0.mark = ctx->mark;
        EgoVisitNode(&sub0);

        if (n->nextPath != 0) {
            sub1.cur = &n->link->node;
            sub1.mark = ctx->mark;
            EgoVisitNode(&sub1);
        }

        n->pos.x = n->position->v.x;
        n->pos.y = n->position->v.y;
        n->pos.z = n->position->v.z;
    }
}
