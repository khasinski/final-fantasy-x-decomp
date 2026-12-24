/* Battle-effect overlay 09540: 0x01B027B8..0x01B0289C */
#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_smoke_fall_parts[];
extern float g_smoke_fall_pos_table[][4];
extern int g_effect_frame;
extern char g_msg_s1_smk_fall_init[];

int effect_debug_log(char *, ...);

int kilika_port_smoke_fall_init(Slot80 *p)
{
    int idx;

    effect_debug_log(g_msg_s1_smk_fall_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
    idx = p - g_smoke_fall_parts;
    p->pose.position.x = g_smoke_fall_pos_table[idx][0];
    p->pose.position.y = g_smoke_fall_pos_table[idx][1];
    p->pose.position.z = g_smoke_fall_pos_table[idx][2];
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.151501f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
