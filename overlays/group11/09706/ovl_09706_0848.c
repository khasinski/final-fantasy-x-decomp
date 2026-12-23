#include "particle_runtime.h"
extern HeapCfg *D_01B0042C;
extern HeapMgr D_01B00430;

int title_part0_start(Slot80 *p) {
    { DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), D_01B0042C->parts); g_PppCurrentHeapMgr = &D_01B00430; _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, parts[0]), 1); }
    p->pose.position.x = -16.0f;
    p->pose.position.y = -13.0f;
    p->pose.position.z = 259.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.091646008f;
    p->pose.scale[1] = 0.091646008f;
    p->pose.scale[2] = 0.091646008f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
