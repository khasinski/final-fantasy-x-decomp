#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_lake_parts[];
extern int g_effect_frame;
extern char g_msg_s0_lake_init[];

int effect_debug_log(char *, ...);

int geosgano_lake_init(Slot80 *p)
{
    int idx = p - g_lake_parts;

    effect_debug_log(g_msg_s0_lake_init, g_effect_frame);
    if (idx == 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 6), 1);
        p->pose.position.x = -29.72026062f;
        p->pose.position.y = -164.0f;
        p->pose.position.z = 20.19155121f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1564950049f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 1) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 10), 1);
        p->pose.position.x = -1.720260978f;
        p->pose.position.y = -122.0f;
        p->pose.position.z = 44.19155121f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0x5000;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1014939994f;
        p->pose.scale[3] = 1.0f;
    }
    return 1;
}
