#include "common.h"

struct Chr;
extern struct Chr *g_reaper_chr;
extern void Ch_Dispose(struct Chr *);
extern void ChN_DisposeSystemMGRP(int, int);

int reaper_chr_dispose(void)
{
    Ch_Dispose(g_reaper_chr);
    ChN_DisposeSystemMGRP(0x3015, 1);
    return 1;
}
