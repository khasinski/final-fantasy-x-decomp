#include "particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01058..0x01B011E4 (2 functions).
 */
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s1_hamon_init[];

extern void effect_debug_log(const char *, int);
extern void func_01B02430(float *, int, float *, int, float, float);

int spring_hamon_init(Slot80 *o)
{
    effect_debug_log(g_msg_s1_hamon_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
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
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(o, PARTICLE_STEP_CALLBACKS) == 0;
}
