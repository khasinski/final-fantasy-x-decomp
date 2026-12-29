#ifndef FFX_OVL_09115_SPRITE_EMITTER_H
#define FFX_OVL_09115_SPRITE_EMITTER_H

#include "shared/draw/sprite_ring.h"

typedef struct {
    EgoRing ring;
    u8 pad38[8];
    float spawnPos[4];
    ShapeAnimation *anims[2];
    float age;
    s32 live;
    u32 cooldown;
    u8 pad64[0x0C];
    SpriteParticle particles[128]; /* The constructor points storage here, at +0x70. */
} EgoAncBld;

typedef struct EgoAncBldInit {
    EgoAncBld *node;
    EgoNode *parent;
    SpriteParticle *storage;
    u16 capacity;
    u16 stride;
    void *spawnPos;
} EgoAncBldInit;

void EgoAncBld_init(EgoAncBldInit *init);

#endif
