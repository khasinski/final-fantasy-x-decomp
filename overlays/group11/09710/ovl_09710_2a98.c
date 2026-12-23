#include "particle_runtime.h"
#include "externs.h"

extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern Slot80 D_01B00FC0[];
extern u8 D_01B04D30[];


int macalania_spring3_yuna_hand_init(Slot80 *p)
{
    func_01B03970(D_01B04D30, D_01B012C0);
    g_PppCurrentHeapMgr = &D_01B00808;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00800->parts, 11), 1);

    if (p - D_01B00FC0 == 0) {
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
