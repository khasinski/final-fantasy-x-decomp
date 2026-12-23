#include "common.h"

extern u8 g_task_tag[];

void ego_rise_and_drift_task(void *);
void EgoTask_init(void *);
void EgoTaskTag_push_back(void *);

void ego_rise_and_drift_start(u8 *a0, void *a1)
{
    struct { void *a, *b, *c; } arg;

    arg.a = a0;
    arg.c = a0;
    arg.b = (void *)ego_rise_and_drift_task;
    EgoTask_init(&arg);
    arg.b = a0;
    arg.a = g_task_tag;
    EgoTaskTag_push_back(&arg);
    *(void **)(a0 + 0x2C) = a1;
    *(int *)(a0 + 0x18) = 0;
}
