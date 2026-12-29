#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
extern HeapMgr g_particle_heap_mgr;
extern u8 g_slash_mtx[];

extern void effect_debug_draw_matrix_axes(void *, float);

s32 death_scythe_slash_update(Slot80 *s2) {
    effect_debug_draw_matrix_axes(g_slash_mtx, 208.333333f);
    sceVu0CopyMatrix(g_pppWorldMatrix, g_slash_mtx);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&g_particle_heap_mgr);
    return _pppRunPart(s2, PARTICLE_STEP_CALLBACKS) == 0;
}
