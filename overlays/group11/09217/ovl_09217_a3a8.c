/* Shared 09217/09190 scene node update A (264 B; 09217 @ 0x01B0A3A8). */

#include "ego_th.h"

void EgoThTgt_visit_with_aux(EgoIter *ctx)
{
    EgoNode *self = ctx->cur;

    if (self->mark == ctx->mark) {
        ctx->done = 0;
    } else {
        EgoNode *child = self->last;
        while (child != self) {
            ctx->cur = child;
            child = child->prev;
            ctx->cur->klass->methods[EGO_NODE_VISIT].visit(ctx);
        }
        ctx->cur = self;
        self->mark = ctx->mark;
        ctx->done = 1;
    }

    if (ctx->done & 1) {
        EgoThTgt *n = (EgoThTgt *)ctx->cur;
        EgoIter sub0;
        EgoIter sub1;

        sub0.cur = &n->position->node;
        sub0.mark = ctx->mark;
        sub0.cur->klass->methods[EGO_NODE_VISIT].visit(&sub0);

        if (n->nextPath != 0) {
            sub1.cur = &n->link->node;
            sub1.mark = ctx->mark;
            sub1.cur->klass->methods[EGO_NODE_VISIT].visit(&sub1);
        }

        n->pos.x = n->position->v.x;
        n->pos.y = n->position->v.y;
        n->pos.z = n->position->v.z;
    }
}
