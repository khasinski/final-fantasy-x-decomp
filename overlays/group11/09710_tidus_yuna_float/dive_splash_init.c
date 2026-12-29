#include "shared/particle/looping_particle.h"
extern int g_effect_frame;
extern char g_msg_s1_splash_dive_init[];

extern int effect_debug_log(char *, ...);

int macalania_spring3_dive_splash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_splash_dive_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 7), 1);
    SetPartPosition(p, -45.93997192f, -0.009999999776f, 13.09999657f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.01647759974f);
    return 1;
}
