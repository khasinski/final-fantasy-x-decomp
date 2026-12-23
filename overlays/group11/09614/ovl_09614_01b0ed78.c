#include "common.h"

#include "ovl_resident.h"
extern int D_01B00B84;

int dark_ixion_summon_cleanup(void)
{
    Ch_DrawSetSituation(MsGetChrHandle(D_01B00B84), 0);
    return 0;
}
