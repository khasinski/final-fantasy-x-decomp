/* Battle-effect overlay 09540: 0x01B02618..0x01B026E0 */
#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_s1_smk_all_init[];

int effect_debug_log(char *, ...);

int kilika_port_smoke_all_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_smk_all_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
    SetPartPosition(p, -179.0f, -10.0f, 152.0f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.2718004f);
    return 1;
}
