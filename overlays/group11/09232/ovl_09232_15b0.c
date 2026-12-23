#include "particle_runtime.h"
#include "ovl_resident.h"

extern float D_01B007AC;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern void *D_01B00A4C;


int doom_target_curse_part1_init(Slot80 *a0)
{
    HeapCfg *cfg = D_01B00800;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float f;

    SelectParticleHeap(&D_01B00808);
    _pppStartPart(a0, 0x1000, DISC_PTR(PppPdt, parts[1]), 1);
    Ch_OptposGet(D_01B00A4C, 0x10, &a0->pose.position.x);
    a0->pose.angles[0] = 0;
    f = D_01B007AC;
    a0->pose.angles[3] = 1;
    a0->pose.angles[1] = 0;
    a0->pose.angles[2] = 0;
    a0->pose.scale[2] = a0->pose.scale[1] = a0->pose.scale[0] = f;
    a0->pose.scale[3] = 1.0f;
    return 1;
}
