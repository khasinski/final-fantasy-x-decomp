#include "common.h"

#include "ovl_resident.h"

extern int op_get_chrhd_all_list(struct Chr **);


void func_01B047C8(void)
{
    struct Chr *buf[256];
    int n = op_get_chrhd_all_list(buf);
    int i;
    for (i = 0; i < n; i++) {
        Ch_SetHideEffect(buf[i], 1);
    }
}

void func_01B04820(void)
{
    struct Chr *buf[256];
    int n = op_get_chrhd_all_list(buf);
    int i;
    for (i = 0; i < n; i++) {
        Ch_SetHideEffect(buf[i], 0);
    }
}
