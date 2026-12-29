#include "common.h"

extern int effect_target_get_chr_id(int);
extern int MsGetRamChrDisableZan(int);

int zanmato_target_can_slice(int idx)
{
    return MsGetRamChrDisableZan(effect_target_get_chr_id(idx)) == 0;
}
