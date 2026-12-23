#include "particle_runtime.h"

extern int D_01B00594;
extern HeapCfg *D_01B005B0;
extern HeapMgr D_01B005B8;
extern char D_01B02898[];

extern int func_01B01CA8(char *, ...);

int sahagin_dive_tidus_splash_init(Slot80 *p)
{
    func_01B01CA8(D_01B02898, D_01B00594);
    g_PppCurrentHeapMgr = &D_01B005B8;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B005B0->parts, 2), 1);
    p->pose.position.x = -25.6375732f;
    p->pose.position.y = -121.324089f;
    p->pose.position.z = -29.2202148f;
    p->pose.position.w = 1.0f;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0430000015f;
    p->pose.scale[3] = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    return 1;
}
