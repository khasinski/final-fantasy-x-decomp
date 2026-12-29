#ifndef FFX_LOOPING_PARTICLE_H
#define FFX_LOOPING_PARTICLE_H

#include "shared/battle/resident_globals.h"
#include "shared/battle/resident_api.h"
#include "particle_resource_bindings.h"
#include "particle_slot_pose.h"
#include "particle_step.h"

/* Particles of the scenes with one heap and one configuration (09580, 09581, 09583, 09584, 09702, 09705, 09708 to 09710, 09713). */
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;

/* One step with g_pppWorldMatrix as the place of the slot. Returns whether the particle is still running. */
static inline int RunPartAtWorld(Slot80 *slot)
{
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(slot, PARTICLE_STEP_CALLBACKS) == 0;
}

/* The same at the pose of the slot. */
static inline int RunPart(Slot80 *slot)
{
    pppSetMatrix(slot);
    return RunPartAtWorld(slot);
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
