#include "particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09089 (shared with 09710)
 * .text: 0x01B00ED8..0x01B01004 (1 function).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern float g_tidus_hamon2_y;
extern float g_yuna_hamon2_y;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_hamon2_parts[];
extern void *g_yuna_chr;
extern void *g_tidus_chr;

extern void lake_build_surface_mtx_bone3(float *, void *, float, float);

int spring_hamon2_update(Slot80 *o)
{
    float mtx[16];

    if (o - g_hamon2_parts == 0) {
        lake_build_surface_mtx_bone3(mtx, g_tidus_chr, g_tidus_hamon2_y, o->pose.scale[0]);
    } else {
        lake_build_surface_mtx_bone3(mtx, g_yuna_chr, g_yuna_hamon2_y, o->pose.scale[0]);
    }
    sceVu0CopyMatrix(g_pppWorldMatrix, mtx);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(o);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);
    }
    return 1;
}
