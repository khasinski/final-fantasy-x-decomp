#ifndef FFX_TARGET_GROUP_H
#define FFX_TARGET_GROUP_H

#include "p6_overlay.h"
#include "transform_node_init.h"

typedef union {
    P6Obj150 transform;
    ComponentTransformNode components;
} TargetDrawable;

typedef struct {
    P6Node node;
    u8 pad1C[0x34];
    TargetDrawable *boundDrawable;
    int characterId;
    struct Chr *character;
    u8 pad5C[0x38];
    u16 flags;
    u8 pad96[0x0a];
    TargetDrawable drawable;
    P6RotNode30 rotation;
    P6Node30 position;
    P6Node30 scale;
    float f280;
    s16 h284;
    u16 age;
    int w288;
    float height;
} Target;

typedef struct {
    P6Node node;
    u8 pad1C[0x14];
    P6Vec positions[8];
#ifdef TARGET_GROUP_SPECIAL_CENTER
    P6Vec special_position;
#endif
    Target targets[8];
    TargetDrawable drawable;
    P6Node30 center;
    P6Node30 scale;
    P6RotNode30 rotation;
    int count;
    float f1714;
    u8 *ids;
    int w171C;
    int sourceId;
    u8 flags;
} TargetGroup;

typedef struct {
    TargetGroup *group;
    P6Node *parent;
    int sourceId;
    int w0C;
    u8 flags;
#ifdef TARGET_GROUP_HEIGHT_OFFSET
    float heightOffset;
#endif
} TargetGroupInit;

#endif
