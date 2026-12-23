#include "common.h"
#include "externs.h"

struct PppMngFull;
extern void _pppAllFreePObject(struct PppMngFull *);

int scan_part_free(struct PppMngFull *slot)
{
    g_PppCurrentHeapMgr = D_01B004F8;
    _pppAllFreePObject(slot);
    return 1;
}
