#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_s1_nuki_init[];

int effect_debug_log(char *, ...);

void geosgano_nuki_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_nuki_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    SetPartScale(p, 0.295498997f);
    SetPartPosition(p, -201.7202606f, -60.0f, -87.80844879f);
    SetPartAngles(p, 0, 0, 0);
}
