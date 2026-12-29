#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_s2_roof_init[];

extern int effect_debug_log(char *, ...);

void geosgano_escape_roof_init(Slot80 *p)
{
    effect_debug_log(g_msg_s2_roof_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
    SetPartPosition(p, 8.0f, -34.5f, 26.0f);
    SetPartAngles(p, 0, -0xF800, 0);
    SetPartScale(p, 0.1104919985f);
}
