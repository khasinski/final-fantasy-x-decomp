#include "shared/particle/looping_particle.h"

extern Slot80 g_s2_splash_parts[];
extern int g_effect_frame;
extern char g_msg_s2_splash_init[];

extern int effect_debug_log(char *, ...);

void geosgano_escape_s2_splash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s2_splash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    if (p - g_s2_splash_parts == 0) {
        SetPartPosition(p, 10.0f, -14.99999142f, 73.0f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.01549699996f);
    } else if (p - g_s2_splash_parts == 1) {
        SetPartPosition(p, 4.0f, -14.99999142f, 54.0f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.02749699913f);
    } else if (p - g_s2_splash_parts == 2) {
        SetPartPosition(p, -3.900002003f, -15.09998035f, 9.599928856f);
        SetPartAngles(p, 0, -0x5000, 0);
        SetPartScale(p, 0.03449700028f);
    } else if (p - g_s2_splash_parts == 3) {
        SetPartPosition(p, 11.09999466f, -15.09998035f, 20.29986572f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.03749699891f);
    } else if (p - g_s2_splash_parts == 4) {
        SetPartPosition(p, 11.09999466f, -15.09998035f, 20.29986572f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.03749699891f);
    }
}
