#include "common.h"

typedef struct {
    u8 pad00[0x2B60];
    u8 sub[0x18];
    int w2B78;
    float f2B7C;
    float f2B80;
} Work7DF8;

extern u8 D_01B00B00[];
extern void anima_summon_event_scene_task(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void anima_summon_event_scene_start(Work7DF8 *w)
{
    void *m[3];

    m[0] = w->sub;
    m[1] = (void *)anima_summon_event_scene_task;
    m[2] = w;
    EgoTask_init(m);
    m[0] = D_01B00B00;
    m[1] = w->sub;
    EgoTaskTag_push_back(m);
    w->w2B78 = 0;
    w->f2B7C = w->f2B80 = 0.0f;
}
