#ifndef FFX_DIRECTIONAL_SPRITE_EMITTER_H
#define FFX_DIRECTIONAL_SPRITE_EMITTER_H

#include "shared/draw/sprite_ring.h"

typedef struct {
    EgoRing ring;
    u8 pad38[8];
    float origin[4];
    float velocity[4];
    ShapeAnimation *anims[2];
    float age;
    s32 live;
    u32 field70;
    u8 pad74[0x0C];
    SpriteParticle particles[256];
} EgoAncBldDirectional;

typedef struct {
    EgoAncBldDirectional *object;
    EgoNode *parent;
    SpriteParticle *storage;
    u16 capacity;
    u16 stride;
    void *origin;
    void *velocity;
} EgoAncBldDirectionalInit;

#endif
