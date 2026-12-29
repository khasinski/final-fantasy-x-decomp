#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_s0_distortion_init[];


extern int effect_debug_log(char *, ...);

void geosgano_escape_distortion_init(Slot80 *p)
{
    effect_debug_log(g_msg_s0_distortion_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 9), 1);
    SetPartPosition(p, 11.0f, -15.5f, 1.0f);
    SetPartAngles(p, 0, 0x7C00, 0);
    SetPartScale(p, 0.08449500054f);
}

int geosgano_escape_distortion_update(Slot80 *p)
{
#include "shared/atel_particle_step.inc.c"
}
