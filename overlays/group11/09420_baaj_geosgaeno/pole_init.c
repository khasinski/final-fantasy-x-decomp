#include "shared/particle/looping_particle.h"

extern Slot80 g_pole_parts[];
extern int g_effect_frame;
extern char g_msg_s3_pole_init[];

int effect_debug_log(char *, ...);

void geosgano_pole_init(Slot80 *p)
{
    int idx;

    effect_debug_log(g_msg_s3_pole_init, g_effect_frame);
    idx = p - g_pole_parts;
    if (idx == 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
        SetPartPosition(p, -189.7202606f, -66.0f, -22.80844879f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.295498997f);
    } else if (idx == 1) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
        SetPartPosition(p, -119.7202606f, -42.0f, 26.19155121f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.5804989934f);
    } else if (idx == 2) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 4), 1);
        SetPartPosition(p, -175.7202606f, -67.0f, 48.19155121f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.5804989934f);
    }
}
