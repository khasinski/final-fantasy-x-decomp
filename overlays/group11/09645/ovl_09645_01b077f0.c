#include "common.h"

typedef struct Ovl09645Work2 {
    u8 pad00[0x29D0];
    u8 f29D0[0x18];
    s32 w29E8;
    float f29EC;
    float f29F0;
} Ovl09645Work2;

extern u8 g_task_tag[];

void unused_anima_summon_scene_task(void *);
void EgoTask_init(void *);
void EgoTaskTag_push_back(void *);

void unused_anima_summon_scene_start(Ovl09645Work2 *a0)
{
    void *args[3];

    args[0] = a0->f29D0;
    args[1] = unused_anima_summon_scene_task;
    args[2] = a0;
    EgoTask_init(args);

    args[0] = g_task_tag;
    args[1] = a0->f29D0;
    EgoTaskTag_push_back(args);

    a0->w29E8 = 0;
    a0->f29EC = a0->f29F0 = 0.0f;
}
