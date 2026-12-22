#include "externs.h"
extern unsigned char D_01B007B8[];

int func_01B03D88(void *a0)
{
    g_PppCurrentHeapMgr = D_01B007B8;
    _pppAllFreePObject(a0);
    return 1;
}
