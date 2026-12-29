#ifndef OVERLAYS_RUN_PART_H
#define OVERLAYS_RUN_PART_H

#include "particle_step.h"
#include "particle_resource_bindings.h"
#include "shared/battle/resident_globals.h"

extern HeapMgr g_particle_heap_mgr;

extern void sceVu0MulMatrix(void *, void *, void *);

/* One step of the particle with g_pppWorldMatrix as its place. True when it has ended. */
static inline int run_part_at_world(Slot80 *part)
{
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(part, PARTICLE_STEP_CALLBACKS);
}

/* The same at the place of its own pose. */
static inline int run_part(Slot80 *part)
{
    pppSetMatrix(part);
    return run_part_at_world(part);
}

/* A macro, as this compiler does not inline a function that ends in a call. A plain block: do { } while (0) gives another
 * order of instructions. */
#define FREE_PART(part) \
    { \
        g_PppCurrentHeapMgr = &g_particle_heap_mgr; \
        _pppAllFreePObject(part); \
    }

#endif
