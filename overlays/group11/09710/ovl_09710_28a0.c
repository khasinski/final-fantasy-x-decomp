#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_hand_ripple_parts[];
extern int g_effect_frame;
extern char g_msg_s2_handhamon_init[];

extern int effect_debug_log(char *, ...);

int macalania_spring3_hand_ripple_init(Slot80 *p)
{
    effect_debug_log(g_msg_s2_handhamon_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
    if (p - g_hand_ripple_parts == 0) {
        p->pose.position.x = 2.829998016f;
        p->pose.position.y = -0.009999999776f;
        p->pose.position.z = -3.529999018f;
        p->pose.position.w = 1.0f;
    } else {
        p->pose.position.x = -4.269999027f;
        p->pose.position.y = -0.009999999776f;
        p->pose.position.z = 1.669999003f;
        p->pose.position.w = 1.0f;
    }
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1265130043f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
