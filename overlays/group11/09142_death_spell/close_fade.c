#include "common.h"
#include "shared/battle/resident_api.h"

extern void *g_reaper_chr;
extern int g_reaper_fade_done;
extern void death_fade_close_stub(void);

int death_fade_close(void)
{
    Ch_DrawSetSituation(g_reaper_chr, 0);
    death_fade_close_stub();
    g_reaper_fade_done = 1;
    return 1;
}
