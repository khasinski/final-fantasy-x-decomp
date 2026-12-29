#include "shared/particle/looping_particle.h"
/* Battle-effect overlay 09584: 0x01B01630..0x01B01850 */

extern Slot80 g_swarm_parts[];
extern int g_effect_frame;
extern char g_msg_s1_genko_init[];

int effect_debug_log(char *, ...);

int seymour_pyrefly_swarm_init(Slot80 *p)
{
    int idx;

    effect_debug_log(g_msg_s1_genko_init, g_effect_frame);
    idx = p - g_swarm_parts;
    if (idx != 3) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    } else {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    }
    switch (idx) {
    case 0:
        SetPartPosition(p, -12.4999285f, -10.3998365f, 156.296341f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.075000003f);
        break;
    case 1:
        SetPartPosition(p, -8.49997425f, -8.79989529f, 142.999985f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.0689989999f);
        break;
    case 2:
        SetPartPosition(p, 5.099998f, -11.0999784f, 155.699844f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.0869999975f);
        break;
    case 3:
        SetPartPosition(p, -13.6999884f, 1.30000198f, 132.498993f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.0915959999f);
        break;
    }
    return 1;
}
