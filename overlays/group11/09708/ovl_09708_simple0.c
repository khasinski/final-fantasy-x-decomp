#include "particle_runtime.h"

extern HeapMgr D_01B00678;
extern char D_01B027D8[];
extern int D_01B00C30;
int func_01B02430(char *fmt, ...);

int macalania_spring1_dive_close(Slot80 *p)
{
    func_01B02430(D_01B027D8, D_01B00C30);
    g_PppCurrentHeapMgr = &D_01B00678;
    _pppAllFreePObject(p);
    return 1;
}
