#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_s0_crash_init[];

int effect_debug_log(char *, ...);

int geosgano_crash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s0_crash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    SetPartScale(p, 0.295498997f);
    SetPartPosition(p, -163.7202606f, -66.0f, -47.80844879f);
    SetPartAngles(p, 0, 0, 0);
    return 1;
}
