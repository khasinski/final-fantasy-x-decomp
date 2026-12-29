#include "families/death_magic/death_heap_globals.h"
/* Overlay 09487: optional callbacks and particle cleanup. */
void _pppAllFreePObject(void *);
int particle_free_pobject_done(void *p)
{
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
