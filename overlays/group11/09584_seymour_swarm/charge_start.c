#include "shared/particle/looping_particle.h"
/* Battle-effect overlay 09584: 0x01B01928..0x01B019FC */

extern int g_effect_frame;
extern char g_msg_s1_tame_init[];

int effect_debug_log(char *, ...);

int seymour_pyrefly_charge_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_tame_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 5), 1);
    SetPartPosition(p, 0.300002009f, -29.4997654f, 138.99852f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.070596002f);
    return 1;
}
