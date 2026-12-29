#include "shared/particle/looping_particle.h"

extern Slot80 g_lake_parts[];
extern int g_effect_frame;
extern char g_msg_s0_lake_init[];

int effect_debug_log(char *, ...);

int geosgano_lake_init(Slot80 *p)
{
    int idx = p - g_lake_parts;

    effect_debug_log(g_msg_s0_lake_init, g_effect_frame);
    if (idx == 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 6), 1);
        SetPartPosition(p, -29.72026062f, -164.0f, 20.19155121f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.1564950049f);
    } else if (idx == 1) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 10), 1);
        SetPartPosition(p, -1.720260978f, -122.0f, 44.19155121f);
        SetPartAngles(p, 0, 0x5000, 0);
        SetPartScale(p, 0.1014939994f);
    }
    return 1;
}
