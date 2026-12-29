#ifndef OVL_09317_EXTERNS_H
#define OVL_09317_EXTERNS_H

#include "shared/ego/ego.h"
#include "shared/ego/task_and_control_init.h"

typedef struct {
    EgoTask task;
    s32 state18;
    u8 pad1C[0x14];
    s32 w30;
    void *p34;
} SceneTask09317;

extern EgoTaskTag g_task_tag;

#endif /* OVL_09317_EXTERNS_H */
