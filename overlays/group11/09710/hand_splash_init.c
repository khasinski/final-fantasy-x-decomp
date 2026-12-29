#include "shared/particle/looping_particle.h"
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
        SetPartScale(p, 0.004638500046f);
    } else {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 9), 1);
        SetPartScale(p, 0.009277000092f);
    }
    SetPartPosition(p, -7.079995155f, -0.009998999536f, 1.969997048f);
    SetPartAngles(p, 0, 0, 0);
    return 1;
}
