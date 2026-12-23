#include "common.h"

extern u8 g_sym_0a80[];
void total_annihilation_caster_motion_task(void *);
void EgoTask_init(void *m);
void EgoTaskTag_push_back(void *m);

void total_annihilation_caster_motion_start(u8 *a0, int a1)
{
    void *m[4];

    m[0] = a0;
    m[1] = total_annihilation_caster_motion_task;
    m[2] = a0;
    EgoTask_init(m);
    m[0] = g_sym_0a80;
    m[1] = a0;
    EgoTaskTag_push_back(m);
    *(int *)(a0 + 0x3C) = a1;
    *(int *)(a0 + 0x30) = 0;
    *(int *)(a0 + 0x18) = 0;
}
