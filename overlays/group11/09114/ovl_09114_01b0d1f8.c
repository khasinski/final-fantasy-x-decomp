#include "common.h"

extern u8 ixion_summon_camera_task[];
extern u8 g_precam_task_tag[];
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void ixion_summon_camera_start(u8 *a0)
{
    void *m[4];

    m[0] = a0;
    m[2] = a0;
    m[1] = ixion_summon_camera_task;
    EgoTask_init(m);
    m[1] = a0;
    m[0] = g_precam_task_tag;
    EgoTaskTag_push_back(m);
    *(u32 *)(a0 + 0x34) = 0;
    *(u32 *)(a0 + 0x18) = 0x96;
}
