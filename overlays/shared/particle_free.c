#include "timed_effect_runtime.h"
struct PppMngFull;
extern void _pppAllFreePObject(struct PppMngFull *);
int particle_free_pobject_done(void *pobj) {
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    _pppAllFreePObject(pobj);
    return 1;
}
