#include "shared/particle/looping_particle.h"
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
        SetPartPosition(p, 2.829998016f, -0.009999999776f, -3.529999018f);
    } else {
        SetPartPosition(p, -4.269999027f, -0.009999999776f, 1.669999003f);
    }
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.1265130043f);
    return 1;
}
