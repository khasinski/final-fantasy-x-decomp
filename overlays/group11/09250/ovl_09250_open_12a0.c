#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_smoke_parts[];
extern int g_effect_frame;
extern char g_msg_s1_smoke_init[];

extern int effect_debug_log(char *, ...);

int shield_break_smoke_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_smoke_init, g_effect_frame);
    if (p - g_smoke_parts == 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
        p->pose.position.x = -13.4999933f;
        p->pose.position.y = -0.400000006f;
        p->pose.position.z = -54.2999954f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.110596001f;
        p->pose.scale[3] = 1.0f;
    } else {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
        p->pose.position.x = -8.69998646f;
        p->pose.position.y = -0.600000024f;
        p->pose.position.z = -74.0999374f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = -0x9600;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.177596003f;
        p->pose.scale[3] = 1.0f;
    }
    return 1;
}
