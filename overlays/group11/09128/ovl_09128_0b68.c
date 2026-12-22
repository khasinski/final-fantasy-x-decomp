/* Shared 09128-family update step (136 B, PI/10). */
#include "task_transition.h"

extern int g_ovl_504c;
extern int g_ovl_5060;
extern u8 g_ovl_5068[];
extern int g_ovl_5444;
extern void effect_task_terminate_after_delay(P8Task *);

extern void fn_ovl_44e0(float, float);
extern void fn_ovl_44a8(int);
extern int particle_mgr_update(void *, int);

void ovl_09128_0b68(P8Task *a0)
{
    fn_ovl_44e0(0.0f, 0.31415927f);
    fn_ovl_44a8(g_ovl_5060);
    if (particle_mgr_update(g_ovl_5068, g_ovl_5444) == 1 && g_ovl_504c <= 0) {
        SetTaskCountdown(a0, 3, effect_task_terminate_after_delay);
    }
}
