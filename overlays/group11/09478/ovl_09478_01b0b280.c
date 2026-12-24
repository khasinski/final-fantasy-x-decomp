#include "p8_types.h"

extern P8Task *g_task_list_head;
extern P8Task *g_task_free_ring;
extern P8Task *g_task_run_cursor;
extern u16 g_task_free_count;

s32 effect_task_run_group(u8 group) {
    s32 cnt = 0;
    P8Task *task;
    g_task_run_cursor = g_task_list_head;
    task = g_task_run_cursor;
    while (task != 0) {
        if (task->group == group) {
            task->top->fn(task);
            cnt++;
        }
        if (task == g_task_run_cursor) {
            g_task_run_cursor = task->next;
        }
        task = g_task_run_cursor;
    }
    g_task_run_cursor = 0;
    return cnt;
}

P8Task *effect_task_alloc(P8TaskFn fn) {
    P8Task *n;
    if (g_task_free_count == 0) {
        return 0;
    }
    n = g_task_free_ring;
    n->prev->next = n->next;
    n->next->prev = n->prev;
    if (g_task_free_count >= 2) {
        g_task_free_ring = n->next;
    } else {
        g_task_free_ring = 0;
    }
    n->group = 0;
    n->arg.value = 0;
    g_task_free_count--;
    n->fn = fn;
    n->link = 0;
    n->next = 0;
    n->prev = 0;
    n->top = n;
    return n;
}
