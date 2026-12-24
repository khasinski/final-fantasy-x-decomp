#include "externs.h"
extern unsigned char D_01B006B0[];
int particle_free_pobject_done(void *pobj) {
    g_PppCurrentHeapMgr = D_01B006B0;
    _pppAllFreePObject(pobj);
    return 1;
}
