#include "particle_runtime.h"
/* Overlay 09709: particle update and cleanup callbacks. */
extern HeapMgr D_01B00658;
extern int D_01B00A90;
extern char D_01B02580[];
void sceVu0MulMatrix(void *, void *, void *);
int func_01B02170(char *, ...);

int macalania_spring2_ripple_light_close(Slot80 *p)
{
    func_01B02170(D_01B02580, D_01B00A90);
    g_PppCurrentHeapMgr = &D_01B00658;
    _pppAllFreePObject(p);
    return 1;
}
