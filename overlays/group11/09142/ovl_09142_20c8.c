#include "particle_runtime.h"

extern void * const D_01B00658;
extern float D_01B00838;
extern HeapCfg *D_01B00874;
extern HeapMgr D_01B00878;
extern Slot80 D_01B00930[];
extern s32 D_01B00B84;

extern void Ch_ElemGetPos(void *, s32, void *, void *);

s32 death_impact_part_init(Slot80 *s0)
{
    float v[4];
    s32 idx;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = D_01B00838 * 1000.0f;
    v[3] = 1.0f;
    idx = s0 - D_01B00930;
    if (idx == 0) {
        HeapCfg *cfg = D_01B00874;
        DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
        SelectParticleHeap(&D_01B00878);
        _pppStartPart(s0, 0x1000, DISC_PTR(PppPdt, parts[2]), 1);
        s0->pose.scale[2] = s0->pose.scale[1] = s0->pose.scale[0] = 0.04f;
        s0->pose.scale[3] = 1.0f;
    } else if (idx == 1) {
        DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), D_01B00874->parts);
        SelectParticleHeap(&D_01B00878);
        _pppStartPart(s0, 0x1000, DISC_PTR(PppPdt, parts[3]), 1);
        s0->pose.scale[2] = s0->pose.scale[1] = s0->pose.scale[0] = 0.056f;
        s0->pose.scale[3] = 1.0f;
        Ch_ElemGetPos(D_01B00658, 0x2A, v, &s0->pose.position.x);
        D_01B00B84 = 0x80;
    }
    s0->pose.angles[0] = 0;
    s0->pose.angles[1] = 0;
    s0->pose.angles[2] = 0;
    s0->pose.angles[3] = 1;
    return 1;
}
