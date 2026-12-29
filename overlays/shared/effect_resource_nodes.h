#ifndef FFX_EFFECT_RESOURCE_NODES_H
#define FFX_EFFECT_RESOURCE_NODES_H

#include "shared/ego/effect_scheduler.h"
#include "shared/ego/transform_node_init.h"

struct Oef2Hdr;

typedef struct LinkedEffectNode {
    EgoVec node;
    float f30, f34, f38;
    EgoFloat4 *linkPosition;    /* 0x3C: position of `link`, null without a link */
    EgoNode *source;            /* 0x40 EgoVec */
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
    struct PtrHolder8 *soundEntry; /* Bank-6 entry passed to op_oef2_se_on or op_oef2_se_3d_on. */
    s32 value28;        /* Pan for direct playback; passed to op_3d_vol_pan_get for positioned playback. */
    u32 flags;
    s32 remainingFrames; /* Bit 0 in flags enables the countdown. */
    s32 volume;         /* Direct playback volume, initially 64. */
} ResourceNode;

typedef struct {
    ResourceNode *object;
    s32 frames;
} ResourceCountdown;

typedef struct {
    u8 pad00[0x50];
    ComponentTransformNode *transform;
    void *data;
    u8 pad58[0x88];
    void *pE0;
    u8 padE4[0x1C];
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
    u8 pad00[0x10];
    u32 **programs;
    u8 pad14[0x0C];
    float vectors[0][4]; /* Initial vector for each particle program. */
} AnimationPrograms;

typedef struct {
    AnimationNode *object;
    void *parent;
    ComponentTransformNode *transform;
    AnimationPrograms *resource;
    void *data;
    s32 index;
} AnimationNodeInit;

#endif
