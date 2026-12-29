#include "shared/particle/looping_particle.h"
#include "ripple_heights.h"

extern Slot80 g_s1_ripple_parts[];
extern int g_s1_tt_scene;
extern u8 g_msg_s1_hamon_init[];


int macalania_spring3_s1_ripple_init(Slot80 *p)
{
    int idx;

    effect_debug_log(g_msg_s1_hamon_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);

    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0, 0, 0);
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.07f;
    idx = p - g_s1_ripple_parts;
    p->pose.scale[3] = 1.0f;

    if (idx == 0 && g_s1_tt_scene >= 0x415) {
        SetPartScale(p, 0.056f);
    }
    return 1;
}
