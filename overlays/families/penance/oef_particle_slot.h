#ifndef FFX_OEF_PARTICLE_SLOT_H
#define FFX_OEF_PARTICLE_SLOT_H

#include "shared/battle/oef_overlay.h"
#include "ffx/types.h"

/* OEF helpers use the same 0x80-byte slot as the particle runtime.
 * The bone attachment pass saves and restores the position in one quadword. */
typedef union {
    Slot80 runtime;
    OefPartObj effect;
    struct {
        u8 pad00[0x40];
        u_long128 position;
    } savedPose;
} OefParticleSlot;

#endif
