#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x04];
    int f04;
    u8 pad08[0x0D];
    u8 f15;
    u8 pad16[0xAE];
    void *fC4;
} Obj9B0;

extern Obj9B0 g_targets;

extern void *effect_chr_alloc_with_mgrp(int);

int shiva_summon_short_alloc_cloak(void)
{
    Obj9B0 *o = &g_targets;
    void *h;
    int r;

    h = effect_chr_alloc_with_mgrp(0x3013);
    o->fC4 = h;
    o->f15 = 0x20;
    r = Ch_EnClip(h, 0);
    o->f04 = 2;
    return r;
}
