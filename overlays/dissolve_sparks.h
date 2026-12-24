#ifndef FFX_DISSOLVE_SPARKS_H
#define FFX_DISSOLVE_SPARKS_H

#include "ffx/types.h"

/* opus_cmd_tri_dissolve allocates 0x10 + count * 0x20 bytes.
 * Emission resets the frame. The draw loop skips frames 32 and up. */
typedef struct {
    struct {
        float xyz[3];
        ParticleDrawColor color;
    } position;
    struct {
        float xyz[3];
        s16 frame;
        s16 pad0E;
    } velocity;
} __attribute__((aligned(16))) DissolveSpark;

typedef struct {
    u32 count;
    u32 cursor;
    u8 pad08[8];
    DissolveSpark particles[0];
} DissolveSparkRing;

#if defined(__R5900__)
typedef char DissolveSparkLayout[
    sizeof(DissolveSpark) == 0x20 &&
    offsetof(DissolveSpark, position.color) == 0x0C &&
    offsetof(DissolveSpark, velocity) == 0x10 &&
    offsetof(DissolveSpark, velocity.frame) == 0x1C &&
    sizeof(DissolveSparkRing) == 0x10 &&
    offsetof(DissolveSparkRing, particles) == 0x10 ? 1 : -1];
#endif

#endif
