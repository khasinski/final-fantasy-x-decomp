/* Battle-effect overlay 09540: 0x01B02408..0x01B0253C */
#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_splash_parts[];
extern float g_splash_pos_table[][4];
extern int g_effect_frame;
extern char g_msg_s1_splash_init[];

int effect_debug_log(char *, ...);

int kilika_port_splash_init(Slot80 *p)
{
    int idx;
    float s;

    effect_debug_log(g_msg_s1_splash_init, g_effect_frame);
    idx = p - g_splash_parts;
    if (idx == 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 5), 1);
    } else {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 6), 1);
    }
    p->pose.position.x = g_splash_pos_table[idx][0];
    p->pose.position.y = g_splash_pos_table[idx][1];
    p->pose.position.z = g_splash_pos_table[idx][2];
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    s = 0.21875f;
    if (idx == 4) {
        s = 0.131250009f;
    }
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
    p->pose.scale[3] = 1.0f;
    return 1;
}
