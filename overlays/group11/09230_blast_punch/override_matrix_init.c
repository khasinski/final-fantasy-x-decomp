#include "ego_ovr_mat.h"
#include "shared/ego/node/attach.h"

#include "shared/battle/resident_api.h"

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
    sptr chr;
    EgoFloat4 *boneMtx;
    int bone;

    EgoAttachNode(&n->base.node, arg->parent, &g_ego_ovr_mat_class);

    chr = arg->chr;
    boneMtx = n->boneMtx;
    n->chr = chr;
    n->base.positionNode = arg->pos;
    bone = arg->bone;
    n->fading = 0;
    n->bone = bone;
    n->relative = 0;
    {
        float one = 1.0f;
        n->alpha = one;
        n->base.rotationNode = arg->rot;
        n->base.scaleNode = arg->scale;
        n->modelPart = arg->modelPart;
        Ch_ElemGetMatrix((struct Chr *)chr, bone, boneMtx);
        scale_vec_1e6(boneMtx);
        scale_vec_1e6(&n->boneMtx[1]);
        scale_vec_1e6(&n->boneMtx[2]);
        sceVu0CopyVector(&n->boneOrigin, &n->boneMtx[3]);
        n->base.worldRotation[3].w = one;
    }
    n->base.worldRotation[3].y = 0.0f;
    n->base.worldRotation[3].x = 0.0f;
    n->base.worldRotation[3].z = 0.0f;
}
