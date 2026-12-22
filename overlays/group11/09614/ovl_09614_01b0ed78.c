#include "common.h"

#include "ovl_resident.h"
extern int D_01B00B84;
extern void *MsGetChrHandle(int);

int func_01B0ED78(void)
{
    func_0010C790(MsGetChrHandle(D_01B00B84), 0);
    return 0;
}
