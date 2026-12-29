#include "common.h"
#include "shared/battle/resident_api.h"

extern void *effect_target_get_handle(int);
extern void effect_chr_dispose_with_mgrp(int);

void kozuka_dispose_props(void)
{
    Ch_Dispose(effect_target_get_handle(1));
    Ch_Dispose(effect_target_get_handle(2));
    Ch_Dispose(effect_target_get_handle(3));
    Ch_Dispose(effect_target_get_handle(4));
    effect_chr_dispose_with_mgrp(0x3019);
    effect_chr_dispose_with_mgrp(0x301F);
}
