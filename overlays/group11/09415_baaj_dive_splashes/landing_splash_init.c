#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern Slot80 g_landsplash_parts[];
extern char g_msg_landsplash_init[];

extern int effect_debug_log(char *, ...);

int sahagin_dive_landsplash_init(Slot80 *p)
{
    int idx = p - g_landsplash_parts;

    effect_debug_log(g_msg_landsplash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    if (idx == 0) {
        SetPartPosition(p, -102.213264f, -120.44088f, -0.441483f);
        SetPartScale(p, 0.075f);
    } else if (idx == 1) {
        SetPartPosition(p, 27.786743f, -120.44087f, -128.44148f);
        SetPartScale(p, 0.075f);
    } else if (idx == 2) {
        SetPartPosition(p, -30.321632f, -120.84479f, 61.540085f);
        SetPartScale(p, 0.097999f);
    }
    SetPartAngles(p, 0, 0, 0);
    return 1;
}
