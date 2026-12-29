#include "shared/particle/looping_particle.h"

extern Slot80 g_s2_ripple_parts[];
extern int g_effect_frame;
extern char g_msg_s2_hamon_init[];

extern int effect_debug_log(char *, ...);

void geosgano_escape_s2_ripple_init(Slot80 *p)
{
    int idx;

    effect_debug_log(g_msg_s2_hamon_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    idx = p - g_s2_ripple_parts;
    if (idx == 0) {
        SetPartPosition(p, 12.0f, -11.5f, 34.0f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.06849700212f);
    } else if (idx == 1) {
        SetPartPosition(p, -9.0f, -12.5f, -26.0f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.06849700212f);
    }
}
