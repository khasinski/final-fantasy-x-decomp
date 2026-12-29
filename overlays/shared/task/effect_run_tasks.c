#include "shared/battle/effect_types.h"
/* Shared 09053-family task runner by group id (172 B, zero debt). */

extern P8Task *g_ovl_head;
extern P8Task *g_ovl_cur;

int effect_task_run_group(u8 group)
{
    P8Task *t;
    int count = 0;

    g_ovl_cur = g_ovl_head;
    t = g_ovl_cur;
    while (t != 0) {
        if (t->group == group) {
            t->top->fn(t);
            count++;
        }
        if (t == g_ovl_cur) {
            g_ovl_cur = t->next;
        }
        t = g_ovl_cur;
    }
    g_ovl_cur = 0;
    return count;
}
