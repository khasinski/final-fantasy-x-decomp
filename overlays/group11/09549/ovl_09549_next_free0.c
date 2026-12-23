#include "particle_runtime.h"
extern HeapMgr D_01B004C0;
extern int D_01B051A4;
int func_01B063F0(char *,...);

extern Slot80 D_01B004F0,D_01B00570;
extern char D_01B07020[],D_01B07050[];

int blitzoff_spinball_close(void)
{
    g_PppCurrentHeapMgr = &D_01B004C0;
    _pppAllFreePObject(&D_01B004F0);
    func_01B063F0(D_01B07020,D_01B051A4);
    return 1;
}
