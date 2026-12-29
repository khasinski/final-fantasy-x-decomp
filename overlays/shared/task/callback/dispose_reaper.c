#include "shared/battle/resident_api.h"
extern void *g_reaper_chr;
extern void ChN_DisposeSystemMGRP(int, int);

int reaper_chr_dispose(void)
{
    Ch_Dispose(g_reaper_chr);
    ChN_DisposeSystemMGRP(0x3015, 1);
    return 1;
}
