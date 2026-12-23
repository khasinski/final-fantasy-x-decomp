#include "common.h"

typedef struct {
    u8 pad00[0x18];
    float f18;
    float f1C;
} Work72D0;

extern u8 g_precam_task_tag[];
extern int g_camera_state;
extern void dark_anima_summon_camera_task(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void dark_anima_summon_camera_start(Work72D0 *w)
{
    void *m[3];

    m[0] = w;
    m[1] = (void *)dark_anima_summon_camera_task;
    m[2] = w;
    EgoTask_init(m);
    m[0] = g_precam_task_tag;
    m[1] = w;
    EgoTaskTag_push_back(m);
    w->f18 = w->f1C = 0.0f;
    g_camera_state = 0;
}
