#include "common.h"

#include "ovl_resident.h"
extern s32 D_01B00B84;

int ixion_summon_cleanup(void)
{
    Ch_DrawSetSituation(MsGetChrHandle(D_01B00B84), 0);
    op_wot_triger(0);
    return 0;
}
