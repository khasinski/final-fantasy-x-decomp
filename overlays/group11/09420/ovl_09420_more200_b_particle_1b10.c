/* Battle-effect overlay 09420: byte-exact C helpers and callbacks. */
#include "particle_runtime.h"

extern HeapMgr D_01B00880;
extern int D_01B01258;
extern char D_01B04490[];

int func_01B03858(char *fmt, ...);

int geosgano_swimsplash_close(Slot80 *p)
{
    func_01B03858(D_01B04490, D_01B01258);
    g_PppCurrentHeapMgr = &D_01B00880;
    _pppAllFreePObject(p);
    return 1;
}
