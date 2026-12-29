#ifndef FFX_SCENE_TRANSFORM_H
#define FFX_SCENE_TRANSFORM_H

#include "shared/ego_node.h"
#include "shared/transform_node_init.h"

typedef struct {
    SceneVectorNode *object;
    EgoNode *parent;
} VectorNodeInit;

typedef struct {
    ComponentTransformNode *object;
    EgoNode *parent;
    ComponentTransformNode *componentData;
    SceneVectorNode *position;
    SceneRotationNode *rotation;
    SceneVectorNode *scale;
} SceneTransformInit;

#endif
