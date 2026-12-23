#include "particle_runtime.h"

extern HeapCfg *D_01B00878;
extern HeapMgr D_01B00880;
extern int D_01B01258;
extern char D_01B04448[];

int func_01B03858(char *, ...);

int func_01B016A8(void)
{
    return 1;
}

int geosgano_absorb2_init(Slot80 *p)
{
    func_01B03858(D_01B04448, D_01B01258);
    g_PppCurrentHeapMgr = &D_01B00880;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 13), 1);
    p->pose.position.x = -159.0841064f;
    p->pose.position.y = -120.2277374f;
    p->pose.position.z = 149.7311249f;
    p->pose.position.w = 0.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0x60D0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.2326869965f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
