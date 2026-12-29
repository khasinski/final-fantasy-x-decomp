#include "reaper_particles.h"
extern unsigned char g_particle_heap_mgr[];

int particle_free_pobject_done(void *object)
{
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    _pppAllFreePObject(object);
    return 1;
}
