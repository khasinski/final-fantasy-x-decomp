#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_s1_shock_init[];

extern int effect_debug_log(char *, ...);

void geosgano_escape_shock_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_shock_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 5), 1);
    SetPartPosition(p, 14.0f, -16.5f, 71.0f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.04913748056f);
}
