#ifndef FFX_PARTICLE_SLOT_POSE_H
#define FFX_PARTICLE_SLOT_POSE_H

#include "ffx/particle_slot.h"

/* Puts a particle at a point, unrotated, with the same scale on all axes. */
static inline void particle_pose_set(Slot80 *slot, float x, float y, float z, float scale)
{
    slot->pose.position.x = x;
    slot->pose.position.y = y;
    slot->pose.position.z = z;
    slot->pose.position.w = 1.0f;
    slot->pose.angles[0] = 0;
    slot->pose.angles[1] = 0;
    slot->pose.angles[2] = 0;
    slot->pose.angles[3] = 1;
    slot->pose.scale[0] = scale;
    slot->pose.scale[1] = scale;
    slot->pose.scale[2] = scale;
    slot->pose.scale[3] = 1.0f;
}

#endif
