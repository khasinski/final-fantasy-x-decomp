#include "common.h"

extern int effect_target_get_chr_id(int);
extern int MsGetRamChrDisableZan(int);

int func_01B05940(int idx)
{
    return MsGetRamChrDisableZan(effect_target_get_chr_id(idx)) == 0;
}
