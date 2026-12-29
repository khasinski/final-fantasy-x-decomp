#include "mov_mat.h"
#include "shared/ego/node/node_visit.h"
#include "shared/draw/vu0_overlay.h"

extern void (*OVL_9617_ROT_TBL[])(void *, void *);

extern void sceVu0Normalize(void *, void *);
extern void sceVu0InversMatrix(void *, void *);
extern void sceVu0MulVector(void *, void *, void *);
#ifdef OVL_9617_TAIL_FN
extern void OVL_9617_TAIL_FN(void **);
#endif

/* dst = a * b; returns dst. */
static inline EgoFloat4 *mul_matrix(EgoFloat4 *dst, EgoFloat4 *a, EgoFloat4 *b)
{
    sceVu0MulMatrix(dst, a, b);
    return dst;
}

void OVL_9617_FUNC(EgoIter *visit)
{
    EgoFloat4 mat0[4];
    EgoFloat4 mat1[4];
    EgoFloat4 scale;
    EgoIter m1;
    EgoIter m2;
    EgoIter m3;
    void *tailArg;
    EgoMovMat *mat = (EgoMovMat *)visit->cur;
    EgoStdMat *parent = mat->base.parent;

    EgoVisitChildren(visit);
    if (!(visit->done & 1)) {
        return;
    }

    {
        EgoNode *n = &mat->base.n2->node;
        m1.mark = visit->mark;
        m1.cur = n;
        n->klass->methods[EGO_NODE_VISIT].visit(&m1);
    }

    {
        EgoNode *n = &mat->base.n1->node;
        m2.mark = visit->mark;
        m2.cur = n;
        n->klass->methods[EGO_NODE_VISIT].visit(&m2);
    }

    if (parent != 0) {
        m3.cur = &parent->node;
        m3.mark = visit->mark;
        parent->node.klass->methods[EGO_NODE_VISIT].visit(&m3);
    }

    OVL_9617_ROT_TBL[mat->base.order](mat0, &mat->base.n1->v);
    sceVu0MulMatrix(mat->base.m60, mat->turn, mat0);
    sceVu0ScaleVector(&scale, &mat->base.n2->v, mat->base.n2->v.w * mat->scaleFactor);
    sceVu0ScaleVector(&mat->base.m20[0], &mat->base.m60[0], scale.x);
    sceVu0ScaleVector(&mat->base.m20[1], &mat->base.m60[1], scale.y);
    sceVu0ScaleVector(&mat->base.m20[2], &mat->base.m60[2], scale.z);
    sceVu0CopyVector(&mat->base.m20[3], &mat->position);
    sceVu0MulVector(&mat->base.scale, &parent->scale, &mat->base.n2->v);
    sceVu0MulMatrix(mat->base.mE0, parent->mE0, mat->base.m60);
    sceVu0MulMatrix(mat->base.mA0, parent->mA0, mat->base.m20);
    sceVu0ApplyMatrix(&mat->base.mA0[3], parent->mE0, &mat->base.m20[3]);

    OVL_VEC3_ADD(&mat->base.mA0[3], &mat->base.mA0[3], &parent->mA0[3]);

    if (EGO_MOV_MAT_MOVING(mat) != 0) {
        mat->scaleFactor = mat->newScaleFactor;
        m3.cur = &mat->newParent->node;
        m3.mark = visit->mark;
        m3.cur->klass->methods[EGO_NODE_VISIT].visit(&m3);

        sceVu0InversMatrix(mat0, mat->newParent->mA0);
        mul_matrix(mat1, parent->mE0, mat->turn);
        mul_matrix(mat1, mat1, mat0);
        sceVu0Normalize(&mat->turn[0], &mat1[0]);
        sceVu0Normalize(&mat->turn[1], &mat1[1]);
        sceVu0Normalize(&mat->turn[2], &mat1[2]);
        sceVu0ApplyMatrix(&mat->position, mat0, &mat->base.mA0[3]);
        sceVu0ScaleVector(&mat->position, &mat->position, mat->scaleFactor);
        mat->position.w = 1.0f;
        mat->base.parent = mat->newParent;
        EGO_MOV_MAT_MOVING(mat) = 0;
    }

#ifdef OVL_9617_TAIL_FN
    tailArg = mat->character;
    OVL_9617_TAIL_FN(&tailArg);
#endif
}
