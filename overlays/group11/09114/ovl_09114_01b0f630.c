#include "common.h"

#include "ovl_resident.h"
extern s32 D_01B00B84;

int func_01B0F630(void)
{
    Ch_DrawSetSituation(MsGetChrHandle(D_01B00B84), 0);
    op_wot_triger(0);
    return 0;
}
