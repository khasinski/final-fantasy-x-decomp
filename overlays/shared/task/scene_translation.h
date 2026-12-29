#ifndef FFX_SCENE_TRANSLATION_H
#define FFX_SCENE_TRANSLATION_H

#include "shared/ego/effect_scheduler.h"
#include "shared/ego/transform_node_init.h"

typedef struct {
    ComponentTransformNode node;
    struct Chr *character;
    int joint;
} SceneCharacterTransform;

typedef struct {
    EgoVec node;  /* node.v is the output world position at +0x20. */
    float translation[4];  /* Local offset transformed by source->matrix. */
    ComponentTransformNode *source;
    u8 pad44[0x0C];
} SceneTranslation;

/* The point moves with `mat` from now on. */
static __inline__ void scene_translation_set_source(SceneTranslation *point, EgoStdMat *mat)
{
    point->source = (ComponentTransformNode *)mat;
}

typedef struct {
    SceneTranslation *object;
    EgoNode *parent;
    ComponentTransformNode *source;
} SceneTranslationInit;

/* Position of another point under a matrix (EgoRtPos). */
typedef struct EgoRtPos {
    EgoVec node;                /* node.v is the output world position at +0x20. */
    EgoVec *local;              /* 0x30 */
    EgoStdMat *source;          /* 0x34 */
    u8 pad38[8];
} EgoRtPos;

typedef struct EgoRtPosInit {
    EgoRtPos *object;
    EgoNode *parent;
    EgoVec *local;
    EgoStdMat *source;
} EgoRtPosInit;

#if defined(__R5900__)
typedef char EgoRtPosLayout[offsetof(EgoRtPos, local) == 0x30 && offsetof(EgoRtPos, source) == 0x34 ? 1 : -1];
#endif

#endif
