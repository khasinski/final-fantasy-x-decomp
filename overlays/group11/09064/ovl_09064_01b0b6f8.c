#include "common.h"
#include "externs.h"

struct PppMngFull;
extern void _pppAllFreePObject(struct PppMngFull *);

int scan_part_free(struct PppMngFull *slot)
{
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    _pppAllFreePObject(slot);
    return 1;
}
