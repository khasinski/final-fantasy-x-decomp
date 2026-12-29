#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_s3_fallrock_init[];

extern int effect_debug_log(char *, ...);

void geosgano_escape_fallrock_init(Slot80 *p)
{
    effect_debug_log(g_msg_s3_fallrock_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 4), 1);
    SetPartPosition(p, -5.0f, -15.5f, 25.0f);
    SetPartAngles(p, 0, -0xE000, 0);
    SetPartScale(p, 0.01549699996f);
}
