#ifndef FFX_TARGET_GROUP_H
#define FFX_TARGET_GROUP_H

#include "shared/ego/effect_scheduler.h"
#include "shared/character/effect_character.h"
#include "shared/ego/transform_node_init.h"

typedef union {
    EgoStdMat transform;
    ComponentTransformNode components;
} TargetDrawable;

typedef struct {
    EgoChr character;
    TargetDrawable drawable;
    EgoIVec rotation;
    EgoVec position;
    EgoVec scale;
    float f280;
    s16 h284;
    u16 age;
    int w288;
    float heightAboveGround;
} Target;

typedef struct {
    EgoNode node;
    u8 pad1C[0x14];
    EgoFloat4 positions[8];
#ifdef TARGET_GROUP_SPECIAL_CENTER
    EgoFloat4 special_position;
#endif
    Target targets[8];
    TargetDrawable drawable;
    EgoVec center;
    EgoVec scale;
    EgoIVec rotation;
    int count;
    float f1714;
    u8 *ids;
    int w171C;
    int sourceId;
    u8 flags;
} TargetGroup;

typedef struct {
    TargetGroup *group;
    EgoNode *parent;
    int sourceId;
    int w0C;
    u8 flags;
#ifdef TARGET_GROUP_HEIGHT_OFFSET
    float heightOffset;
#endif
} TargetGroupInit;

#endif
