#include "particle_runtime.h"

extern HeapCfg *D_01B00878;
extern HeapMgr D_01B00880;
extern int D_01B01258;
extern char D_01B04620[];

int func_01B03858(char *, ...);

void geosgano_nuki_init(Slot80 *p)
{
    func_01B03858(D_01B04620, D_01B01258);
    g_PppCurrentHeapMgr = &D_01B00880;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 1), 1);
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.295498997f;
    p->pose.scale[3] = 1.0f;
    p->pose.position.x = -201.7202606f;
    p->pose.position.y = -60.0f;
    p->pose.position.z = -87.80844879f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
}
