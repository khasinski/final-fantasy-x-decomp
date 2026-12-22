#include "externs.h"
extern unsigned char D_01B007B8[];

extern void func_01B03410(void);

int func_01B03FC8(void *a0)
{
    g_PppCurrentHeapMgr = D_01B007B8;
    _pppAllFreePObject(a0);
    return 1;
}

int func_01B03FF8(void)
{
    func_01B03410();
    D_01B00AA0 = 1.0f;
    return 1;
}
