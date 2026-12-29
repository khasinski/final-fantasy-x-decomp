#ifndef OVL_09433_EGO_ANC_BLD_H
#define OVL_09433_EGO_ANC_BLD_H

#include "shared/ego/character/effect_character.h"
#include "shared/draw/sprite_ring.h"

/* Billboards that keep coming out of a bone of a character. */
typedef struct EgoAncBld {
    EgoRing ring;
    u8 pad38[0x18];
    EgoChr *source;             /* 0x50 */
    ShapeAnimation *anims[2];   /* 0x54 */
    s32 live;                   /* 0x5C particles drawn in the last frame */
    u32 cooldown;               /* 0x60 frames until the next ones */
    u32 finished;               /* 0x64 no new ones; the object goes with the last particle */
    u8 pad68[8];
    SpriteParticle particles[128]; /* 0x70 storage of the ring */
} EgoAncBld;

/* The constructor sets the storage, its capacity and its stride itself. */
typedef struct EgoAncBldInit {
    EgoAncBld *object;
    EgoNode *parent;
    SpriteParticle *storage;
    u16 capacity;
    u16 stride;
    EgoChr *source;
} EgoAncBldInit;

#if defined(__R5900__)
typedef char EgoAncBldLayout[
    offsetof(EgoAncBld, source) == 0x50 && offsetof(EgoAncBld, finished) == 0x64 &&
    offsetof(EgoAncBld, particles) == 0x70 && sizeof(SpriteParticle) == 0x40 ? 1 : -1];
#endif

#endif
