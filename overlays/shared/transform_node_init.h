#ifndef FFX_TRANSFORM_NODE_INIT_H
#define FFX_TRANSFORM_NODE_INIT_H

#include "common.h"

typedef struct {
    u8 pad00[0x20];
    float vector[4];
} SceneVectorNode;

typedef struct {
    u8 pad00[0x20];
    s32 angles[3];
    u8 pad2C[4];
} SceneRotationNode;

/* The constructor attaches the object to its parent, then installs its
 * position, rotation and scale components at offsets 0x140, 0x148 and 0x144. */
typedef struct {
    void *object;
    void *parent;
    void *position;
    void *rotation;
    void *scale;
} TransformNodeInit;

typedef struct {
    u8 pad00[0xA0];
    float matrix[4][4];
    u8 padE0[0x4C];
    void *componentData;
    u8 pad130[0x10];
    void *position;
    void *scale;
    void *rotation;
    u8 state;
    u8 pad14D[3];
} ComponentTransformNode;

/* This constructor also installs componentData at object offset 0x12C. */
typedef struct {
    ComponentTransformNode *object;
    void *parent;
    void *componentData;
    void *position;
    void *rotation;
    void *scale;
} ComponentTransformInit;

/* Scene controllers reuse the command buffer. The component constructor
 * receives the six words following the first four scratch words. */
typedef union {
    void *words[10];
    struct {
        void *prefix[4];
        ComponentTransformInit transform;
    } setup;
} ComponentCommandBuffer;

#endif
