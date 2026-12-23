#include "particle_runtime.h"

extern HeapMgr D_01B00808;
extern char D_01B04B98[];
extern int D_01B012C0;
int func_01B03970(char *fmt, ...);

int macalania_spring3_s1_ripple_close(Slot80 *p)
{
    func_01B03970(D_01B04B98, D_01B012C0);
    g_PppCurrentHeapMgr = &D_01B00808;
    _pppAllFreePObject(p);
    return 1;
}
