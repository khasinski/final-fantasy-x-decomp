#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
extern u8 g_billboard_mtx[];
extern int g_tt_scene;
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern void mtx_make_scale_uniform(float *, float);

int title_part0_update(Slot80 *p) {
    float m0[16], m1[16], m2[16], m3[16];
    float v[4];
    MsCopyCameraMatrix(m0);
    sceVu0InversMatrix(m1, m0);
    sceVu0CopyMatrix(g_billboard_mtx, m1);
    sceVu0ApplyMatrix(v, m1, &p->pose.position.x);
    sceVu0CopyVector(g_billboard_mtx + 0x30, v);
    mtx_make_scale_uniform(m3, p->pose.scale[0]);
    sceVu0MulMatrix(g_billboard_mtx, g_billboard_mtx, m3);
    sceVu0CopyMatrix(g_pppWorldMatrix, g_billboard_mtx);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    if (g_tt_scene >= 801) {
        g_pppUpdatePaused = 1;
    }
    { HeapMgr *h = &g_particle_heap_mgr;
    g_PppCurrentHeapMgr = h;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS)) {
        g_PppCurrentHeapMgr = h;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = h;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    }
    } return 1;
}
