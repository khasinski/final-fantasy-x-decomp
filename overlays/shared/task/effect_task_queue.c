#include "shared/particle/effect_particle_api.h"

/* F5 TU rank 23 after task free (0x01B03E28, registered as task_free.c). */

extern P8Task *g_task_list_head; /* active list head */
extern P8Task *g_task_list_tail; /* active list tail */

P8Task *effect_task_alloc(P8TaskFn fn);
void effect_task_free(P8Task *t);
void effect_task_pop_child(P8Task *t);

void effect_task_enqueue(P8Task *task)
{
    if (g_task_list_head != 0) {
        task->prev = g_task_list_tail;
        task->next = 0;
        g_task_list_tail->next = task;
    } else {
        task->next = 0;
        task->prev = 0;
        g_task_list_head = task;
    }
    task->top = task;
    g_task_list_tail = task;
}

void effect_task_push_child(P8Task *task, P8TaskFn fn)
{
    P8Task *c = effect_task_alloc(fn);

    if (c != 0) {
        c->link = task->top;
        task->top = c;
    }
}

void effect_task_pop_child(P8Task *task)
{
    P8Task *link = task->top->link;

    task->top->link = 0;
    effect_task_free(task->top);
    task->top = link;
}
