#include "particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01058..0x01B011E4 (2 functions).
 */
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern HeapCfg *D_01B005F4;
extern HeapMgr D_01B005F8;
extern int D_01B008B0;
extern char D_01B02B90[];

extern void func_01B020A0(const char *, int);
extern void func_01B02430(float *, int, float *, int, float, float);

int spring_hamon_init(Slot80 *o)
{
    func_01B020A0(D_01B02B90, D_01B008B0);
    g_PppCurrentHeapMgr = &D_01B005F8;
    _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B005F4->parts, 2), 1);
    o->pose.position.x = -36.6400146f;
    o->pose.position.y = 0.300000012f;
    o->pose.position.z = -9.73992825f;
    o->pose.position.w = 1.0f;
    o->pose.angles[0] = 0;
    o->pose.angles[1] = 0;
    o->pose.angles[2] = 0;
    o->pose.angles[3] = 1;
    o->pose.scale[0] = 0.00193999999f;
    o->pose.scale[1] = 0.00193999999f;
    o->pose.scale[2] = 0.00193999999f;
    o->pose.scale[3] = 1.0f;
    return 1;
}

int spring_hamon_update(Slot80 *o)
{
    func_01B02430(&o->pose.position.x, 0, &o->pose.scale[0], 1, 0.100000001f, 9.99999975e-06f);
    pppSetMatrix(o);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B005F8;
    return _pppRunPart(o, PARTICLE_STEP_CALLBACKS) == 0;
}
