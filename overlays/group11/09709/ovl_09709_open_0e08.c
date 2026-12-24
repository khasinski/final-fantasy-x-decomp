/* Battle-effect overlay 09709: 0x01B00E08..0x01B00EDC */
#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s1_splash_rise_init[];

int effect_debug_log(char *, ...);

int macalania_spring2_rise_splash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_splash_rise_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 7), 1);
    p->pose.position.x = -44.5499763f;
    p->pose.position.y = -0.00999999978f;
    p->pose.position.z = -0.529996991f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0155570004f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
