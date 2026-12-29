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

        call_update(&sub30, &node->positionNode->node, ctx->mark);
        call_update(&sub40, &node->rotationNode->node, ctx->mark);
        call_update(&sub50, &node->scaleNode->node, ctx->mark);
        if (node->parent != 0) {
            call_update(&sub60, &node->parent->node, ctx->mark);
        }

        g_ego_rot_mtx_funcs[node->order](node->localRotation, &node->rotationNode->v);
        sceVu0ScaleVector(tmp20, &node->scaleNode->v, node->scaleNode->v.w);
        sceVu0ScaleVector(&node->localMatrix[0], &node->localRotation[0], tmp20[0]);
        sceVu0ScaleVector(&node->localMatrix[1], &node->localRotation[1], tmp20[1]);
        sceVu0ScaleVector(&node->localMatrix[2], &node->localRotation[2], tmp20[2]);
        sceVu0CopyVector(&node->localMatrix[3], &node->positionNode->v);

        if (parent == 0) {
            ego_root_rotation(node);
            sceVu0CopyVector(&node->scale, &node->scaleNode->v);
            sceVu0CopyMatrix(node->worldRotation, node->localRotation);
            sceVu0CopyMatrix(node->worldMatrix, node->localMatrix);
        } else {
            node->rot.x = parent->rot.x + node->rotationNode->v.x;
            node->rot.y = parent->rot.y + node->rotationNode->v.y;
            node->rot.z = parent->rot.z + node->rotationNode->v.z;
            sceVu0MulVector(&node->scale, &parent->scale, &node->scaleNode->v);
            sceVu0MulMatrix(node->worldRotation, parent->worldRotation, node->localRotation);
            sceVu0MulMatrix(node->worldMatrix, parent->worldMatrix, node->localMatrix);
            sceVu0ApplyMatrix(&node->worldMatrix[3], parent->worldRotation, &node->localMatrix[3]);
            OVL_VEC3_ADD(&node->worldMatrix[3], &node->worldMatrix[3], &parent->worldMatrix[3]);
        }
    }
}

void EgoCamMat_visit(EgoIter *ctx)
{
    float target[4];
    float eye[4];

    update_base(ctx);

    if (ctx->done & 1) {
        EgoIter sub20;
        EgoIter sub30;
        EgoCamMat *camera = (EgoCamMat *)ctx->cur;

        sub20.mark = ctx->mark;
        sub20.cur = &camera->targetOffset->node;
        sub20.cur->klass->methods[EGO_NODE_VISIT].visit(&sub20);
        sub20.cur = &camera->eyeOffset->node;
        sub20.cur->klass->methods[EGO_NODE_VISIT].visit(&sub20);

        sub30.mark = ctx->mark;
        sub30.cur = &camera->target->node;
        sub30.cur->klass->methods[EGO_NODE_VISIT].visit(&sub30);
        sub30.cur = &camera->eye->node;
        sub30.cur->klass->methods[EGO_NODE_VISIT].visit(&sub30);

        sceVu0ApplyMatrix(eye, camera->eye->worldMatrix, &camera->eyeOffset->v);
        MsCameraSetRect(camera->id, 1, eye);

        if (camera->flags & 1) {
            target[0] = 0.0f;
            target[1] = 0.0f;
            target[2] = camera->distance;
            target[3] = 1.0f;
            sceVu0ApplyMatrix(target, camera->base.worldMatrix, target);
            sceVu0AddVector(target, eye, target);
        } else {
            sceVu0ApplyMatrix(target, camera->target->worldMatrix, &camera->targetOffset->v);
        }
        sceVu0SubVector(target, target, &camera->point);
        sceVu0ScaleVector(target, target, camera->damp);
        sceVu0AddVector(&camera->point, &camera->point, target);
        MsCameraSetRect(camera->id, 0, &camera->point);
    }
}
