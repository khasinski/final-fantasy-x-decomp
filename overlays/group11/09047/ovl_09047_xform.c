#include "p6_overlay.h"

/* F2 TU rank 31: EgoStdMat transform update (node visit). Compiled with -O0. */

extern void (*D_01B026F0[])(EgoFloat4 *m, EgoInt4 *ang);   /* euler-to-matrix, by EgoStdMat.order */

void func_01B09B18(EgoIter *it);
void func_01B09D00(EgoFloat4 *dst, EgoFloat4 *a, EgoFloat4 *b);

void func_01B09630(register EgoIter *it)
{
    EgoStdMat *obj = (EgoStdMat *)it->cur;
    EgoStdMat *parent = obj->u120.p.parent;
    EgoFloat4 scale;
    EgoIter m0;
    EgoIter m1;
    EgoIter m2;
    EgoIter m3;

    func_01B09B18(it);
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
    if (obj->u120.p.parent != 0) {
        m3.cur = &obj->u120.p.parent->node;
        m3.mark = it->mark;
        m3.cur->klass->methods[EGO_NODE_VISIT].visit(&m3);
    }
    D_01B026F0[obj->order](obj->m60, &obj->n1->v);
    sceVu0ScaleVector(&scale, &obj->n2->v, obj->n2->v.w);
    sceVu0ScaleVector(&obj->m20[0], &obj->m60[0], scale.x);
    sceVu0ScaleVector(&obj->m20[1], &obj->m60[1], scale.y);
    sceVu0ScaleVector(&obj->m20[2], &obj->m60[2], scale.z);
    sceVu0CopyVector(&obj->m20[3], &obj->n0->v);
    if (parent == 0) {
        /* DEBT(CAST): 128-bit copy (lq/sq); a struct assignment gives ld/sd pairs */
        *(u_long128 *)&obj->u120.rot = *(u_long128 *)&obj->n1->v;
        sceVu0CopyVector(&obj->scale, &obj->n2->v);
        sceVu0CopyMatrix(obj->mE0, obj->m60);
        sceVu0CopyMatrix(obj->mA0, obj->m20);
        return;
    }
    obj->u120.rot.x = parent->u120.rot.x + obj->n1->v.x;
    obj->u120.rot.y = parent->u120.rot.y + obj->n1->v.y;
    obj->u120.rot.z = parent->u120.rot.z + obj->n1->v.z;
    sceVu0MulVector(&obj->scale, &parent->scale, &obj->n2->v);
    sceVu0MulMatrix(obj->mE0, parent->mE0, obj->m60);
    sceVu0MulMatrix(obj->mA0, parent->mA0, obj->m20);
    sceVu0ApplyMatrix(&obj->mA0[3], parent->mE0, &obj->m20[3]);
    func_01B09D00(&obj->mA0[3], &obj->mA0[3], &parent->mA0[3]);
}
