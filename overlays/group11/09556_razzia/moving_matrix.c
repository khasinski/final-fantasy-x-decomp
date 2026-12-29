#include "attack_objects.h"
#include "shared/ego/node/node_visit.h"
#include "shared/battle/resident_api.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

extern void sceVu0InterVector(void *, void *, void *, float);

static inline void visit_node(EgoNode *node, u8 mark)
{
    EgoIter m;
    m.mark = mark;
    m.cur = node;
    EgoVisitNode(&m);
}

static inline float horizontal_length(EgoFloat4 *v)
{
    float len;
    OVL_LENGTH_XZ(len, v);
    return len;
}

void EgoMovMat_visit(EgoIter *visit)
{
    RazziaSpan *n = (RazziaSpan *)visit->cur;

    EgoVisitChildren(visit);
    if (visit->done & 1) {
        EgoFloat4 v;
        float length;

        visit_node(&n->base.positionNode->node, visit->mark);
        visit_node(&n->end->node, visit->mark);
        visit_node(&n->base.scaleNode->node, visit->mark);

        sceVu0SubVector(&v, &n->end->v, &n->base.positionNode->v);
        length = VU0_KE_LENGTH_XYZ(&v);
        sceVu0Normalize(&v, &v);
        if (n->horizontal) {
            length *= horizontal_length(&v);
            v.y = 0.0f;
            sceVu0Normalize(&v, &v);
        }
        sceVu0ScaleVector(&v, &v, -1.0f);
        sceVu0InterVector(&v, &v, &n->base.localMatrix[2], n->blend);
        sceVu0Normalize(&n->base.localMatrix[2], &v);

        v.x = 0.0f;
        v.y = 1.0f;
        v.z = 0.0f;
        v.w = 1.0f;
        sceVu0OuterProduct(&n->base.localMatrix[0], &v, &n->base.localMatrix[2]);
        sceVu0OuterProduct(&n->base.localMatrix[1], &n->base.localMatrix[2], &n->base.localMatrix[0]);

        sceVu0CopyVector(&n->base.scale, &n->base.scaleNode->v);
        sceVu0ScaleVector(&v, &n->base.scale, n->base.scale.w);
        sceVu0ScaleVector(&n->base.localMatrix[0], &n->base.localMatrix[0], v.x);
        sceVu0ScaleVector(&n->base.localMatrix[1], &n->base.localMatrix[1], v.y);
        sceVu0ScaleVector(&n->base.localMatrix[2], &n->base.localMatrix[2], v.z * length * 0.05f);
        sceVu0CopyMatrix(n->base.worldMatrix, n->base.localMatrix);
        sceVu0CopyVector(&n->base.worldMatrix[3], &n->base.positionNode->v);
    }
}
