#include "shared/particle/effect_particle_api.h"

/* F5 TU rank 23. The task-free function at 0x01B03E28 shares the registered
 * 09076 implementation, task_free.c. The rest of the TU is in effect_task_queue.c. */

extern P8Task *g_task_free_ring; /* free ring */
extern u16 g_task_free_count;     /* free count */

P8Task *effect_task_alloc(P8TaskFn fn)
{
    P8Task *t;

    if (g_task_free_count == 0) {
        return 0;
    }
    t = g_task_free_ring;
    t->prev->next = t->next;
    t->next->prev = t->prev;
    if (g_task_free_count > 1) {
        g_task_free_ring = t->next;
    } else {
        g_task_free_ring = 0;
    }
    t->group = 0;
    t->arg.value = 0;
    g_task_free_count--;
    t->fn = fn;
    t->link = 0;
    t->next = 0;
    t->prev = 0;
    t->top = t;
    return t;
}
