#include "common.h"
#include "externs.h"
#include "ovl_resident.h"


void bahamut_summon_pause_chr_effects(void)
{
    op_et_tex_load_triger(0);
    MsPauseChrEffectAll(0);
    op_et_notice3_origin_off();
}
