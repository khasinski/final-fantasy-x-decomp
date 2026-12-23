#include "particle_runtime.h"
#include "externs.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_yuna_hand_parts[];
extern u8 g_msg_s2_yuna_hand_init[];


int macalania_spring3_yuna_hand_init(Slot80 *p)
{
    effect_debug_log(g_msg_s2_yuna_hand_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 11), 1);

    if (p - g_yuna_hand_parts == 0) {
        p->pose.position.x = -17.399959564208984f;
        p->pose.position.y = -0.01f;
        p->pose.position.z = -21.139982223510742f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.007922999560832977f;
        p->pose.scale[3] = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0x7054;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
    } else {
        p->pose.position.x = -12.399955749511719f;
        p->pose.position.y = -0.01f;
        p->pose.position.z = -28.039926528930664f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.007922999560832977f;
        p->pose.scale[3] = 1.0f;
        p->pose.angles[0] = -0x38E;
        p->pose.angles[1] = -0x2AA8;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
    }
    return 1;
}
