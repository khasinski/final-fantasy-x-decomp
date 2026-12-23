#include "particle_runtime.h"

extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern int D_01B012C0;
extern char D_01B04BE0[];

extern int func_01B03970(char *, ...);

int macalania_spring3_dive_splash_init(Slot80 *p)
{
    func_01B03970(D_01B04BE0, D_01B012C0);
    g_PppCurrentHeapMgr = &D_01B00808;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00800->parts, 7), 1);
    p->pose.position.x = -45.93997192f;
    p->pose.position.y = -0.009999999776f;
    p->pose.position.z = 13.09999657f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.01647759974f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
