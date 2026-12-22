#include "externs.h"
extern unsigned char D_01B006B0[];
int ovl_09473_0aa0(void *a0) {
    g_PppCurrentHeapMgr = D_01B006B0;
    _pppAllFreePObject(a0);
    return 1;
}
