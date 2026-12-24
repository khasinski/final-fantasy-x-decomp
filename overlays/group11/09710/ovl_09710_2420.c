#include "particle_runtime.h"
#include "externs.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_s2_ripple_parts[];
extern int g_s2_tt_scene;
extern u8 g_msg_s2_hamon_init[];


int macalania_spring3_s2_ripple_init(Slot80 *p)
{
    int idx = p - g_s2_ripple_parts;

    effect_debug_log(g_msg_s2_hamon_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);

    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.07624399662017822f;
    p->pose.scale[3] = 1.0f;

    if (idx == 0 && g_s2_tt_scene >= 0x3B1) {
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0609951987862587f;
        p->pose.scale[3] = 1.0f;
    }
    return 1;
}
