#include "shared/ego/math/vector_copy.h"
#include "shared/particle/beam/energy_ray_scene.h"
#include "shared/battle/resident_api.h"

extern void (*g_ego_rot_mtx_funcs[])(EgoFloat4 *, EgoInt4 *);
void EgoMat_visit(EgoChrMatVisit *);
void ego_vec3_add(EgoFloat4 *, EgoFloat4 *, EgoFloat4 *);
void sceVu0MulVector(void *, void *, void *);

void EgoChrMat_visit(register EgoChrMatVisit *arg)
{
    EgoStdMat *node = arg->node;
    EgoStdMat *parent = node->parent;
    float vec[4] __attribute__((aligned(16)));

    EgoMat_visit(arg);
    if ((u8)(arg->done & 1) == 0) {
        return;
    }
    {
        EgoIter c;
        c.cur = &node->n0->node;
        c.mark = arg->mark;
        c.cur->klass->methods[EGO_NODE_VISIT].visit(&c);
    }
    {
        EgoIter c;
        c.cur = &node->n1->node;
        c.mark = arg->mark;
        c.cur->klass->methods[EGO_NODE_VISIT].visit(&c);
    }
    {
        EgoIter c;
        c.cur = &node->n2->node;
        c.mark = arg->mark;
        c.cur->klass->methods[EGO_NODE_VISIT].visit(&c);
    }
    if (node->parent != 0) {
        EgoIter c;
        c.cur = &node->parent->node;
        c.mark = arg->mark;
        c.cur->klass->methods[EGO_NODE_VISIT].visit(&c);
    }
    g_ego_rot_mtx_funcs[node->order](node->m60, &node->n1->v);
    sceVu0ScaleVector(vec, &node->n2->v, node->n2->v.w * 0.001f);
    sceVu0ScaleVector(node->m20, node->m60, vec[0]);
    sceVu0ScaleVector(&node->m20[1], &node->m60[1], vec[1]);
    sceVu0ScaleVector(&node->m20[2], &node->m60[2], vec[2]);
    sceVu0CopyVector(&node->m20[3], &node->n0->v);
    if (parent == 0) {
#if defined(_R5900) || defined(__R5900__)
        *(u_long128 *)&node->rot = *(u_long128 *)&node->n1->v;
#else
        ego_root_rotation(node);
#endif
        sceVu0CopyVector(&node->scale, &node->n2->v);
        node->scale.w *= 1000.0f;
        sceVu0CopyMatrix(node->mE0, node->m60);
        sceVu0CopyMatrix(node->mA0, node->m20);
    } else {
        node->rot.x = parent->rot.x + node->n1->v.x;
        node->rot.y = parent->rot.y + node->n1->v.y;
        node->rot.z = parent->rot.z + node->n1->v.z;
        sceVu0MulVector(&node->scale, &parent->scale, &node->n2->v);
        node->scale.w *= 1000.0f;
        sceVu0MulMatrix(node->mE0, parent->mE0, node->m60);
        sceVu0MulMatrix(node->mA0, parent->mA0, node->m20);
        sceVu0ApplyMatrix(&node->mA0[3], parent->mE0, &node->m20[3]);
        ego_vec3_add(&node->mA0[3], &node->mA0[3], &parent->mA0[3]);
    }
}
