#ifndef FFX_09197_ANCHOR_EMITTER_H
#define FFX_09197_ANCHOR_EMITTER_H

#include "shared/draw/sprite_ring.h"

typedef struct {
    EgoNode node;
    u8 pad1C[4];
    float position[4];
} SpriteOrigin;

typedef struct {
    EgoNode node;
    u8 pad1C[0x84];
    float basis[12];
    float translation[4];
} SpriteAnchor;

typedef struct {
    EgoRing ring;
    u8 pad38[8];
    float direction[4];
    SpriteOrigin *origin;
    SpriteAnchor *transform;
    ShapeAnimation *anims[2];
    float age;
    int live;
    u8 pad68[8];
    SpriteParticle particles[128];
} EgoAncBldAnchor;

typedef struct {
    EgoAncBldAnchor *object;
    EgoNode *parent;
    SpriteParticle *storage;
    u16 capacity;
    u16 stride;
    SpriteOrigin *origin;
    SpriteAnchor *transform;
} EgoAncBldAnchorInit;

void EgoAncBld_init_anchor(EgoAncBldAnchorInit *init);

#endif
