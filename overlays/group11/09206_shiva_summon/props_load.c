#include "common.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
#include "shared/target/target_set.h"

/* Numbers of the two props in the target set */
enum { PROP_CHR = 32 };

extern void shiva_summon_capture_prop_mdc(void);

void shiva_summon_load_props(void)
{
    effect_chr_load_start(0x3011);
    effect_chr_load_start(0x3013);
}

void shiva_summon_alloc_props(void)
{
    P7Targets *targets = &g_targets;
    void *h;

    h = effect_chr_alloc_with_mgrp(0x3011);
    targets->handles[PROP_CHR] = (sptr)h;
    targets->ids[1] = PROP_CHR;
    Ch_EnClip(h, 0);

    h = effect_chr_alloc_with_mgrp(0x3013);
    targets->handles[PROP_CHR + 1] = (sptr)h;
    targets->ids[2] = PROP_CHR + 1;
    Ch_EnClip(h, 0);

    targets->count = 3;
    shiva_summon_capture_prop_mdc();
}
