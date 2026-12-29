#include "common.h"

extern void TOBtlLibraSetState6(void);

int scan_close_libra_window(void)
{
    TOBtlLibraSetState6();
    return 1;
}
