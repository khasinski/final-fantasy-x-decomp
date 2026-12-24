#ifndef FFX_LOOPING_PARTICLE_H
#define FFX_LOOPING_PARTICLE_H

#include "ovl_globals.h"
#include "ovl_resident.h"
#include "particle_runtime.h"
#include "particle_step.h"

/* Particles of the scenes with one heap and one configuration (09580, 09581, 09583, 09584, 09702, 09705, 09708 to 09710, 09713). */
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;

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

/* One step at the pose of the slot. Returns whether the particle is still running. */
static inline int RunPart(Slot80 *slot)
{
    pppSetMatrix(slot);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(slot, PARTICLE_STEP_CALLBACKS) == 0;
}

/* Frees the objects of a particle. Returns 1 for the callback. */
static inline int FreePart(Slot80 *slot)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(slot);
    return 1;
}

/* One step; a particle that has ended starts again. Returns 1, "still running", for the callback. */
static inline int RunLoopingPart(Slot80 *slot, int part)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(slot, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(slot);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(slot, 0x1000, PARTICLE_PART(g_particle_cfg->parts, part), 1);
    }
    return 1;
}

#endif
