#include "common.h"

typedef struct TaskB280 {
    struct TaskB280 *prev;
    struct TaskB280 *next;
    struct TaskB280 *self;
    u32 f0C;
    void (*fn)(struct TaskB280 *);
    u32 f14;
    u8 prio;
} TaskB280;

extern TaskB280 *g_task_list_head;
extern TaskB280 *g_task_free_ring;
extern TaskB280 *g_task_run_cursor;
extern u16 g_task_free_count;

s32 effect_task_run_group(u8 a0) {
    s32 cnt = 0;
    TaskB280 *s0;
    g_task_run_cursor = g_task_list_head;
    s0 = g_task_run_cursor;
    while (s0 != 0) {
        if (s0->prio == a0) {
            s0->self->fn(s0);
            cnt++;
        }
        if (s0 == g_task_run_cursor) {
            g_task_run_cursor = s0->next;
        }
        s0 = g_task_run_cursor;
    }
    g_task_run_cursor = 0;
    return cnt;
}

TaskB280 *effect_task_alloc(void (*a0)(TaskB280 *)) {
    TaskB280 *n;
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
    n->prio = 0;
    n->f14 = 0;
    g_task_free_count--;
    n->fn = a0;
    n->f0C = 0;
    n->next = 0;
    n->prev = 0;
    n->self = n;
    return n;
}
