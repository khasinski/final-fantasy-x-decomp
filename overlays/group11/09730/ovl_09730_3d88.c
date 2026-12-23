#include "externs.h"
extern unsigned char D_01B007B8[];

int particle_free_pobject_done(void *a0)
{
    g_PppCurrentHeapMgr = D_01B007B8;
    _pppAllFreePObject(a0);
    return 1;
}
