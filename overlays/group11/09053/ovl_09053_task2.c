#include "p8_overlay.h"

/* F5 TU rank 23 after task free (0x01B03E28, registered as ovl_09076_3480.c). */

extern P8Task *D_01B07B10; /* active list head */
extern P8Task *D_01B07B14; /* active list tail */

P8Task *effect_task_alloc(P8TaskFn fn);
void effect_task_free(P8Task *t);
void effect_task_pop_child(P8Task *t);

void effect_task_enqueue(P8Task *t)
{
    if (D_01B07B10 != 0) {
        t->prev = D_01B07B14;
        t->next = 0;
        D_01B07B14->next = t;
    } else {
        t->next = 0;
        t->prev = 0;
        D_01B07B10 = t;
    }
    t->top = t;
    D_01B07B14 = t;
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
