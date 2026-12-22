#include "common.h"
#include "ovl_resident.h"

extern void *func_01B037F0(int);
extern void func_01B04FF0(int);

void func_01B01768(void)
{
    Ch_Dispose(func_01B037F0(1));
    Ch_Dispose(func_01B037F0(2));
    Ch_Dispose(func_01B037F0(3));
    Ch_Dispose(func_01B037F0(4));
    func_01B04FF0(0x3019);
    func_01B04FF0(0x301F);
}
