#include "shared/particle/effect_particle_api.h"

extern void effect_task_pop_child(P8Task *n);
extern P8Task *g_task_list_head;
extern P8Task *g_task_list_tail;
extern P8Task *g_task_free_ring;
extern P8Task *g_task_run_cursor;
extern unsigned short g_cnt;

void effect_task_free(P8Task *task) {
    while (task->top->link != 0) {
        effect_task_pop_child(task);
    }
    if (task->prev != 0) {
        task->prev->next = task->next;
    }
    if (task->next != 0) {
        task->next->prev = task->prev;
    }
    if (g_task_list_head == task) {
        g_task_list_head = task->next;
    }
    if (g_task_list_tail == task) {
        g_task_list_tail = task->prev;
    }
    if (g_task_run_cursor == task) {
        g_task_run_cursor = task->next;
    }
    if (g_task_free_ring != 0) {
        task->next = g_task_free_ring;
        task->prev = g_task_free_ring->prev;
        g_task_free_ring->prev = task;
    } else {
        task->next = task;
        task->prev = task;
    }
    g_task_free_ring = task;
    g_cnt++;
    if (g_cnt == 256) {
        g_task_list_head = 0;
    }
}
