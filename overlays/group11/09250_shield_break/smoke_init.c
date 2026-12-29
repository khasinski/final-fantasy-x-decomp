#include "shared/particle/particle_resource_bindings.h"
#include "shared/particle/particle_slot_pose.h"
#include "shared/battle/effect_api.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_smoke_parts[];
extern int g_effect_frame;
extern char g_msg_s1_smoke_init[];


int shield_break_smoke_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_smoke_init, g_effect_frame);
    if (p - g_smoke_parts == 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
        particle_pose_set(p, -13.4999933f, -0.400000006f, -54.2999954f, 0.110596001f);
    } else {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
        SetPartPosition(p, -8.69998646f, -0.600000024f, -74.0999374f);
        SetPartAngles(p, 0, -0x9600, 0);
        SetPartScale(p, 0.177596003f);
    }
    return 1;
}
