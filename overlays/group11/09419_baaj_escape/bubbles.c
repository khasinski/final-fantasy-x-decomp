#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_s0_bubble_init[];


extern int effect_debug_log(char *, ...);

void geosgano_escape_s0_bubble_init(Slot80 *p)
{
    effect_debug_log(g_msg_s0_bubble_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 8), 1);
    SetPartPosition(p, -7.0f, -10.5f, -31.0f);
    SetPartAngles(p, 0, 0x7E00, 0);
    SetPartScale(p, 0.07049600035f);
}

int geosgano_escape_s0_bubble_update(Slot80 *p)
{
#include "shared/atel_particle_step.inc.c"
}
