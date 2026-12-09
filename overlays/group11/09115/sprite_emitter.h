#ifndef FFX_OVL_09115_SPRITE_EMITTER_H
#define FFX_OVL_09115_SPRITE_EMITTER_H

#include "../../sprite_ring.h"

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

#endif
