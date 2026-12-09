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
    P6Node30 node;
    float translation[4];
    SceneCharacterTransform *source;
    u8 pad44[0x0C];
} SceneTranslation;

typedef struct {
    SceneTranslation *object;
    P6Node *parent;
    SceneCharacterTransform *source;
} SceneTranslationInit;

#endif
