#include "p6_overlay.h"

typedef struct {
    u8 pad00[0x18];
    int state;
} EgoEffInit9190;

extern EgoNode g_task_tag;
extern void holy_scene_task(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void holy_scene_start(EgoEffInit9190 *eff)
{
    void *msg[3];

    msg[0] = eff;
    msg[1] = (void *)holy_scene_task;
    msg[2] = eff;
    EgoTask_init(msg);

    msg[0] = &g_task_tag;
    msg[1] = eff;
    EgoTaskTag_push_back(msg);

    eff->state = 0;
}
