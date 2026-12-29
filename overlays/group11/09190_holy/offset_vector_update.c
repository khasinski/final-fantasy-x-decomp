#include "shared/ego/math/ofs_vec.h"

extern void EgoVec_visit(EgoOfsVecVisit *);

void EgoOfsVec_visit(register EgoOfsVecVisit *ctx)
{
    EgoOfsVec *n;
    EgoVec *source;
    EgoIter sub;

    EgoVec_visit(ctx);
    if (!(ctx->done & 1)) {
        return;
    }
    n = ctx->node;
    source = n->source;
    sub.mark = ctx->mark;
    sub.cur = &n->source->node;
    sub.cur->klass->methods[EGO_NODE_VISIT].visit(&sub);
    n->position.v.x = source->v.x + n->offset[0];
    n->position.v.y = source->v.y + n->offset[1];
    n->position.v.z = source->v.z + n->offset[2];
}
