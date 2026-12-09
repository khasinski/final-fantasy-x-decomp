#ifndef FFX_BLUR_NODE_H
#define FFX_BLUR_NODE_H

#include "p6_overlay.h"
#include "color_and_scalar_fade.h"
#include "transform_node_init.h"

typedef struct {
    P6Node node;
    u8 pad1C[4];
    float vec20[4];
} BlurPositionNode;

typedef struct {
    P6Node node;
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

#endif
