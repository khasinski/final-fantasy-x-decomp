#include "p8_overlay.h"

extern void effect_task_pop_child(P8Task *n);
extern P8Task *g_ovl_head_6090;
extern P8Task *g_ovl_tail_6094;
extern P8Task *g_ovl_free_6098;
extern P8Task *g_ovl_cur_609c;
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
    if (g_ovl_head_6090 == task) {
        g_ovl_head_6090 = task->next;
    }
    if (g_ovl_tail_6094 == task) {
        g_ovl_tail_6094 = task->prev;
    }
    if (g_ovl_cur_609c == task) {
        g_ovl_cur_609c = task->next;
    }
    if (g_ovl_free_6098 != 0) {
        task->next = g_ovl_free_6098;
        task->prev = g_ovl_free_6098->prev;
        g_ovl_free_6098->prev = task;
    } else {
        task->next = task;
        task->prev = task;
    }
    g_ovl_free_6098 = task;
    g_cnt++;
    if (g_cnt == 256) {
        g_ovl_head_6090 = 0;
    }
}
