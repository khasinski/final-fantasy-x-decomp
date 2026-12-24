#include "externs.h"
extern unsigned char g_particle_heap_mgr[];
int particle_free_pobject_done(void *pobj) {
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    _pppAllFreePObject(pobj);
    return 1;
}
