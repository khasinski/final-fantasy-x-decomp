#include "particle_runtime.h"
#include "ovl_resident.h"

extern float D_01B007AC;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern void *D_01B00A4C;


int func_01B015B0(Slot80 *a0)
{
    HeapCfg *cfg = D_01B00800;
    PppPdt **parts = cfg->parts;
    float f;

    SelectParticleHeap(&D_01B00808);
    func_00267658(a0, 0x1000, parts[1], 1);
    func_00108910(D_01B00A4C, 0x10, &a0->pose.position.x);
    a0->pose.angles[0] = 0;
    f = D_01B007AC;
    a0->pose.angles[3] = 1;
    a0->pose.angles[1] = 0;
    a0->pose.angles[2] = 0;
    a0->pose.scale[2] = a0->pose.scale[1] = a0->pose.scale[0] = f;
    a0->pose.scale[3] = 1.0f;
    return 1;
}
