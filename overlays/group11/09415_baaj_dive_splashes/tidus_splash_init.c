#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_tida_splash_init[];

extern int effect_debug_log(char *, ...);

int sahagin_dive_tidus_splash_init(Slot80 *p)
{
    effect_debug_log(g_msg_tida_splash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
    SetPartPosition(p, -25.637573f, -121.32409f, -29.220215f);
    SetPartScale(p, 0.043f);
    SetPartAngles(p, 0, 0, 0);
    return 1;
}
