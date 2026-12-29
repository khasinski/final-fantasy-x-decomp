#include "shared/ego/math/cam_mat.h"
#include "shared/ego/math/vector_copy.h"
#include "shared/ego/node/node_visit.h"
#include "shared/battle/resident_api.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

extern void (*g_ego_rot_mtx_funcs[])(EgoFloat4 *, EgoInt4 *);
void MsCameraSetRect(int camera, int idx, void *v);

static inline void call_update(EgoIter *sub, EgoNode *node, u8 mark)
{
    sub->mark = mark;
    sub->cur = node;
    EgoVisitNode(sub);
}

static inline void update_base(EgoIter *ctx)
{
    EgoStdMat *node = &((EgoCamMat *)ctx->cur)->base;
    EgoStdMat *parent = node->parent;

    EgoVisitChildren(ctx);
    if (ctx->done & 1) {
        float tmp20[4];
        EgoIter sub30;
        EgoIter sub40;
        EgoIter sub50;
        EgoIter sub60;

        call_update(&sub30, &node->n0->node, ctx->mark);
        call_update(&sub40, &node->n1->node, ctx->mark);
        call_update(&sub50, &node->n2->node, ctx->mark);
        if (node->parent != 0) {
            call_update(&sub60, &node->parent->node, ctx->mark);
        }

        g_ego_rot_mtx_funcs[node->order](node->m60, &node->n1->v);
        sceVu0ScaleVector(tmp20, &node->n2->v, node->n2->v.w);
        sceVu0ScaleVector(&node->m20[0], &node->m60[0], tmp20[0]);
        sceVu0ScaleVector(&node->m20[1], &node->m60[1], tmp20[1]);
        sceVu0ScaleVector(&node->m20[2], &node->m60[2], tmp20[2]);
        sceVu0CopyVector(&node->m20[3], &node->n0->v);

        if (parent == 0) {
            ego_root_rotation(node);
            sceVu0CopyVector(&node->scale, &node->n2->v);
            sceVu0CopyMatrix(node->mE0, node->m60);
            sceVu0CopyMatrix(node->mA0, node->m20);
        } else {
            node->rot.x = parent->rot.x + node->n1->v.x;
            node->rot.y = parent->rot.y + node->n1->v.y;
            node->rot.z = parent->rot.z + node->n1->v.z;
            sceVu0MulVector(&node->scale, &parent->scale, &node->n2->v);
            sceVu0MulMatrix(node->mE0, parent->mE0, node->m60);
            sceVu0MulMatrix(node->mA0, parent->mA0, node->m20);
            sceVu0ApplyMatrix(&node->mA0[3], parent->mE0, &node->m20[3]);
            OVL_VEC3_ADD(&node->mA0[3], &node->mA0[3], &parent->mA0[3]);
        }
    }
}

void EgoCamMat_visit(EgoIter *ctx)
{
    float v0[4];
    float v10[4];

    update_base(ctx);

    if (ctx->done & 1) {
        EgoIter sub20;
        EgoIter sub30;
        EgoCamMat *n = (EgoCamMat *)ctx->cur;

        sub20.mark = ctx->mark;
        sub20.cur = &n->targetOffset->node;
        sub20.cur->klass->methods[EGO_NODE_VISIT].visit(&sub20);
        sub20.cur = &n->eyeOffset->node;
        sub20.cur->klass->methods[EGO_NODE_VISIT].visit(&sub20);

        sub30.mark = ctx->mark;
        sub30.cur = &n->target->node;
        sub30.cur->klass->methods[EGO_NODE_VISIT].visit(&sub30);
        sub30.cur = &n->eye->node;
        sub30.cur->klass->methods[EGO_NODE_VISIT].visit(&sub30);

        sceVu0ApplyMatrix(v10, n->eye->mA0, &n->eyeOffset->v);
        MsCameraSetRect(n->id, 1, v10);

        if (n->flags & 1) {
            v0[0] = 0.0f;
            v0[1] = 0.0f;
            v0[2] = n->distance;
            v0[3] = 1.0f;
            sceVu0ApplyMatrix(v0, n->base.mA0, v0);
            sceVu0AddVector(v0, v10, v0);
        } else {
            sceVu0ApplyMatrix(v0, n->target->mA0, &n->targetOffset->v);
        }
        sceVu0SubVector(v0, v0, &n->point);
        sceVu0ScaleVector(v0, v0, n->damp);
        sceVu0AddVector(&n->point, &n->point, v0);
        MsCameraSetRect(n->id, 0, &n->point);
    }
}
