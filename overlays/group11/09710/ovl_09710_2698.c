#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_hand_splash_parts[];
extern int g_effect_frame;
extern char g_msg_s2_hand_splash_init[];

extern int effect_debug_log(char *, ...);

int macalania_spring3_hand_splash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s2_hand_splash_init, g_effect_frame);
    if (p - g_hand_splash_parts == 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 8), 1);
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.004638500046f;
        p->pose.scale[3] = 1.0f;
    } else {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 9), 1);
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.009277000092f;
        p->pose.scale[3] = 1.0f;
    }
    p->pose.position.x = -7.079995155f;
    p->pose.position.y = -0.009998999536f;
    p->pose.position.z = 1.969997048f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    return 1;
}
