#include "shared/particle/looping_particle.h"
/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01058..0x01B011E4 (2 functions).
 */
extern int g_effect_frame;
extern char g_msg_s1_hamon_init[];

extern int effect_debug_log(char *, ...);
extern void func_01B02430(float *, int, float *, int, float, float);

int spring_hamon_init(Slot80 *o)
{
    effect_debug_log(g_msg_s1_hamon_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
    particle_pose_set(o, -36.6400146f, 0.300000012f, -9.73992825f, 0.00193999999f);
    return 1;
}

int spring_hamon_update(Slot80 *o)
{
    func_01B02430(&o->pose.position.x, 0, &o->pose.scale[0], 1, 0.100000001f, 9.99999975e-06f);
    return RunPart(o);
}
