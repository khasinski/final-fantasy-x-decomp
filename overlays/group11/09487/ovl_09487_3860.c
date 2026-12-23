#include "particle_runtime.h"
#include "ovl_resident.h"

extern float D_01B00748;
extern float D_01B00764;
extern HeapCfg *D_01B007B0;
extern HeapMgr D_01B007B8;


int death_fury_ppp_start_part(Slot80 *p, void *pos)
{
    DISC_WORD(PppPdt) *arr = DISC_PTR(DISC_WORD(PppPdt), D_01B007B0->parts);
    float s;

    SelectParticleHeap(&D_01B007B8);
    _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, arr[1]), 1);
    sceVu0CopyVector(&p->pose.position.x, pos);
    p->pose.angles[0] = 0;
    s = D_01B00748 * D_01B00764;
    p->pose.angles[3] = 1;
    p->pose.scale[3] = 1.0f;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    return 1;
}
