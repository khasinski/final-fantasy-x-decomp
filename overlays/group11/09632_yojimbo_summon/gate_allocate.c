#include "common.h"
#include "shared/battle/resident_api.h"
#include "shared/target/effect_target_table.h"

extern EffectTargetTable g_targets;

extern void effect_target_set_hide_effect(int, int);
extern void *effect_chr_alloc_with_mgrp(int);

void dark_yojimbo_summon_alloc_gate(void)
{
    EffectTargetTable *targets = &g_targets;
    void *gate = effect_chr_alloc_with_mgrp(0x3016);

    targets->handles[0x20] = (uptr)gate;
    targets->ids[1] = 0x20;
    Ch_EnClip(gate, 0);
    {
        int count = 2;
        targets->count = count;
    }
    effect_target_set_hide_effect(1, 1);
}
