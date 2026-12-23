#include "particle_runtime.h"

extern HeapCfg *D_01B004F4;
extern HeapMgr D_01B004F8;
extern Slot80 D_01B00530[];

void scan_reticle_part_init(Slot80 *p) {
    int idx = p - D_01B00530;
    if (idx == 0) {
        HeapCfg *cfg = D_01B004F4;
        DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
        HeapMgr *env = &D_01B004F8;
        HeapMgr **slot = &g_PppCurrentHeapMgr;
        *slot = env;
        _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, parts[1]), 1);
    } else if (idx == 1) {
        HeapCfg *cfg = D_01B004F4;
        DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
        HeapMgr *env = &D_01B004F8;
        HeapMgr **slot = &g_PppCurrentHeapMgr;
        *slot = env;
        _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
    }
    p->pose.angles[3] = 1;
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.position.z = 0.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.scale[3] = 1.0f;
    p->pose.scale[0] = 0.13197001f;
    p->pose.scale[1] = 0.13197001f;
    p->pose.scale[2] = 0.13197001f;
    /* DEBT(ORDER): Keep p->pose.angles[3] live across this instruction boundary. */
    __asm__("" : "+m"(p->pose.angles[3]));
}
