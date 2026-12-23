#include "particle_runtime.h"

extern HeapMgr D_01B00808;
extern int D_01B012C0;
int func_01B03970(char *fmt, ...);
extern char D_01B04BC8[];

int macalania_spring3_ripple_light_close(Slot80 *p)
{
    func_01B03970(D_01B04BC8, D_01B012C0);
    g_PppCurrentHeapMgr = &D_01B00808;
    _pppAllFreePObject(p);
    return 1;
}
