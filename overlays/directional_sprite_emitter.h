#ifndef FFX_DIRECTIONAL_SPRITE_EMITTER_H
#define FFX_DIRECTIONAL_SPRITE_EMITTER_H

#include "sprite_ring.h"

typedef struct {
    SpriteRing ring;
    u8 pad38[8];
    float origin[4];
    float velocity[4];
    SpriteAnimation *anims[2];
    float age;
    s32 live;
    u32 field70;
    u8 pad74[0x0C];
    SpriteParticle particles[256];
} DirectionalSpriteEmitter;

typedef struct {
    DirectionalSpriteEmitter *object;
    P6Node *parent;
    SpriteParticle *storage;
    u16 capacity;
    u16 stride;
    void *origin;
    void *velocity;
} DirectionalSpriteEmitterInit;

#endif
