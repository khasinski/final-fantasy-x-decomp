#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_s1_hamon_init[];

extern int effect_debug_log(char *, ...);

void geosgano_escape_s1_ripple_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_hamon_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 7), 1);
    SetPartPosition(p, 15.0f, -15.5f, 77.0f);
    SetPartAngles(p, 0, -0xE000, 0);
    SetPartScale(p, 0.03174849972f);
}
