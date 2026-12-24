#include "ego_spark.h"

extern void ego_spark_shower_task(EgoTaskCall *);
extern void EgoChr_check_motion_thunk(void *);
extern void EgoChr_play_motion_thunk(void *);

static __inline__ void ego_chr_play_motion(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

void ego_spark_shower_start(EgoSparkShower *shower, EgoChr *chr)
{
    int i;

    ego_task_init(&shower->task, ego_spark_shower_task, shower);
    ego_task_push_back(&g_task_tag, &shower->task);

    for (i = 0; i < 12; i++) {
        shower->sparks[i].state = 20000;
    }
    shower->chr = chr;
    shower->count = 0;
    shower->timer = 0;
    shower->state = 0;
}

void ego_actor_motion_wait_task(EgoTaskCall *call)
{
    EgoActorMotion *motion = call->context;

    switch (motion->state) {
    case 0: {
        struct { EgoChr *chr; int done; } check;
        check.chr = motion->chr;
        EgoChr_check_motion_thunk(&check);
        if (check.done != 0) {
            ego_chr_play_motion(motion->chr, 0x108E101B);
            motion->timer = 240;
            motion->state = 10;
        }
        break;
    }
    case 10:
        if (motion->timer == 0) {
            ego_task_unlink(call->task);
            ego_task_free(call->task);
            motion->state = 20000;
        }
        break;
    }
    motion->timer--;
}

void ego_actor_motion_start(EgoActorMotion *motion, EgoChr *chr)
{
    ego_task_init(&motion->task, ego_actor_motion_wait_task, motion);
    ego_task_push_back(&g_task_tag, &motion->task);
    ego_chr_play_motion(chr, 0x108E101A);
    motion->chr = chr;
    motion->state = 0;
}
