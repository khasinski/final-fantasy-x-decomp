#include "vector_copy.h"
#include "shared/ego/effect_scheduler.h"

/* F2 TU rank 31: EgoStdMat transform update (node visit). Compiled with -O0. */

extern void (*g_ego_rot_mtx_funcs[])(EgoFloat4 *m, EgoInt4 *ang);   /* euler-to-matrix, by EgoStdMat.order */

void EgoMat_visit(EgoIter *it);
void ego_vec3_add(EgoFloat4 *dst, EgoFloat4 *a, EgoFloat4 *b);

void EgoStdMat_visit(register EgoIter *it)
{
    EgoStdMat *obj = (EgoStdMat *)it->cur;
    EgoStdMat *parent = obj->parent;
    EgoFloat4 scale;
    EgoIter m0;
    EgoIter m1;
    EgoIter m2;
#ifndef FFX_EFFECT_JP_060
    EgoIter m3;
#endif

    EgoMat_visit(it);
    if (!(it->done & 1)) {
        return;
    }
    m0.cur = &obj->positionNode->node;
    m0.mark = it->mark;
    m0.cur->klass->methods[EGO_NODE_VISIT].visit(&m0);
    m1.cur = &obj->rotationNode->node;
    m1.mark = it->mark;
    m1.cur->klass->methods[EGO_NODE_VISIT].visit(&m1);
    m2.cur = &obj->scaleNode->node;
    m2.mark = it->mark;
    m2.cur->klass->methods[EGO_NODE_VISIT].visit(&m2);
#ifndef FFX_EFFECT_JP_060
    if (obj->parent != 0) {
        m3.cur = &obj->parent->node;
        m3.mark = it->mark;
        m3.cur->klass->methods[EGO_NODE_VISIT].visit(&m3);
    }
#endif
    g_ego_rot_mtx_funcs[obj->order](obj->localRotation, &obj->rotationNode->v);
    sceVu0ScaleVector(&scale, &obj->scaleNode->v, obj->scaleNode->v.w);
    sceVu0ScaleVector(&obj->localMatrix[0], &obj->localRotation[0], scale.x);
    sceVu0ScaleVector(&obj->localMatrix[1], &obj->localRotation[1], scale.y);
    sceVu0ScaleVector(&obj->localMatrix[2], &obj->localRotation[2], scale.z);
    sceVu0CopyVector(&obj->localMatrix[3], &obj->positionNode->v);
    if (parent == 0) {
        /* DEBT(CAST): 128-bit copy (lq/sq); a struct assignment gives ld/sd pairs */
#if defined(_R5900) || defined(__R5900__)
        *(u_long128 *)&obj->rot = *(u_long128 *)&obj->rotationNode->v;
#else
        ego_root_rotation(obj);
#endif
        sceVu0CopyVector(&obj->scale, &obj->scaleNode->v);
        sceVu0CopyMatrix(obj->worldRotation, obj->localRotation);
        sceVu0CopyMatrix(obj->worldMatrix, obj->localMatrix);
        return;
    }
    obj->rot.x = parent->rot.x + obj->rotationNode->v.x;
    obj->rot.y = parent->rot.y + obj->rotationNode->v.y;
    obj->rot.z = parent->rot.z + obj->rotationNode->v.z;
    sceVu0MulVector(&obj->scale, &parent->scale, &obj->scaleNode->v);
    sceVu0MulMatrix(obj->worldRotation, parent->worldRotation, obj->localRotation);
    sceVu0MulMatrix(obj->worldMatrix, parent->worldMatrix, obj->localMatrix);
    sceVu0ApplyMatrix(&obj->worldMatrix[3], parent->worldRotation, &obj->localMatrix[3]);
    ego_vec3_add(&obj->worldMatrix[3], &obj->worldMatrix[3], &parent->worldMatrix[3]);
}
