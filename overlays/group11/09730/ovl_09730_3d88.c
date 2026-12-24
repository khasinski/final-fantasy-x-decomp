#include "externs.h"
extern unsigned char g_particle_heap_mgr[];

int particle_free_pobject_done(void *a0)
{
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    _pppAllFreePObject(a0);
    return 1;
}
