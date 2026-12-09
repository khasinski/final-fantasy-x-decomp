#ifndef FFX_EFFECT_RESOURCE_NODES_H
#define FFX_EFFECT_RESOURCE_NODES_H

#include "transform_node_init.h"

struct Oef2Hdr;

typedef struct LinkedEffectNode {
    u8 pad00[0x40];
    void *source;
    struct LinkedEffectNode *link;
    u8 pad48[8];
} LinkedEffectNode;

typedef struct {
    LinkedEffectNode *node;
    void *parent;
    void *source;
    LinkedEffectNode *link;
} LinkedEffectInit;

typedef struct {
    u8 pad00[0x1C];
    void *source;
    void *target;
    void *entry;
    s32 value28;        /* Initialized to 256 by the bank-6 constructor. */
    u32 flags;
    u8 pad30[4];
    s32 value34;        /* Initialized to 64 by the same constructor. */
} ResourceNode;

typedef struct {
    u8 pad00[0x50];
    ComponentTransformNode *transform;
    void *data;
    u8 pad58[0xA8];
} AnimationNode;

typedef struct {
    ResourceNode *object;
    void *parent;
    void *source;
    void *target;
    struct Oef2Hdr *resource;
    s32 index;
} ResourceNodeInit;

typedef struct {
    AnimationNode *object;
    void *parent;
    ComponentTransformNode *transform;
    void *resource;
    void *data;
    s32 index;
} AnimationNodeInit;

#endif
