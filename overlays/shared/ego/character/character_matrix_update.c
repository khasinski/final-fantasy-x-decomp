#include "shared/ego/math/vector_copy.h"
#include "shared/particle/beam/energy_ray_scene.h"
#include "shared/battle/resident_api.h"

extern void (*g_ego_rot_mtx_funcs[])(EgoFloat4 *, EgoInt4 *);
void EgoMat_visit(EgoChrMatVisit *);
void ego_vec3_add(EgoFloat4 *, EgoFloat4 *, EgoFloat4 *);
void sceVu0MulVector(void *, void *, void *);

void EgoChrMat_visit(register EgoChrMatVisit *visit)
{
    EgoStdMat *node = visit->node;
    EgoStdMat *parent = node->parent;
    float vec[4] __attribute__((aligned(16)));

    EgoMat_visit(visit);
    if ((u8)(visit->done & 1) == 0) {
        return;
    }
    {
        EgoIter c;
        c.cur = &node->positionNode->node;
        c.mark = visit->mark;
        c.cur->klass->methods[EGO_NODE_VISIT].visit(&c);
    }
    {
        EgoIter c;
        c.cur = &node->rotationNode->node;
        c.mark = visit->mark;
        c.cur->klass->methods[EGO_NODE_VISIT].visit(&c);
    }
    {
        EgoIter c;
        c.cur = &node->scaleNode->node;
        c.mark = visit->mark;
        c.cur->klass->methods[EGO_NODE_VISIT].visit(&c);
    }
    if (node->parent != 0) {
        EgoIter c;
        c.cur = &node->parent->node;
        c.mark = visit->mark;
        c.cur->klass->methods[EGO_NODE_VISIT].visit(&c);
    }
    g_ego_rot_mtx_funcs[node->order](node->localRotation, &node->rotationNode->v);
    sceVu0ScaleVector(vec, &node->scaleNode->v, node->scaleNode->v.w * 0.001f);
    sceVu0ScaleVector(node->localMatrix, node->localRotation, vec[0]);
    sceVu0ScaleVector(&node->localMatrix[1], &node->localRotation[1], vec[1]);
    sceVu0ScaleVector(&node->localMatrix[2], &node->localRotation[2], vec[2]);
    sceVu0CopyVector(&node->localMatrix[3], &node->positionNode->v);
    if (parent == 0) {
#if defined(_R5900) || defined(__R5900__)
        *(u_long128 *)&node->rot = *(u_long128 *)&node->rotationNode->v;
#else
        ego_root_rotation(node);
#endif
        sceVu0CopyVector(&node->scale, &node->scaleNode->v);
        node->scale.w *= 1000.0f;
        sceVu0CopyMatrix(node->worldRotation, node->localRotation);
        sceVu0CopyMatrix(node->worldMatrix, node->localMatrix);
    } else {
        node->rot.x = parent->rot.x + node->rotationNode->v.x;
        node->rot.y = parent->rot.y + node->rotationNode->v.y;
        node->rot.z = parent->rot.z + node->rotationNode->v.z;
        sceVu0MulVector(&node->scale, &parent->scale, &node->scaleNode->v);
        node->scale.w *= 1000.0f;
        sceVu0MulMatrix(node->worldRotation, parent->worldRotation, node->localRotation);
        sceVu0MulMatrix(node->worldMatrix, parent->worldMatrix, node->localMatrix);
        sceVu0ApplyMatrix(&node->worldMatrix[3], parent->worldRotation, &node->localMatrix[3]);
        ego_vec3_add(&node->worldMatrix[3], &node->worldMatrix[3], &parent->worldMatrix[3]);
    }
}
