#ifndef FFX_SA_TASK_C_H
#define FFX_SA_TASK_C_H

/* C version of the task scheduler of sa_movie_task.c, for compilers that do not target the EE. The original keeps the state of
 * a suspended task in SaTask.context: $s0-$s7, $sp, $fp, $gp, $ra, $k1 and all FPU registers, and switches by loading them.
 * Here the host does the switch (ffx/host_hooks.h), and only `resume`, nonzero for a used slot, keeps its meaning.
 * g_SaTaskTasks, g_SaTaskQueues, g_SaTaskScheduler and g_SaTaskCapacity describe the current group. */
#include "ffx/host_hooks.h"

#define SA_TASK_PRIORITIES 16
#define SA_SCHEDULER ((SaScheduler *)g_SaTaskScheduler)

/* Frees all slots of the group */
void task_init_asm(void)
{
    SaTask *task = (SaTask *)g_SaTaskTasks;
    int left = g_SaTaskCapacity;

    do {
        task->context.resume = 0;
        task++;
    } while (--left != 0);
}

/* Takes the first free slot for a task that runs at the next task_run_asm. The caller may still fill args. If all slots are
 * used, the original stops in an endless loop. */
SaTask *task_create_asm(SaTaskEntry entry, int arg, int priority)
{
    SaTask *task = (SaTask *)g_SaTaskTasks;
    int left = g_SaTaskCapacity;

    while (task->context.resume != 0) {
        task++;
        if (--left == 0) {
            BREAK();
        }
    }
    task->context.resume = 1;
    task->context.first.entry = entry;
    task->arg = arg;
    task->priority = priority;
    task->delay = 1;
    saHostTaskStart(task);
    return task;
}

/* The original jumps here at the first resume, with the argument words of the task in $a0-$a3. Its entry points read only
 * the first argument, a pointer. When the entry point returns, the slot is free. */
void saTaskBody(SaTask *task)
{
    task->context.first.entry(task->args.movie);
    task->context.resume = 0;
}

/* The name that the original has for it. The scheduler finds the running task through g_SaTaskScheduler. */
void task_entry_asm(void)
{
    saTaskBody(SA_SCHEDULER->active.task);
}

/* Runs each task of the group whose delay ends now, by priority (0 first) and then by slot. Tasks that are created
 * meanwhile wait for the next call. */
void task_run_asm(void)
{
    SaScheduler *scheduler = SA_SCHEDULER;
    SaTaskLink *queue = (SaTaskLink *)g_SaTaskQueues;
    SaTaskLink *link = queue + SA_TASK_PRIORITIES; /* the nodes are behind the queue heads */
    SaTask *task = (SaTask *)g_SaTaskTasks;
    int i;

    __builtin_memset(queue, 0, SA_TASK_PRIORITIES * sizeof(*queue));
    for (i = 0; i < g_SaTaskCapacity; i++, task++) {
        SaTaskLink *head;

        if (task->context.resume == 0) {
            continue;
        }
        head = &queue[(int)task->priority];
        link->first.task = task;
        link->second.next = 0;
        if (head->second.tail != 0) {
            head->second.tail->second.next = link;
        } else {
            head->first.head = link;
        }
        head->second.tail = link;
        link++;
    }

    scheduler->taskCount = 0;
    for (i = 0; i < SA_TASK_PRIORITIES; i++) {
        for (link = queue[i].first.head; link != 0; link = link->second.next) {
            task = link->first.task;
            scheduler->taskCount++;
            task->delay = (s32)task->delay - 1;
            if ((s32)task->delay == 0) {
                scheduler->active.task = task;
                saHostTaskResume(task);
            }
        }
    }
}

/* Called by a task: suspends it until the n-th next task_run_asm */
void task_wait(int n)
{
    SaTask *task = SA_SCHEDULER->active.task;

    task->delay = n;
    saHostTaskYield(task);
}

#endif
