#ifndef FFX_SCENE_TRANSLATION_H
#define FFX_SCENE_TRANSLATION_H

#include "p6_overlay.h"
#include "transform_node_init.h"

typedef struct {
    ComponentTransformNode node;
    struct Chr *character;
    int joint;
} SceneCharacterTransform;

typedef struct {
    P6Node30 node;  /* node.v is the output world position at +0x20. */
    float translation[4];  /* Local offset transformed by source->matrix. */
    ComponentTransformNode *source;
    u8 pad44[0x0C];
} SceneTranslation;

typedef struct {
    SceneTranslation *object;
    P6Node *parent;
    ComponentTransformNode *source;
} SceneTranslationInit;

#endif
