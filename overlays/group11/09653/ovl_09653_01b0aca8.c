#include "common.h"
#include "externs.h"

extern u8 g_sym_a900[];


void func_01B0ACA8(u8 *a0, u8 *a1)
{
    void *msg[4];

    msg[0] = a0;
    msg[1] = g_sym_a900;
    msg[2] = a0;
    EgoTask_init(msg);

    msg[0] = g_sym_0ce8;
    msg[1] = a0;
    EgoTaskTag_push_back(msg);

    a1[0x1724] |= 2;
    *(void **)(a0 + 0x1C) = a1;
    *(int *)(a0 + 0x2C) = 0;
    *(int *)(a0 + 0x18) = 0;
}
