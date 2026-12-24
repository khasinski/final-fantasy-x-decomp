#include "common.h"
#include "externs.h"

typedef struct Ovl09645Work1 {
    u8 pad00[0x18];
    float f18;
    float f1C;
} Ovl09645Work1;


void unused_anima_summon_camera_task(void *);
void EgoTask_init(void *);
void EgoTaskTag_push_back(void *);

void unused_anima_summon_camera_start(Ovl09645Work1 *a0)
{
    void *args[3];

    args[0] = a0;
    args[1] = unused_anima_summon_camera_task;
    args[2] = a0;
    EgoTask_init(args);

    args[0] = g_precam_task_tag;
    args[1] = a0;
    EgoTaskTag_push_back(args);

    a0->f18 = a0->f1C = 0.0f;
    g_camera_state = 0x3C;
}
