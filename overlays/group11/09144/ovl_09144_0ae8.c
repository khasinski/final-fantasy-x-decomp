#include "p8_types.h"
/* 09144 task completion check (120 B). */

extern char g_ovl_mgr[];
extern void *g_ovl_ptr_4a54;
extern int g_ovl_w475c;
extern unsigned short g_ovl_cfade_flags;

extern int particle_mgr_update(void *, void *);
extern void effect_task_terminate_after_delay(P8Task *);

void ovl_09144_0ae8(P8Task *t)
{
    if (particle_mgr_update(g_ovl_mgr, g_ovl_ptr_4a54) == 1 && g_ovl_w475c <= 0 && (g_ovl_cfade_flags & 0x8000)) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
