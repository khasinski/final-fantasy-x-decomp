#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_s0_distortion_init[];

int effect_debug_log(char *, ...);

int geosgano_distortion_init(Slot80 *p)
{
    effect_debug_log(g_msg_s0_distortion_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 11), 1);
    SetPartPosition(p, -31.72026062f, -69.0f, -57.80844879f);
    SetPartAngles(p, 0, -0x3400, 0);
    SetPartScale(p, 0.06949499995f);
    return 1;
}
