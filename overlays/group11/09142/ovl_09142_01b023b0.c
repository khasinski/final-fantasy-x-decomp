#include "particle_runtime.h"
#include "ovl_resident.h"

extern HeapCfg *D_01B00874;
extern HeapMgr D_01B00878;
extern u8 D_01B00AC0[];


int death_portal_part0_init(Slot80 *s0)
{
    HeapCfg *cfg = D_01B00874;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float y;

    SelectParticleHeap(&D_01B00878);
    _pppStartPart(s0, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
    sceVu0CopyVector(&s0->pose.position.x, D_01B00AC0);
    y = s0->pose.position.y + 1.0f;
    s0->pose.angles[3] = 1;
    s0->pose.angles[0] = 0;
    s0->pose.angles[1] = 0;
    s0->pose.position.y = y;
    s0->pose.angles[2] = 0;
    s0->pose.scale[0] = 0.057000001f;
    s0->pose.scale[1] = 0.057000001f;
    s0->pose.scale[2] = 0.057000001f;
    s0->pose.scale[3] = 1.0f;
    return 1;
}
