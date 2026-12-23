#include "particle_runtime.h"

extern HeapCfg *D_01B007E0;
extern HeapMgr D_01B007E8;
extern int D_01B01058;
extern char D_01B041C8[];

extern int func_01B03408(char *, ...);

void geosgano_escape_shock_init(Slot80 *p)
{
    func_01B03408(D_01B041C8, D_01B01058);
    g_PppCurrentHeapMgr = &D_01B007E8;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B007E0->parts, 5), 1);
    p->pose.position.x = 14.0f;
    p->pose.position.y = -16.5f;
    p->pose.position.z = 71.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.04913748056f;
    p->pose.scale[3] = 1.0f;
}
