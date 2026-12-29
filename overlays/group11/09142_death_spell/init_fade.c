#include "common.h"
#include "shared/battle/resident_api.h"

extern void *g_reaper_chr;
extern float g_reaper_alpha;
extern void death_mdc_delhide_init(void);

int death_fade_init(void)
{
    death_mdc_delhide_init();
    g_reaper_alpha = 1.0f;
    Ch_DrawSetSituation(g_reaper_chr, 1);
    return 1;
}
