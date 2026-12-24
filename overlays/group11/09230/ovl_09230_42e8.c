/* PAL 0x01B042E8: motion node update. */
#include "ego_ovr_mat.h"
#include "ovl_resident.h"

typedef float Vector[4];
typedef Vector Matrix[4];

extern void (*g_ego_rot_mtx_funcs[])(void *, void *);
extern void Ch_ModelSetAlpha(struct Chr *chr, s32 i, float v);
extern void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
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
    EgoNode *self = ctx->cur;
    if (self->mark == ctx->mark) {
        ctx->done = 0;
    } else {
        EgoNode *child = self->last;
        while (child != self) {
            ctx->cur = child;
            child = child->prev;
            ctx->cur->klass->methods[EGO_NODE_VISIT].visit(ctx);
        }
        ctx->cur = self;
        self->mark = ctx->mark;
        ctx->done = 1;
    }

    if (ctx->done & 1) {
        EgoOvrMat *m = (EgoOvrMat *)ctx->cur;
        pos.cur = &m->base.n0->node;
        pos.mark = ctx->mark;
        pos.cur->klass->methods[EGO_NODE_VISIT].visit(&pos);
        rotation.cur = &m->base.n1->node;
        rotation.mark = ctx->mark;
        rotation.cur->klass->methods[EGO_NODE_VISIT].visit(&rotation);
        scaling.cur = &m->base.n2->node;
        scaling.mark = ctx->mark;
        scaling.cur->klass->methods[EGO_NODE_VISIT].visit(&scaling);
        if (m->fading) {
            int elapsed = m->fadeFrame;
            m->fadeFrame = elapsed + 1;
            m->alpha = m->alphaFrom + m->alphaDelta * elapsed / m->fadeFrames;
            if (elapsed >= m->fadeFrames) {
                m->fading = 0;
                m->alpha = m->alphaFrom + m->alphaDelta;
            }
            Ch_ModelSetAlpha(m->chr, m->modelPart, m->alpha);
        }
        g_ego_rot_mtx_funcs[m->base.order](m->base.m60, &m->base.n1->v);
        sceVu0CopyVector(&m->base.scale, &m->base.n2->v);
        if (m->relative) {
            sceVu0CopyVector(&m->boneMtx[3], &m->boneOrigin);
            scale_tenth(mats[0], &m->boneMtx[0]);
            scale_tenth(mats[1], &m->boneMtx[1]);
            scale_tenth(mats[2], &m->boneMtx[2]);
            sceVu0CopyVector(mats[3], &m->boneMtx[3]);
            sceVu0ApplyMatrix(&m->boneMtx[3], mats, &m->base.n0->v);
        } else {
            m->boneMtx[3].x = m->base.n0->v.x;
            m->boneMtx[3].y = m->base.n0->v.y;
            m->boneMtx[3].z = m->base.n0->v.z;
        }
        mul_mtx_ret(mats[4], m->boneMtx, m->base.m60);
        sceVu0ScaleVector(scale, &m->base.n2->v, m->base.n2->v.w);
        norm_ret(&m->base.mE0[0], mats[4]);
        sceVu0ScaleVector(&m->base.mA0[0], &m->base.mE0[0], scale[0]);
        sceVu0Normalize(&m->base.mE0[1], mats[5]);
        sceVu0ScaleVector(&m->base.mA0[1], &m->base.mE0[1], scale[1]);
        sceVu0Normalize(&m->base.mE0[2], mats[6]);
        sceVu0ScaleVector(&m->base.mA0[2], &m->base.mE0[2], scale[2]);
        sceVu0CopyVector(&m->base.mA0[3], mats[7]);
        sceVu0InversMatrix(mats, Ch_GetRootGlobalMatrix(m->chr, 0));
        sceVu0MulMatrix(m->replaceMtx, mats, mats[4]);
        m->replaceMtx[3].x *= 1000000.0f;
        m->replaceMtx[3].y *= 1000000.0f;
        m->replaceMtx[3].z *= 1000000.0f;
        Ch_ElemSetReplaceMatrix(m->chr, m->bone, m->replaceMtx);
    }
}
