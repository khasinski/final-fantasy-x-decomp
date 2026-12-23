#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"
extern u8 D_01B004F0[];
extern int D_01B00538;
extern HeapMgr D_01B00430;
extern HeapCfg *D_01B0042C;
extern void mtx_make_scale_uniform(float *, float);

int title_part0_update(Slot80 *p) {
    float m0[16], m1[16], m2[16], m3[16];
    float v[4];
    MsCopyCameraMatrix(m0);
    sceVu0InversMatrix(m1, m0);
    sceVu0CopyMatrix(D_01B004F0, m1);
    sceVu0ApplyMatrix(v, m1, &p->pose.position.x);
    sceVu0CopyVector(D_01B004F0 + 0x30, v);
    mtx_make_scale_uniform(m3, p->pose.scale[0]);
    sceVu0MulMatrix(D_01B004F0, D_01B004F0, m3);
    sceVu0CopyMatrix(g_pppWorldMatrix, D_01B004F0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    if (D_01B00538 >= 801) {
        g_pppUpdatePaused = 1;
    }
    { HeapMgr *h = &D_01B00430;
    g_PppCurrentHeapMgr = h;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS)) {
        g_PppCurrentHeapMgr = h;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = h;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B0042C->parts, 0), 1);
    }
    } return 1;
}
