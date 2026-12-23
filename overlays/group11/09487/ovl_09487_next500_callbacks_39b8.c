#include "externs.h"
/* Overlay 09487: optional callbacks and particle cleanup. */
void _pppAllFreePObject(void *);
int particle_free_pobject_done(void *p)
{
    g_PppCurrentHeapMgr = D_01B007D8;
    _pppAllFreePObject(p);
    return 1;
}
