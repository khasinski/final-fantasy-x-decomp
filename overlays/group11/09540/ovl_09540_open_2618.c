/* Battle-effect overlay 09540: 0x01B02618..0x01B026E0 */
#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s1_smk_all_init[];

int effect_debug_log(char *, ...);

int kilika_port_smoke_all_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_smk_all_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
    p->pose.position.x = -179.0f;
    p->pose.position.y = -10.0f;
    p->pose.position.z = 152.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.271800399f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
