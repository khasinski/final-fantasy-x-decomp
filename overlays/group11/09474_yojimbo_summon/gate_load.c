#include "common.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_types.h"

extern P8Targets g_targets;

extern void effect_target_set_hide_effect(int, int);
extern void effect_chr_load_start(int);
extern void *effect_chr_alloc_with_mgrp(int);

void yojimbo_summon_load_gate(void)
{
    effect_chr_load_start(0x3016);
}

void yojimbo_summon_alloc_gate(void)
{
    P8Targets *targets = &g_targets;
    void *chr = effect_chr_alloc_with_mgrp(0x3016);

    targets->handles[0x20] = (uptr)chr;
    targets->ids[2] = 0x20;
    Ch_EnClip(chr, 0);
    targets->count = 3;
    effect_target_set_hide_effect(2, 1);
}
