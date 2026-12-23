#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern HeapCfg *D_01B007E0;
extern HeapMgr D_01B007E8;
extern int D_01B01058;
extern char D_01B040B0[];


extern int func_01B03408(char *, ...);

void geosgano_escape_s3_smoke_init(Slot80 *p)
{
    func_01B03408(D_01B040B0, D_01B01058);
    g_PppCurrentHeapMgr = &D_01B007E8;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B007E0->parts, 10), 1);
    p->pose.position.x = -1.0f;
    p->pose.position.y = -40.5f;
    p->pose.position.z = 18.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = -0xE000;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.09249600023f;
    p->pose.scale[3] = 1.0f;
}

int geosgano_escape_s3_smoke_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B007E8;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B007E8;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B007E8;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B007E0->parts, 10), 1);
    }
    return 1;
}
