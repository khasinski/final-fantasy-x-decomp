#include "common.h"
#include "externs.h"


void ego_task_start_with_arg(u8 *a0, int a1)
{
    void *m[4];

    m[0] = a0;
    m[2] = a0;
    m[1] = g_fn_cb;
    EgoTask_init(m);
    m[1] = a0;
    m[0] = g_sym_0cd8;
    EgoTaskTag_push_back(m);
    *(int *)(a0 + 0x1C) = a1;
    *(int *)(a0 + 0x2C) = 0;
    *(int *)(a0 + 0x18) = 0;
}
