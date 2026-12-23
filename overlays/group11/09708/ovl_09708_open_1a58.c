#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float D_01B00638;
extern HeapCfg *D_01B00670;
extern HeapMgr D_01B00678;
extern char D_01B028A0[];


extern int func_01B02430(char *, ...);

int macalania_spring1_ripple_init(Slot80 *p)
{
    func_01B02430(D_01B028A0, D_01B00C30);
    g_PppCurrentHeapMgr = &D_01B00678;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00670->parts, 13), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.100000001f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int macalania_spring1_ripple_update(Slot80 *p)
{
    float m[4][4];

    lake_build_surface_mtx_bone3(m, D_01B00C38, D_01B00638, p->pose.scale[0]);
    sceVu0CopyMatrix(&g_pppWorldMatrix, m);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00678;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00678;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B00678;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00670->parts, 13), 1);
    }
    return 1;
}
