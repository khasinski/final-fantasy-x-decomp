#include "common.h"

typedef struct {
    void *p00;
    void *p04;
    void *p08;
} Arg12;

extern u8 g_task_tag[];
extern u8 g_scene_task[];
extern s16 g_scene_state;
extern u8 ego_effect_scene_task[];

extern void EgoTask_init(Arg12 *);
extern void EgoTaskTag_push_back(Arg12 *);

void ego_effect_start_task_clear_frame(void)
{
    Arg12 arg;

    arg.p00 = g_scene_task;
    arg.p04 = ego_effect_scene_task;
    arg.p08 = 0;
    EgoTask_init(&arg);
    arg.p00 = g_task_tag;
    arg.p04 = g_scene_task;
    EgoTaskTag_push_back(&arg);
    g_scene_state = 0;
}
