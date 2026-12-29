#include "scene.h"
#include "shared/ego/node/short_visit.h"

extern void sceVu0InterVector(void *, void *, void *, float);

static inline void visit_node(EgoShortVisit *visit, EgoNode *node, u8 mark)
{
    visit->mark = mark;
    visit->cur = node;
    node->klass->methods[EGO_NODE_VISIT].visitShort(visit);
}

/* Turns the matrix towards the way it moves; the step towards the new direction is `blend`. */
void EgoMovMat_visit(EgoShortVisit *visit)
{
    EgoFloat4 v;
    EgoMovMat *mat = (EgoMovMat *)visit->cur;

    EgoVisitShortChildren(visit);

    if (visit->done & 1) {
        EgoShortVisit source;
        visit_node(&source, &mat->base.positionNode->node, visit->mark);
        visit_node(&source, &mat->velocity->node, visit->mark);

        sceVu0Normalize(&v, &mat->velocity->v);
        sceVu0ScaleVector(&v, &v, -1.0f);
        sceVu0InterVector(&v, &v, &mat->base.localMatrix[2], mat->blend);
        sceVu0Normalize(&mat->base.localMatrix[2], &v);

        v.x = 0.0f;
        v.y = 1.0f;
        v.z = 0.0f;
        v.w = 1.0f;
        sceVu0OuterProduct(&mat->base.localMatrix[0], &v, &mat->base.localMatrix[2]);
        sceVu0OuterProduct(&mat->base.localMatrix[1], &mat->base.localMatrix[2], &mat->base.localMatrix[0]);

        sceVu0CopyMatrix(mat->base.worldMatrix, mat->base.localMatrix);
        sceVu0CopyVector(&mat->base.worldMatrix[3], &mat->base.positionNode->v);
    }
}
