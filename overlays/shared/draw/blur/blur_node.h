#ifndef FFX_BLUR_NODE_H
#define FFX_BLUR_NODE_H

#include "shared/ego/effect_scheduler.h"
#include "shared/color/color_and_scalar_fade.h"
#include "shared/ego/transform_node_init.h"

typedef EgoVec BlurPositionNode;

typedef struct {
    EgoNode node;
    u8 pad1C[4];
    ColorAndScalarChannels fade;
    BlurPositionNode *position;
    ComponentTransformNode *transform;
    u8 bufferOffset; /* Added to the current draw buffer index, modulo two. */
} BlurNode;

typedef struct {
    BlurNode *object;
    void *parent;
    BlurPositionNode *position;
    ComponentTransformNode *transform;
} BlurNodeInit;

static inline void initBlurFade(BlurNode *node)
{
    node->fade.currentColor[0] = node->fade.currentColor[1] = node->fade.currentColor[2] = 64.0f;
    node->fade.currentColor[3] = 0.0f;
    node->fade.targetColor[0] = node->fade.targetColor[1] = node->fade.targetColor[2] = 128.0f;
    node->fade.targetColor[3] = 64.0f;
    node->fade.currentScalar = 1.0f;
    node->fade.targetScalar = 0.9f;
}

#endif
