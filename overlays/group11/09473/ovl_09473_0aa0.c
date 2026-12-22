#include "externs.h"
struct PppMngFull;
extern void _pppAllFreePObject(struct PppMngFull *);
int particle_free_pobject_done(void *a0) {
    g_PppCurrentHeapMgr = D_01B006B0;
    _pppAllFreePObject(a0);
    return 1;
}
