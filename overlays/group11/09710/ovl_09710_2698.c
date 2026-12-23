#include "particle_runtime.h"

extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern Slot80 D_01B00DC0[];
extern int D_01B012C0;
extern char D_01B04CD0[];

extern int func_01B03970(char *, ...);

int macalania_spring3_hand_splash_init(Slot80 *p)
{
    func_01B03970(D_01B04CD0, D_01B012C0);
    if (p - D_01B00DC0 == 0) {
        g_PppCurrentHeapMgr = &D_01B00808;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00800->parts, 8), 1);
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.004638500046f;
        p->pose.scale[3] = 1.0f;
    } else {
        g_PppCurrentHeapMgr = &D_01B00808;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00800->parts, 9), 1);
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.009277000092f;
        p->pose.scale[3] = 1.0f;
    }
    p->pose.position.x = -7.079995155f;
    p->pose.position.y = -0.009998999536f;
    p->pose.position.z = 1.969997048f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    return 1;
}
