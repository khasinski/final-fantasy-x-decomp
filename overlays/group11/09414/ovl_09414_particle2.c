#include "particle_runtime.h"
extern HeapMgr D_01B00478;
extern int D_01B00458;
int func_01B01EB0(char *,...);
extern char D_01B02B48[];
extern Slot80 D_01B00530;

int sahagin_eaten_pole_close(void)
{
    g_PppCurrentHeapMgr = &D_01B00478;
    _pppAllFreePObject(&D_01B00530);
    func_01B01EB0(D_01B02B48,D_01B00458);
    return 1;
}
