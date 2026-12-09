#ifndef FFX_OVL_09115_SPRITE_EMITTER_H
#define FFX_OVL_09115_SPRITE_EMITTER_H

#include "common.h"

typedef struct {
    u16 frame;
    u16 timer;
} SpriteFrameCursor;

typedef struct {
    s16 off;
    s16 dur;
    s8 flags;
    u8 pad05[3];
} SpriteKey;

typedef struct {
    u8 pad00[0x06];
    s16 count;
    u8 pad08[0x08];
    SpriteKey frames[0];
} SpriteAnimation;

typedef struct {
    float pos[4];
    SpriteFrameCursor anim;
    float vx;
    float vy;
    float vz;
    float baseScale;
    u32 animationIndex;
    union {
        u32 color;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 a;
        } rgba;
    } c;
    float growth;
    u32 rot;
    u8 active;
    u8 pad35[11];
} SpriteParticle; /* Each ring entry occupies 0x40 bytes. */

typedef struct SpriteTreeNode {
    void (**vtable)(void *);
    struct SpriteTreeNode *next, *prev, *first, *last, *parent;
    u16 childCount;
    u8 mark, flags;
} SpriteTreeNode;

typedef struct {
    SpriteTreeNode node;
    u16 capacity, stride;
    SpriteParticle *storage;
    SpriteParticle *p[2];
    u16 n[2];
    u16 writeIndex, usedCount, readIndex;
    u8 pad36[2];
} SpriteRing;

typedef struct {
    SpriteRing ring;
    u8 pad38[8];
    float v40[4];
    SpriteAnimation *anims[2];
    float age;
    s32 live;
    u32 cooldown;
    u8 pad64[0x0C];
    SpriteParticle particles[128]; /* The constructor points storage here, at +0x70. */
} SpriteEmitter;

typedef struct {
    SpriteRing *ring;
    u16 n;
    u16 out_n[2];
    u16 pad0A;
    SpriteParticle *out_p[2];
} SpriteSpawnBatch;

#endif
