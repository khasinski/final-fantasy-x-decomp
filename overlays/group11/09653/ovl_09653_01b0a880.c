#include "common.h"
#include "externs.h"

extern u8 thors_hammer_short_caster_task[];

extern void g_fn_10c88(void *);

void thors_hammer_short_caster_start(u8 *a0, int a1)
{
    union {
        void *p[4];
        int i[4];
    } msg;

    msg.p[0] = a0;
    msg.p[1] = thors_hammer_short_caster_task;
    msg.p[2] = a0;
    EgoTask_init(msg.p);

    msg.p[0] = g_sym_0ce8;
    msg.p[1] = a0;
    EgoTaskTag_push_back(msg.p);

    msg.i[0] = a1;
    msg.i[1] = 188;
    g_fn_10c88(msg.i);

    *(int *)(a0 + 0x1C) = a1;
    *(int *)(a0 + 0x2C) = 0;
    *(int *)(a0 + 0x18) = 0;
}
