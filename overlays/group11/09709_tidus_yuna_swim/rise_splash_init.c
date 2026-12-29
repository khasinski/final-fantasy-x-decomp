#include "shared/particle/looping_particle.h"
/* Battle-effect overlay 09709: 0x01B00E08..0x01B00EDC */

extern int g_effect_frame;
extern char g_msg_s1_splash_rise_init[];

int effect_debug_log(char *, ...);

int macalania_spring2_rise_splash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_splash_rise_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 7), 1);
    SetPartPosition(p, -44.5499763f, -0.00999999978f, -0.529996991f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.0155570004f);
    return 1;
}
