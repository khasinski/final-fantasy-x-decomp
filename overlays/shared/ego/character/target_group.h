#ifndef FFX_TARGET_GROUP_H
#define FFX_TARGET_GROUP_H

#include "shared/ego/effect_scheduler.h"
#include "effect_character.h"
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
    float fallSpeed;            /* 0x280 */
    s16 bounces;                /* 0x284 0 while it falls for the first time */
    u16 flags;                  /* 0x286 TARGET_LANDED */
    int spin;                   /* 0x288 turn around y on every frame of the first fall */
    float heightAboveGround;
} Target;

enum { TARGET_LANDED = 1 };

enum {
    TARGETS_FOLLOW_GROUP = 2,       /* the targets keep their places in the group */
    TARGETS_FALL = 4,
    TARGETS_SPECIAL_CENTER = 8
};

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
    float gravity;
    u8 *ids;
    int context;
    int sourceId;
    u8 flags;
} TargetGroup;

typedef struct {
    TargetGroup *group;
    EgoNode *parent;
    int sourceId;
    int context;
    u8 flags;
#ifdef TARGET_GROUP_HEIGHT_OFFSET
    float heightOffset;
#endif
} TargetGroupInit;

#endif
