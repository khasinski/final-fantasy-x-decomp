/* Shared 09053-family helper (TU rank 40, 226 containers): init 256-node free ring. */
#include "shared/battle/effect_types.h"

extern P8Task g_task_pool[256];
extern P8Task *g_task_list_head;
extern P8Task *g_task_list_tail;
extern P8Task *g_task_free_ring;
extern P8Task *g_task_run_cursor;
extern u16 g_task_free_count;

void effect_task_pool_init(void)
{
    P8Task *q;
    P8Task *p;
    int i;
    int n;

    p = g_task_pool;
    p->prev = p + 255;
    for (i = 0; i < 255; i++) {
        q = p + 1;
        q->prev = p;
        p->next = q;
        p = q;
    }
    n = 256;
    g_task_free_count = n;
    q->next = g_task_pool;
    g_task_free_ring = g_task_pool;
    g_task_list_head = 0;
    g_task_list_tail = 0;
    g_task_run_cursor = 0;
}

u16 effect_task_pool_free_count(void)
{
    return g_task_free_count;
}
