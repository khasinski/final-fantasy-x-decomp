#ifndef FFX_SPRITE_RING_H
#define FFX_SPRITE_RING_H

#include "shared/ego/node/ring.h"
#include "sprite_animation.h"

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

/* Both new reservations and live spans are split at the ring boundary. */
static inline SpriteParticle *SpriteSegment(u8 *segment)
{
    return (SpriteParticle *)segment;
}

#endif
