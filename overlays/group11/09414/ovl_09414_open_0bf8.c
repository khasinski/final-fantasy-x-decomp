#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_rock_parts[];

void sahagin_eaten_rock_init(Slot80 *p)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
    if (p - g_rock_parts == 0) {
        p->pose.position.x = 20.412626f;
        p->pose.position.y = -35.943253f;
        p->pose.position.z = -142.4654f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = -0x5600;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.412496f;
        p->pose.scale[3] = 1.0f;
    } else {
        p->pose.position.x = 27.721119f;
        p->pose.position.y = -26.273674f;
        p->pose.position.z = -184.31947f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.723492f;
        p->pose.scale[3] = 1.0f;
    }
}
