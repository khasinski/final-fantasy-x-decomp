#include "common.h"

extern int g_fn_getchr(int);
extern int MsGetRamChrDisableZan(int);

int func_01B05940(int idx)
{
    return MsGetRamChrDisableZan(g_fn_getchr(idx)) == 0;
}
