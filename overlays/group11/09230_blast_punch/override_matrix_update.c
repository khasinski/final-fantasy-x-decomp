/* PAL 0x01B042E8: motion node update. */
#include "ego_ovr_mat.h"
#include "shared/ego/node/node_visit.h"
#include "shared/battle/resident_api.h"

typedef float Vector[4];
typedef Vector Matrix[4];

extern void (*g_ego_rot_mtx_funcs[])(void *, void *);
extern void Ch_ModelSetAlpha(struct Chr *chr, s32 i, float v);
extern void Ch_ElemSetReplaceMatrix(struct Chr *chr, s32 i, void *v);

static __inline__ void *scale_tenth(void *dst, void *src)
{
    sceVu0ScaleVector(dst, src, 0.1f);
    return dst;
}

static __inline__ void *mul_mtx_ret(void *dst, void *a, void *b)
{
    sceVu0MulMatrix(dst, a, b);
    return dst;
}

static __inline__ void *norm_ret(void *dst, void *src)
{
    sceVu0Normalize(dst, src);
    return src;
}

void EgoOvrMat_visit(EgoIter *ctx)
{
    Vector mats[8];
    Vector scale;
    EgoIter pos, rotation, scaling;

    EgoVisitChildren(ctx);

    if (ctx->done & 1) {
        EgoOvrMat *m = (EgoOvrMat *)ctx->cur;
        pos.cur = &m->base.positionNode->node;
        pos.mark = ctx->mark;
        EgoVisitNode(&pos);
        rotation.cur = &m->base.rotationNode->node;
        rotation.mark = ctx->mark;
        EgoVisitNode(&rotation);
        scaling.cur = &m->base.scaleNode->node;
        scaling.mark = ctx->mark;
        EgoVisitNode(&scaling);
        if (m->fading) {
            int elapsed = m->fadeFrame;
            m->fadeFrame = elapsed + 1;
            m->alpha = m->alphaFrom + m->alphaDelta * elapsed / m->fadeFrames;
            if (elapsed >= m->fadeFrames) {
                m->fading = 0;
                m->alpha = m->alphaFrom + m->alphaDelta;
            }
            Ch_ModelSetAlpha((struct Chr *)m->chr, m->modelPart, m->alpha);
        }
        g_ego_rot_mtx_funcs[m->base.order](m->base.localRotation, &m->base.rotationNode->v);
        sceVu0CopyVector(&m->base.scale, &m->base.scaleNode->v);
        if (m->relative) {
            sceVu0CopyVector(&m->boneMtx[3], &m->boneOrigin);
            scale_tenth(mats[0], &m->boneMtx[0]);
            scale_tenth(mats[1], &m->boneMtx[1]);
            scale_tenth(mats[2], &m->boneMtx[2]);
            sceVu0CopyVector(mats[3], &m->boneMtx[3]);
            sceVu0ApplyMatrix(&m->boneMtx[3], mats, &m->base.positionNode->v);
        } else {
            m->boneMtx[3].x = m->base.positionNode->v.x;
            m->boneMtx[3].y = m->base.positionNode->v.y;
            m->boneMtx[3].z = m->base.positionNode->v.z;
        }
        mul_mtx_ret(mats[4], m->boneMtx, m->base.localRotation);
        sceVu0ScaleVector(scale, &m->base.scaleNode->v, m->base.scaleNode->v.w);
        norm_ret(&m->base.worldRotation[0], mats[4]);
        sceVu0ScaleVector(&m->base.worldMatrix[0], &m->base.worldRotation[0], scale[0]);
        sceVu0Normalize(&m->base.worldRotation[1], mats[5]);
        sceVu0ScaleVector(&m->base.worldMatrix[1], &m->base.worldRotation[1], scale[1]);
        sceVu0Normalize(&m->base.worldRotation[2], mats[6]);
        sceVu0ScaleVector(&m->base.worldMatrix[2], &m->base.worldRotation[2], scale[2]);
        sceVu0CopyVector(&m->base.worldMatrix[3], mats[7]);
        sceVu0InversMatrix(mats, Ch_GetRootGlobalMatrix((struct Chr *)m->chr, 0));
        sceVu0MulMatrix(m->replaceMtx, mats, mats[4]);
        m->replaceMtx[3].x *= 1000000.0f;
        m->replaceMtx[3].y *= 1000000.0f;
        m->replaceMtx[3].z *= 1000000.0f;
        Ch_ElemSetReplaceMatrix((struct Chr *)m->chr, m->bone, m->replaceMtx);
    }
}
