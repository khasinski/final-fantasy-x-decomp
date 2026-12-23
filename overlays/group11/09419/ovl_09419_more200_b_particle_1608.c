/* Battle-effect overlay 09419: byte-exact C helpers and callbacks. */
#include "particle_runtime.h"

extern HeapMgr D_01B007E8;
extern int D_01B01058;
extern char D_01B04010[];

int func_01B03408(char *fmt, ...);

int geosgano_escape_distortion_close(Slot80 *p)
{
    func_01B03408(D_01B04010, D_01B01058);
    g_PppCurrentHeapMgr = &D_01B007E8;
    _pppAllFreePObject(p);
    return 1;
}
