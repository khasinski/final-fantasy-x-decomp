#include "particle_runtime.h"

#include "ovl_resident.h"
extern float D_01B00968;
extern void *D_01B009CC;
extern HeapCfg *D_01B009D0;
extern HeapMgr D_01B009D8;

extern int op_oef2_se_on(void *, s32, s32);

s32 mega_death_aura_part0_init(Slot80 *s0) {
    float f;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), D_01B009D0->parts);

    SelectParticleHeap(&D_01B009D8);
    _pppStartPart(s0, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
    s0->pose.angles[0] = 0;
    f = D_01B00968;
    s0->pose.angles[1] = 0;
    s0->pose.angles[2] = 0;
    s0->pose.angles[3] = 1;
    s0->pose.scale[0] = f;
    s0->pose.scale[1] = f;
    s0->pose.scale[2] = f;
    s0->pose.scale[3] = 1.0f;
    op_oef2_se_on(D_01B009CC, 0x40, 0x100);
    return 1;
}
