#include "shared/particle/effect_particle_api.h"

/* F5 TU rank 23 after task free (0x01B03E28, registered as task_free.c). */

extern P8Task *g_task_list_head; /* active list head */
extern P8Task *g_task_list_tail; /* active list tail */

P8Task *effect_task_alloc(P8TaskFn fn);
void effect_task_free(P8Task *t);
void effect_task_pop_child(P8Task *t);

void effect_task_enqueue(P8Task *t)
{
    if (g_task_list_head != 0) {
        t->prev = g_task_list_tail;
        t->next = 0;
        g_task_list_tail->next = t;
    } else {
        t->next = 0;
        t->prev = 0;
        g_task_list_head = t;
    }
    t->top = t;
    g_task_list_tail = t;
}

void effect_task_push_child(P8Task *t, P8TaskFn fn)
{
    P8Task *c = effect_task_alloc(fn);

    if (c != 0) {
        c->link = t->top;
        t->top = c;
    }
}

void effect_task_pop_child(P8Task *t)
{
    P8Task *link = t->top->link;

    t->top->link = 0;
    effect_task_free(t->top);
    t->top = link;
}
