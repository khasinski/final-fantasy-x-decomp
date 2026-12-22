#include "ovl_resident.h"
extern void *D_01B00658;
extern void ChN_DisposeSystemMGRP(int, int);

int func_01B02A90(void)
{
    Ch_Dispose(D_01B00658);
    ChN_DisposeSystemMGRP(0x3015, 1);
    return 1;
}
