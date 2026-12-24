/* Battle-effect overlay 09540: 0x01B021F0..0x01B0232C */
#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_ripple_parts[];
extern float g_ripple_pos_table[][4];
extern int g_effect_frame;
extern char g_msg_s1_hamon_init[];

int effect_debug_log(char *, ...);

int effect_unused_stub_return_1(void)
{
    return 1;
}

int kilika_port_ripple_init(Slot80 *p)
{
    int idx;
    float s;

    effect_debug_log(g_msg_s1_hamon_init, g_effect_frame);
    idx = p - g_ripple_parts;
    if (idx == 0) {
        float one;
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
        s = 0.1875f;
        one = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
        p->pose.scale[3] = one;
    } else {
        float one;
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
        s = 0.209500998f;
        one = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
        p->pose.scale[3] = one;
    }
    p->pose.position.x = g_ripple_pos_table[idx][0];
    p->pose.position.y = g_ripple_pos_table[idx][1];
    p->pose.position.z = g_ripple_pos_table[idx][2];
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    return 1;
}
