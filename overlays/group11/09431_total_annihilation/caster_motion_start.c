#include "common.h"

extern u8 g_task_tag[];
void total_annihilation_caster_motion_task(void *);
void EgoTask_init(void *m);
void EgoTaskTag_push_back(void *m);

void total_annihilation_caster_motion_start(u8 *motion, int character)
{
    void *msg[4];

    msg[0] = motion;
    msg[1] = total_annihilation_caster_motion_task;
    msg[2] = motion;
    EgoTask_init(msg);
    msg[0] = g_task_tag;
    msg[1] = motion;
    EgoTaskTag_push_back(msg);
    *(int *)(motion + 0x3C) = character;
    *(int *)(motion + 0x30) = 0;
    *(int *)(motion + 0x18) = 0;
}
