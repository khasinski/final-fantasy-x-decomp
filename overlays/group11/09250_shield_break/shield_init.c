#include "shared/particle/particle_resource_bindings.h"
#include "shared/particle/particle_slot_pose.h"
#include "shared/battle/effect_api.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s1_shield_init[];


int shield_break_shield_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_shield_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    particle_pose_set(p, -33.0f, -18.0f, 21.0f, 0.155596003f);
    return 1;
}
