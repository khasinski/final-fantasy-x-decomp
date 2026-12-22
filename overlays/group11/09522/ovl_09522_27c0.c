/* Shared 09522-family task init (92 B, 8 containers). */
#include "common.h"
#include "externs.h"

extern u8 fn_ovl_23f0[];

void ego_effect_start_task_clear_frame(u8 *a0)
{
    void *buf[3];

    buf[0] = a0;
    buf[1] = fn_ovl_23f0;
    buf[2] = a0;
    EgoTask_init(buf);
    buf[0] = g_ovl_b20;
    buf[1] = a0;
    EgoTaskTag_push_back(buf);
    *(u32 *)(a0 + 0x1C) = 0;
    *(u32 *)(a0 + 0x18) = 0;
}
