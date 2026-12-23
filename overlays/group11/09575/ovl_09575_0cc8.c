#include "particle_runtime.h"

extern const float D_01B00724;
extern void *D_01B0075C;
extern HeapCfg *D_01B00760;
extern HeapMgr D_01B00768;
extern sptr D_01B008B0;
extern int D_01B008BC;
extern float D_01B008C0[];

struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);
struct PtrHolder8;
extern int op_oef2_se_3d_on(struct PtrHolder8 *ent, const float *pos, int b);

static __inline__ void start_part(HeapMgr *env, Slot80 *p, HeapMgr **envslot)
{
    DISC_WORD(PppPdt) *args = DISC_PTR(DISC_WORD(PppPdt), D_01B00760->parts);
    *envslot = env;
    _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, args[0]), 1);
}

int blaster_hit_part_start(Slot80 *p)
{
    start_part(&D_01B00768, p, &g_PppCurrentHeapMgr);
    Ch_OptposGet((struct Chr *)D_01B008B0, 0x10, &p->pose.position.x);
    {
        /* DEBT(REG): keep the character handle in a0 during the transform writes. */
        register sptr actor __asm__("$4");
        float s = D_01B00724;
        p->pose.angles[3] = 1;
        /* DEBT(ORDER): Preserve the original memory access order during initialization. */
        actor = *(volatile sptr *)&D_01B008B0;
        p->pose.scale[3] = 1.0f;
        p->pose.scale[0] = s;
        p->pose.scale[1] = s;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.scale[2] = s;
        Ch_OptposGet((struct Chr *)actor, 0x10, D_01B008C0);
    }
    if (D_01B008BC != 0) {
        op_oef2_se_3d_on(D_01B0075C, D_01B008C0, 0x100);
    }
    return 1;
}
