#include "shared/ego/math/vector_copy.h"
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
    m0.cur = &obj->n0->node;
    m0.mark = it->mark;
    m0.cur->klass->methods[EGO_NODE_VISIT].visit(&m0);
    m1.cur = &obj->n1->node;
    m1.mark = it->mark;
    m1.cur->klass->methods[EGO_NODE_VISIT].visit(&m1);
    m2.cur = &obj->n2->node;
    m2.mark = it->mark;
    m2.cur->klass->methods[EGO_NODE_VISIT].visit(&m2);
#ifndef FFX_EFFECT_JP_060
    if (obj->parent != 0) {
        m3.cur = &obj->parent->node;
        m3.mark = it->mark;
        m3.cur->klass->methods[EGO_NODE_VISIT].visit(&m3);
    }
#endif
    g_ego_rot_mtx_funcs[obj->order](obj->m60, &obj->n1->v);
    sceVu0ScaleVector(&scale, &obj->n2->v, obj->n2->v.w);
    sceVu0ScaleVector(&obj->m20[0], &obj->m60[0], scale.x);
    sceVu0ScaleVector(&obj->m20[1], &obj->m60[1], scale.y);
    sceVu0ScaleVector(&obj->m20[2], &obj->m60[2], scale.z);
    sceVu0CopyVector(&obj->m20[3], &obj->n0->v);
    if (parent == 0) {
        /* DEBT(CAST): 128-bit copy (lq/sq); a struct assignment gives ld/sd pairs */
#if defined(_R5900) || defined(__R5900__)
        *(u_long128 *)&obj->rot = *(u_long128 *)&obj->n1->v;
#else
        ego_root_rotation(obj);
#endif
        sceVu0CopyVector(&obj->scale, &obj->n2->v);
        sceVu0CopyMatrix(obj->mE0, obj->m60);
        sceVu0CopyMatrix(obj->mA0, obj->m20);
        return;
    }
    obj->rot.x = parent->rot.x + obj->n1->v.x;
    obj->rot.y = parent->rot.y + obj->n1->v.y;
    obj->rot.z = parent->rot.z + obj->n1->v.z;
    sceVu0MulVector(&obj->scale, &parent->scale, &obj->n2->v);
    sceVu0MulMatrix(obj->mE0, parent->mE0, obj->m60);
    sceVu0MulMatrix(obj->mA0, parent->mA0, obj->m20);
    sceVu0ApplyMatrix(&obj->mA0[3], parent->mE0, &obj->m20[3]);
    ego_vec3_add(&obj->mA0[3], &obj->mA0[3], &parent->mA0[3]);
}
