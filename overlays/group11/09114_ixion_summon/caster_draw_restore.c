#include "common.h"

#include "shared/battle/resident_api.h"
extern s32 g_caster_id;

int ixion_summon_cleanup(void)
{
    Ch_DrawSetSituation(MsGetChrHandle(g_caster_id), 0);
    op_wot_triger(0);
    return 0;
}
