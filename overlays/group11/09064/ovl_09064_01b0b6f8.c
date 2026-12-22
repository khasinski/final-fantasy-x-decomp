#include "common.h"
#include "externs.h"

struct PppMngFull;
extern void _pppAllFreePObject(struct PppMngFull *);

int func_01B0B6F8(struct PppMngFull *slot)
{
    g_PppCurrentHeapMgr = D_01B004F8;
    _pppAllFreePObject(slot);
    return 1;
}
