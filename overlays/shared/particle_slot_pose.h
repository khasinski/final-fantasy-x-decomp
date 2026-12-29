#ifndef FFX_PARTICLE_SLOT_POSE_H
#define FFX_PARTICLE_SLOT_POSE_H

#include "ffx/particle_slot.h"

/* The pose is set after _pppStartPart. That call stands in the units: gcc does not inline a helper that ends in a call, and with
 * the position as arguments of the same helper the numbers would be loaded before the call. */
static inline void SetPartPosition(Slot80 *slot, float x, float y, float z)
{
    slot->pose.position.x = x;
    slot->pose.position.y = y;
    slot->pose.position.z = z;
    slot->pose.position.w = 1.0f;
}

static inline void SetPartAngles(Slot80 *slot, int x, int y, int z)
{
    slot->pose.angles[0] = x;
    slot->pose.angles[1] = y;
    slot->pose.angles[2] = z;
    slot->pose.angles[3] = 1;
}

static inline void SetPartScale(Slot80 *slot, float scale)
{
    slot->pose.scale[2] = slot->pose.scale[1] = slot->pose.scale[0] = scale;
    slot->pose.scale[3] = 1.0f;
}

/* Puts a particle at a point, unrotated, with the same scale on all axes. */
static inline void particle_pose_set(Slot80 *slot, float x, float y, float z, float scale)
{
    SetPartPosition(slot, x, y, z);
    SetPartAngles(slot, 0, 0, 0);
    SetPartScale(slot, scale);
}

/* The whole pose, for the slots of the scenes that mark a running particle with slotIndex. The angles come in as floats. */
static inline void SetSlotTransform(Slot80 *slot, float x, float y, float z, float rx, float ry, float rz,
                                    float sx, float sy, float sz)
{
    slot->pose.angles[0] = (int)rx;
    slot->pose.angles[1] = (int)ry;
    slot->pose.position.x = x;
    slot->pose.angles[2] = (int)rz;
    slot->pose.position.y = y;
    slot->pose.position.z = z;
    slot->pose.scale[0] = sx;
    slot->pose.scale[1] = sy;
    slot->pose.scale[2] = sz;
    slot->pose.position.w = 1.0f;
    slot->slotIndex = 1;
    slot->pose.angles[3] = 1;
    slot->pose.scale[3] = 1.0f;
}

#endif
