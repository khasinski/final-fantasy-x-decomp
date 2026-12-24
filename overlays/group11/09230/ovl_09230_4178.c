#include "ego_ovr_mat.h"

#include "ovl_resident.h"

typedef struct EgoOvrMatInit {
    EgoOvrMat *node;
    EgoNode *parent;
    EgoVec *pos;
    EgoIVec *rot;
    EgoVec *scale;
    sptr chr;                   /* handle, a Chr * */
    int bone;
    int modelPart;
} EgoOvrMatInit;

extern EgoClass g_ego_ovr_mat_class; /* EgoOvrMat */

static inline void *scale_vec_1e6(void *v)
{
    sceVu0ScaleVector(v, v, 1000000.0f);
    return v;
}

void EgoOvrMat_init(EgoOvrMatInit *arg)
{
    EgoOvrMat *n = arg->node;
    EgoNode *p = arg->parent;
    sptr chr;
    EgoFloat4 *boneMtx;
    int bone;

    n->base.node.klass = &g_ego_ovr_mat_class;
    n->base.node.mark = 0xFF;
    n->base.node.last = &n->base.node;
    n->base.node.first = &n->base.node;
    n->base.node.parent = p;
    n->base.node.b1B = 0;
    if (p != 0) {
        n->base.node.next = p;
        n->base.node.prev = p->last;
        if (p->last == p) {
            p->first = &n->base.node;
        } else {
            p->last->next = &n->base.node;
        }
        p->last = &n->base.node;
        p->count += 1;
    }

    chr = arg->chr;
    boneMtx = n->boneMtx;
    n->chr = chr;
    n->base.n0 = arg->pos;
    bone = arg->bone;
    n->fading = 0;
    n->bone = bone;
    n->relative = 0;
    {
        float one = 1.0f;
        n->alpha = one;
        n->base.n1 = arg->rot;
        n->base.n2 = arg->scale;
        n->modelPart = arg->modelPart;
        Ch_ElemGetMatrix((struct Chr *)chr, bone, boneMtx);
        scale_vec_1e6(boneMtx);
        scale_vec_1e6(&n->boneMtx[1]);
        scale_vec_1e6(&n->boneMtx[2]);
        sceVu0CopyVector(&n->boneOrigin, &n->boneMtx[3]);
        n->base.mE0[3].w = one;
    }
    n->base.mE0[3].y = 0.0f;
    n->base.mE0[3].x = 0.0f;
    n->base.mE0[3].z = 0.0f;
}
