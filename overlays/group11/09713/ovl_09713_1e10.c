#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern float D_01B00874;
extern HeapCfg *D_01B008A0;
extern HeapMgr D_01B008A8;
extern int D_01B00B20;
extern char D_01B04AA8[];


extern void func_01B027D8(char *, ...);

int yu_yevon_s1_flash_init(Slot80 *p)
{
    func_01B027D8(D_01B04AA8, D_01B00B20);
    g_PppCurrentHeapMgr = &D_01B008A8;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B008A0->parts, 0), 1);
    p->pose.position.x = -11.0f;
    p->pose.position.y = -80.0f;
    p->pose.position.z = -7.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.127597004f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int yu_yevon_s1_flash_update(Slot80 *p)
{
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = D_01B00874;
    p->pose.scale[3] = 1.0f;
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B008A8;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
