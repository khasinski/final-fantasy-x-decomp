#include "common.h"
#include "externs.h"


void thors_hammer_camera_start(u8 *a0)
{
    void *m[4];

    m[0] = a0;
    m[2] = a0;
    m[1] = g_fn_cb;
    EgoTask_init(m);
    m[1] = a0;
    m[0] = g_precam_task_tag;
    EgoTaskTag_push_back(m);
    *(int *)(a0 + 0x34) = 0;
    *(int *)(a0 + 0x18) = 0x64;
}
