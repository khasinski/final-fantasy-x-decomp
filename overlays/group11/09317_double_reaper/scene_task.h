#ifndef OVL_09317_EXTERNS_H
#define OVL_09317_EXTERNS_H

#include "shared/ego/ego.h"
#include "shared/ego/task_and_control_init.h"

typedef struct {
    EgoTask task;
    s32 state;
    u8 pad1C[0x14];
    s32 targetCount;
    void *targets;              /* the hit burst has one character here */
} SceneTask09317;

extern EgoTaskTag g_task_tag;

#endif /* OVL_09317_EXTERNS_H */
