#include "common.h"
#include "externs.h"

extern void func_00267530(void);

int func_01B0B6F8(void)
{
    g_PppCurrentHeapMgr = D_01B004F8;
    func_00267530();
    return 1;
}
