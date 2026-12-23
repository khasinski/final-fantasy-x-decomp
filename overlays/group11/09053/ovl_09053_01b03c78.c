/* Shared 09053-family helper (TU rank 40, 226 containers): init 256-node free ring. */
#include "p7_overlay.h"

typedef struct P7Node {
    struct P7Node *prev;
    /* DEBT(TYPE): union keeps alias set 0 so q->next store stays before g_task_free_ring. */
    union {
        struct P7Node *p;
        int i;
    } next;
    int data[5];
} P7Node;

extern P7Node g_task_pool[256];
extern int g_task_list_head;
extern int g_task_list_tail;
extern P7Node *g_task_free_ring;
extern int g_task_run_cursor;
extern u16 g_task_free_count;

void effect_task_pool_init(void)
{
    P7Node *q;
    P7Node *p;
    int i;
    int n;

    p = g_task_pool;
    p->prev = p + 255;
    for (i = 0; i < 255; i++) {
        q = p + 1;
        q->prev = p;
        p->next.p = q;
        p = q;
    }
    n = 256;
    g_task_free_count = n;
    q->next.p = g_task_pool;
    g_task_free_ring = g_task_pool;
    g_task_list_head = 0;
    g_task_list_tail = 0;
    g_task_run_cursor = 0;
}

u16 effect_task_pool_free_count(void)
{
    return g_task_free_count;
}
