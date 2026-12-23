#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_s1_ripple_parts[];


extern void lake_build_surface_mtx_bone3(void *, void *, float, float);

int macalania_spring3_s1_ripple_update(Slot80 *p)
{
    float m[4][4];

    if (p - g_s1_ripple_parts == 0) {
        lake_build_surface_mtx_bone3(m, g_yuna_chr, g_yuna_ripple_y, p->pose.scale[0]);
        sceVu0CopyMatrix(&g_pppWorldMatrix, m);
    } else {
        lake_build_surface_mtx_bone3(m, g_tidus_chr, g_tidus_ripple_y, p->pose.scale[0]);
        sceVu0CopyMatrix(&g_pppWorldMatrix, m);
    }
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);
    }
    return 1;
}
