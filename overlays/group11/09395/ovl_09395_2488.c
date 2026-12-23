#include "particle_runtime.h"
#include "ovl_resident.h"

extern float D_01B00954;
extern Slot80 D_01B00B10[];
extern s32 D_01B00F58;
extern s32 D_01B00F60[];

extern HeapCfg *D_01B009D0;
extern int D_01B009BC;
extern HeapMgr D_01B009D8;
extern u8 *D_01B00F54;
struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);

int mega_death_target_part2_init(Slot80 *p)
{
    int index = p - D_01B00B10;
    void *actor;
    float scale;

    if (D_01B00F58 - 1 < index) {
        return 1;
    }
    if (!D_01B00F60[index]) {
        MsSetDamage(D_01B009BC, D_01B00F54[index], 0);
        return 1;
    }
    actor = MsGetChrHandle(D_01B00F54[index]);
    {
        HeapCfg *cfg;
        DISC_WORD(PppPdt) *args;
        HeapMgr **slot;
        slot = &g_PppCurrentHeapMgr;
        cfg = D_01B009D0;
        args = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
        *slot = &D_01B009D8;
        _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, args[2]), 1);
    }
    Ch_OptposGet(actor, 16, &p->pose.position.x);
    {
        int one;
        p->pose.angles[0] = 0;
        one = 1;
        scale = D_01B00954;
        /* DEBT(ORDER): Preserve the original memory access order during initialization. */
        *(volatile float *)&p->pose.scale[3] = 1.0f;
        p->pose.angles[3] = one;
        /* DEBT(ORDER): Preserve the original memory access order during initialization. */
        *(volatile float *)&p->pose.scale[2] = scale;
        p->pose.angles[1] = 0;
        /* DEBT(ORDER): Preserve the original memory access order during initialization. */
        *(volatile int *)&p->pose.angles[2] = 0;
        p->pose.scale[0] = scale;
        /* DEBT(ORDER): Preserve the original memory access order during initialization. */
        *(volatile float *)&p->pose.scale[1] = scale;
    }
    return 1;
}
