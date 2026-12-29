#include "beam.h"
#include "shared/ego/node/short_visit.h"
#include "shared/battle/resident_api.h"

extern void sceVu0InterVector(void *, void *, void *, float);

static inline void visit_node(EgoNode *node, u8 mark)
{
    EgoShortVisit m;
    m.mark = mark;
    m.cur = node;
    EgoVisitShortNode(node, &m);
}

void EgoMovMat_visit(EgoShortVisit *visit)
{
    EgoFloat4 v;
    BeamSpan *n = (BeamSpan *)visit->cur;

    EgoVisitShortChildren(visit);
    if (visit->done & 1) {
        visit_node(&n->base.n0->node, visit->mark);
        visit_node(&n->end->node, visit->mark);
        visit_node(&n->base.n2->node, visit->mark);

        sceVu0SubVector(&v, &n->end->v, &n->base.n0->v);
        sceVu0Normalize(&v, &v);
        sceVu0ScaleVector(&v, &v, -1.0f);
        sceVu0InterVector(&v, &v, &n->base.m20[2], n->blend);
        sceVu0Normalize(&n->base.m20[2], &v);

        v.x = 0.0f;
        v.y = 1.0f;
        v.z = 0.0f;
        v.w = 1.0f;
        sceVu0OuterProduct(&n->base.m20[0], &v, &n->base.m20[2]);
        sceVu0OuterProduct(&n->base.m20[1], &n->base.m20[2], &n->base.m20[0]);

        sceVu0CopyVector(&n->base.scale, &n->base.n2->v);
        sceVu0ScaleVector(&v, &n->base.scale, n->base.scale.w);
        sceVu0ScaleVector(&n->base.m20[0], &n->base.m20[0], v.x);
        sceVu0ScaleVector(&n->base.m20[1], &n->base.m20[1], v.y);
        sceVu0ScaleVector(&n->base.m20[2], &n->base.m20[2], v.z);
        sceVu0CopyMatrix(n->base.mA0, n->base.m20);
        sceVu0CopyVector(&n->base.mA0[3], &n->base.n0->v);
    }
}
