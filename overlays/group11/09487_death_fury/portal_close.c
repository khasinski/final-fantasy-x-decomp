#include "shared/death_effect_runtime.h"
/* Overlay 09487: optional callbacks and particle cleanup. */
void _pppAllFreePObject(void *);
int particle_free_pobject_done(void *p)
{
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
