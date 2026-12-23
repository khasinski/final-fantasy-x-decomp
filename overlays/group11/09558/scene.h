#ifndef FFX_09558_SCENE_H
#define FFX_09558_SCENE_H

#include "model_node.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 timer;
    CharacterNode *source;
} Animation;

typedef struct {
    void *task;
    Animation *work;
} AnimationTask;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    int timer;
    EgoStdMat transform;
    EgoVec origin, scale;
    u8 effect[0xE8];
    u32 flags;
    u8 pad2BC[0x14];
} AttachedEffect;

typedef struct {
    void *task;
    AttachedEffect *work;
} AttachedTask;

typedef struct {
    void *task;
    struct EffectBatch *work;
} BatchTask;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 timer;
    EgoStdMat transform;
    EgoStdMat *target;
    u8 pad174[12];
    EgoVec origin, scale;
    u8 effect[0xE8];
    u32 flags;
    u8 pad2CC[0x14];
} SecondaryEffect;

typedef struct {
    void *task;
    SecondaryEffect *work;
} SecondaryTask;

void passado_needle_hit_task(SecondaryTask *);
void passado_needle_hit_start(SecondaryEffect *, EgoStdMat *, void *, EgoVec *, s32);

typedef struct EffectBatch {
    u8 pad00[0x18];
    u32 state;
    s32 timer;
    s32 count;
    u8 pad24[0x0C];
    EgoStdMat transform;
    EgoStdMat *source;
    EgoStdMat *target;
    u8 pad188[0x08];
    EgoVec origin;
    EgoVec scale;
    u8 effect[0xE8];
    u32 flags;
    u8 pad2DC[0x14];
    void *context;
    EgoVec *rotation;
    u8 pad2F8[0x08];
    MeshEffect meshes[5];
    SecondaryEffect secondary[5];
} EffectBatch;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 timer, count;
    EgoStdMat *source, *target;
    void *context;
    EgoVec *rotation;
    u8 pad34[12];
    EffectBatch batch[1];
} Emitter;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 frame, timer;
    u8 pad24[12];
    u8 actor[0x20];
    u8 context[0x520];
    CharacterNode character;
    u8 pad5CC[0x44];
    EgoVec origin, scale, targetOrigin, targetScale, rotation;
    EgoStdMat source, target;
    Animation animation;
    u8 pad9C4[12];
    AttachedEffect attached;
    Emitter emitter;
    CharacterEffect model;
} EffectScene;

/* CAE0 consumes the six link slots before EC40 reuses the first two
 * for its resource and mode. Keep both messages in one array. */
enum {
    LINK_TRANSFORM, LINK_PARENT, LINK_SOURCE, LINK_ORIGIN, LINK_ROTATION, LINK_SCALE,
    LINK_COUNT
};
enum {
    EFFECT_INSTANCE, EFFECT_PARENT, EFFECT_TRANSFORM, EFFECT_DATA,
    EFFECT_RESOURCE, EFFECT_MODE
};
enum { LINK_START = EFFECT_RESOURCE };
typedef void *EffectArgs[LINK_START + LINK_COUNT];

void passado_mindy_anim_task(AnimationTask *);
void passado_mindy_anim_start(Animation *, CharacterNode *);
void passado_chr_glow_start(CharacterEffect *, CharacterNode *, EgoStdMat *, MdcHdr *, s32);
void passado_muzzle_aura_task(AttachedTask *);
void passado_muzzle_aura_start(AttachedEffect *, EgoStdMat *);
void passado_volley_task(BatchTask *);
void passado_volley_start(EffectBatch *, EgoStdMat *, EgoStdMat *, void *, EgoVec *);
void passado_emitter_start(Emitter *, EgoStdMat *, EgoStdMat *, void *, EgoVec *);

#endif
