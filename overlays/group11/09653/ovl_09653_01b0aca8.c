#include "common.h"
#include "externs.h"

extern u8 thors_hammer_short_hits_task[];


void thors_hammer_short_hits_start(u8 *a0, u8 *a1)
{
    void *msg[4];

    msg[0] = a0;
    msg[1] = thors_hammer_short_hits_task;
    msg[2] = a0;
    EgoTask_init(msg);

    msg[0] = g_task_tag;
    msg[1] = a0;
    EgoTaskTag_push_back(msg);

    a1[0x1724] |= 2;
    *(void **)(a0 + 0x1C) = a1;
    *(int *)(a0 + 0x2C) = 0;
    *(int *)(a0 + 0x18) = 0;
}
