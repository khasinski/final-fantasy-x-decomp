#include "shared/ego/ego.h"

/* F2 TU rank 57: task ring maintenance. Compiled with -O0. */

extern int g_update_paused;

void EgoTaskTag_push_back(EgoTaskArg *msg)
{
    EgoListItm *ring = &msg->task->ring;
    EgoListItm *link = msg->link;

    link->prev = ring->prev;
    link->next = ring;
    ring->prev->next = link;
    ring->prev = link;
    msg->task->flags &= ~1;
}

void EgoTaskTag_run_tasks(EgoTaskTag **msg)
{
    EgoTaskTag *task = *msg;
    EgoListItm *ring = &task->ring;
    EgoListItm *n = ring->prev;
    EgoTaskMsg m;

#ifndef FFX_EFFECT_JP_060
    if (g_update_paused == 0)
#endif
    {
        while (n != ring) {
            m.obj = (EgoTask *)n;
            n = n->prev;
            m.obj->link.klass->methods[EGO_TASK_RUN].run(&m);
        }
    }
    if (ring->prev == ring) {
        task->flags |= 1;
    }
}
