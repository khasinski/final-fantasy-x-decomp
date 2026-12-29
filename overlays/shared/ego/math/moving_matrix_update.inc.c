#include "mov_mat.h"
#include "shared/ego/node/node_visit.h"
#include "shared/draw/vu0_overlay.h"

extern void (*g_ego_rot_mtx_funcs[])(void *, void *);

extern void sceVu0Normalize(void *, void *);
extern void sceVu0InversMatrix(void *, void *);
extern void sceVu0MulVector(void *, void *, void *);
#ifdef MOV_MAT_TAIL_FUNC
extern void MOV_MAT_TAIL_FUNC(void **);
#endif

/* dst = a * b; returns dst. */
static inline EgoFloat4 *mul_matrix(EgoFloat4 *dst, EgoFloat4 *a, EgoFloat4 *b)
{
    sceVu0MulMatrix(dst, a, b);
    return dst;
}

void EgoMovMat_visit(EgoIter *visit)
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
        EgoNode *n = &mat->base.scaleNode->node;
        m1.mark = visit->mark;
        m1.cur = n;
        n->klass->methods[EGO_NODE_VISIT].visit(&m1);
    }

    {
        EgoNode *n = &mat->base.rotationNode->node;
        m2.mark = visit->mark;
        m2.cur = n;
        n->klass->methods[EGO_NODE_VISIT].visit(&m2);
    }

    if (parent != 0) {
        m3.cur = &parent->node;
        m3.mark = visit->mark;
        parent->node.klass->methods[EGO_NODE_VISIT].visit(&m3);
    }

    g_ego_rot_mtx_funcs[mat->base.order](mat0, &mat->base.rotationNode->v);
    sceVu0MulMatrix(mat->base.localRotation, mat->turn, mat0);
    sceVu0ScaleVector(&scale, &mat->base.scaleNode->v, mat->base.scaleNode->v.w * mat->scaleFactor);
    sceVu0ScaleVector(&mat->base.localMatrix[0], &mat->base.localRotation[0], scale.x);
    sceVu0ScaleVector(&mat->base.localMatrix[1], &mat->base.localRotation[1], scale.y);
    sceVu0ScaleVector(&mat->base.localMatrix[2], &mat->base.localRotation[2], scale.z);
    sceVu0CopyVector(&mat->base.localMatrix[3], &mat->position);
    sceVu0MulVector(&mat->base.scale, &parent->scale, &mat->base.scaleNode->v);
    sceVu0MulMatrix(mat->base.worldRotation, parent->worldRotation, mat->base.localRotation);
    sceVu0MulMatrix(mat->base.worldMatrix, parent->worldMatrix, mat->base.localMatrix);
    sceVu0ApplyMatrix(&mat->base.worldMatrix[3], parent->worldRotation, &mat->base.localMatrix[3]);

    OVL_VEC3_ADD(&mat->base.worldMatrix[3], &mat->base.worldMatrix[3], &parent->worldMatrix[3]);

    if (EGO_MOV_MAT_MOVING(mat) != 0) {
        mat->scaleFactor = mat->newScaleFactor;
        m3.cur = &mat->newParent->node;
        m3.mark = visit->mark;
        m3.cur->klass->methods[EGO_NODE_VISIT].visit(&m3);

        sceVu0InversMatrix(mat0, mat->newParent->worldMatrix);
        mul_matrix(mat1, parent->worldRotation, mat->turn);
        mul_matrix(mat1, mat1, mat0);
        sceVu0Normalize(&mat->turn[0], &mat1[0]);
        sceVu0Normalize(&mat->turn[1], &mat1[1]);
        sceVu0Normalize(&mat->turn[2], &mat1[2]);
        sceVu0ApplyMatrix(&mat->position, mat0, &mat->base.worldMatrix[3]);
        sceVu0ScaleVector(&mat->position, &mat->position, mat->scaleFactor);
        mat->position.w = 1.0f;
        mat->base.parent = mat->newParent;
        EGO_MOV_MAT_MOVING(mat) = 0;
    }

#ifdef MOV_MAT_TAIL_FUNC
    tailArg = mat->character;
    MOV_MAT_TAIL_FUNC(&tailArg);
#endif
}
