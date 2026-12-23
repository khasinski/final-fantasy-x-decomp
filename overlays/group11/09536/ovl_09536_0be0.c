#include "p8_motion.h"
#include "p8_types.h"
/* 09536 task completion check (160 B). */

typedef struct { char pad[0x30]; unsigned short flags; } Ovl09536ColorFade_0be0;

extern P8Motion g_ovl_dat_4808;
extern char g_ovl_mgr[];
extern void *g_ovl_ptr_5c04;
extern int g_ovl_w489c;
extern Ovl09536ColorFade_0be0 *g_ovl_cfade_p;

extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void effect_task_terminate_after_delay(P8Task *);

void bio_fury_main_task(P8Task *t)
{
    int r0 = effect_motion_seq_update(&g_ovl_dat_4808);
    int r1 = particle_mgr_update(g_ovl_mgr, g_ovl_ptr_5c04);

    if (r1 == 1 && r0 == 1 && g_ovl_w489c <= 0 && (g_ovl_cfade_p->flags & 0x8000)) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
