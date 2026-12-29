#ifndef FFX_09247_PARTICLE_NODE_H
#define FFX_09247_PARTICLE_NODE_H

#include "shared/ego/ego.h"
#include "shared/particle/particle_step.h"
#include "particle_node_config.h"
#include "ffx/script_slot.h"

typedef struct {
    u8 pad00[0xA0];
    float mtx[16];                  /* 0xA0 */
    u8 padE0[0x50];
    float scale[3];                /* 0x130 */
    float scaleFactor;                     /* 0x13C */
} Transform;

typedef struct EffectNode EffectNode;
typedef struct { EffectNode *node; u8 dirty, tick; } Update;
struct EffectNode {
    EgoClass *klass;
    EffectNode *next;               /* 0x04 */
    EffectNode *prev;
    EffectNode *child;              /* 0x0C */
    EffectNode *tail;
    EffectNode *parent;
    u16 count;
    u8 tick;
    u8 state;
    u8 pad1C[4];
    float vec[4];                   /* 0x20: scale of a particle, colour of a modulator */
    float startColor[4];            /* 0x30 */
    float targetColor[4];           /* 0x40 */
    float color[4];
    Transform *owner;               /* 0x60 */
    HeapMgr *mgr;                   /* 0x64 */
    u8 pad68[8];                    /* 0x68 */
    Slot80 particle;                /* 0x70 */
    PartCallback *partCallbacks;    /* 0xF0 */
    s16 remaining;                  /* 0xF4 */
    s16 duration;                   /* 0xF6 */
    u32 flags;                      /* 0xF8 */
    int delay;                      /* 0xFC */
    void *unused100;                     /* 0x100 */
    void *parameter;                /* 0x104 */
    EffectNode *modulator;          /* 0x108 */
};

typedef struct {
    EffectNode *obj;
    int val;
} EffectNodeParam;

typedef struct {
    EffectNode *node;
    void *vec;
    u16 frames;
} EffectNodeScaleLerp;

typedef struct {
    EffectNode *node;
    EffectNode *parent;
    Transform *owner;
    ParticleNodeConfig *cfg;
    HeapMgr *mgr;
    s32 idx;
    EffectNode *modulator;
} EffectNodeInit;

#endif
