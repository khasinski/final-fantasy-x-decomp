/* Battle-effect overlay 09584: 0x01B01928..0x01B019FC */
#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s1_tame_init[];

int effect_debug_log(char *, ...);

int seymour_pyrefly_charge_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_tame_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 5), 1);
    p->pose.position.x = 0.300002009f;
    p->pose.position.y = -29.4997654f;
    p->pose.position.z = 138.99852f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.070596002f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
