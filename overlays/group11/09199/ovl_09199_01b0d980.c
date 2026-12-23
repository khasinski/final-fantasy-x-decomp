#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern u8 g_sym_7090[];

int ixion_thors_hammer_cleanup(void)
{
    void *a[2];

    a[0] = g_sym_7090;
    g_fn_1cc8(&a[0]);
    a[1] = g_sym_7090;
    g_fn_1bc0(&a[1]);
    yiSetDrawMask(yiGetDrawMask() | 4);
    return 0;
}
