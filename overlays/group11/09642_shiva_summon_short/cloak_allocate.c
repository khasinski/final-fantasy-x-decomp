#include "common.h"
#include "shared/battle/resident_api.h"
#include "shared/target/effect_target_table.h"

extern EffectTargetTable g_targets;

extern void *effect_chr_alloc_with_mgrp(int);

int shiva_summon_short_alloc_cloak(void)
{
    EffectTargetTable *targets = &g_targets;
    void *cloak;
    int r;

    cloak = effect_chr_alloc_with_mgrp(0x3013);
    targets->handles[0x20] = (uptr)cloak;
    targets->ids[1] = 0x20;
    r = Ch_EnClip(cloak, 0);
    targets->count = 2;
    return r;
}
