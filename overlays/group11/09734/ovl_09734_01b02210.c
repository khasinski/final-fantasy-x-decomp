#include "common.h"

extern int g_reaper_chr;
extern void Ch_Dispose(int);
extern void ChN_DisposeSystemMGRP(int, int);

int reaper_chr_dispose(void)
{
    Ch_Dispose(g_reaper_chr);
    ChN_DisposeSystemMGRP(0x3015, 1);
    return 1;
}
