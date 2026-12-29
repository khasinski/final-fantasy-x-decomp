#include "shared/particle/looping_particle.h"
#include "ripple_heights.h"

extern Slot80 g_yuna_hand_parts[];
extern u8 g_msg_s2_yuna_hand_init[];


int macalania_spring3_yuna_hand_init(Slot80 *p)
{
    effect_debug_log(g_msg_s2_yuna_hand_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 11), 1);

    if (p - g_yuna_hand_parts == 0) {
        SetPartPosition(p, -17.399959564208984f, -0.01f, -21.139982223510742f);
        SetPartScale(p, 0.007922999560832977f);
        SetPartAngles(p, 0, 0x7054, 0);
    } else {
        SetPartPosition(p, -12.399955749511719f, -0.01f, -28.039926528930664f);
        SetPartScale(p, 0.007922999560832977f);
        SetPartAngles(p, -0x38E, -0x2AA8, 0);
    }
    return 1;
}
