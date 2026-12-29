#include "common.h"

#include "shared/battle/resident_api.h"
extern int g_caster_id;

int dark_ixion_summon_cleanup(void)
{
    Ch_DrawSetSituation(MsGetChrHandle(g_caster_id), 0);
    return 0;
}
